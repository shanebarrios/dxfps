#include "Core/File.h"
#include "Core/Logger.h"
#include "Core/Memory.h"
#include "Lib/Algorithm.h"
#include "Lib/Math.h"
#include "Lib/String.h"
#include "Platform/Platform.h"

static void FixSeparators(String& path)
{
    path.ReplaceEvery('\\', '/');
}

int BufferedFile::Read(void* buf, usize numBytes)
{
    ASSERT(mModeFlags & FileMode_Read);

    usize read = 0;
    u8* writeBuf = static_cast<u8*>(buf);

    // First, try to read as much as we can from the buffer
    if (mBufPos < mBufSize)
    {
        const usize toRead = Math::Min(numBytes, mBufSize - mBufPos);
        memcpy(writeBuf, mBuf + mBufPos, toRead);
        mBufPos += toRead;
        read += toRead;
    }

    if (read == numBytes)
        return static_cast<int>(read);

    // Don't load into buffer if read is large enough
    if (numBytes - read >= BufCapacity)
    {
        const int result =
            Platform::ReadFile(mHandle, writeBuf + read, numBytes - read);
        if (result == -1)
            return -1;
        if (result == 0)
            mEOF = true;
        return static_cast<int>(read + result);
    }

    // We reached the end of the buffer, so fill it back up
    mBufPos = 0;
    const int result = Platform::ReadFile(mHandle, mBuf, BufCapacity);
    if (result == -1)
        return -1;
    if (result == 0)
    {
        mEOF = true;
        return static_cast<int>(read);
    }
    mBufSize = result;
    const usize toRead = Math::Min(numBytes - read, mBufSize - mBufPos);
    memcpy(writeBuf + read, mBuf + mBufPos, toRead);
    mBufPos += toRead;
    read += toRead;

    return static_cast<int>(read);
}

int BufferedFile::Write(const void* data, usize size)
{
    ASSERT(mModeFlags & FileMode_Write);

    if (size > BufCapacity)
    {
        Flush();
        Platform::WriteFile(mHandle, data, size);
        return static_cast<int>(size);
    }

    usize written = 0;
    const u8* readBuf = static_cast<const u8*>(data);

    while (written < size)
    {
        if (mBufPos == mBufSize)
        {
            Flush();
        }
        const usize toWrite = Math::Min(size - written, mBufSize - mBufPos);
        memcpy(mBuf + mBufPos, readBuf + written, toWrite);
        written += toWrite;
        mBufPos += toWrite;
    }

    mWriteActive = true;
    return static_cast<int>(written);
}

void BufferedFile::Flush()
{
    if (mBufPos > 0)
    {
        Platform::WriteFile(mHandle, mBuf, mBufPos);
        mBufPos = 0;
    }
}

BufferedFile::~BufferedFile()
{
    if (mWriteActive)
        Flush();
    if (mHandle)
    {
        Platform::CloseFile(mHandle);
        mHandle = {};
    }
}

bool32 BufferedFile::GetLine(String& line)
{
    line.Clear();
    while (true)
    {
        if (mBufPos == mBufSize)
        {
            if (mEOF)
                return false;
            mBufPos = 0;

            const int read = Platform::ReadFile(mHandle, mBuf, BufCapacity);
            if (read == -1)
                return false;
            if (read == 0)
            {
                mEOF = true;
                return false;
            }
            mBufSize = read;
        }

        const char c = mBuf[mBufPos++];

        if (c == '\r')
            continue;

        if (c == '\n')
            return true;
        line.Append(c);
    }
}

void FileSystem::Init()
{
    char buf[512];
    const usize len = Platform::GetExePath(buf, 512);
    String path = String{buf, static_cast<u32>(len)}.StripFileName();
    FixSeparators(path);
    mBasePath = path;
    mSearchPaths.Append(path);
}

void FileSystem::Shutdown() {}

FileData FileSystem::ReadBinaryEntire(StringView fname, Arena& arena)
{
    File* file = OpenFileRead(fname);
    if (!file)
        return {};

    const usize fileSize = file->GetSize();
    void* mem = arena.Allocate(fileSize);

    if (file->Read(mem, fileSize) != static_cast<int>(fileSize))
    {
        Close(file);
        return {};
    }

    Close(file);
    return {.mem = mem, .size = fileSize};
}

File* FileSystem::OpenFile(StringView fname, FileMode mode)
{
    int access = Platform::FileMode_None;
    if (mode & FileMode_Read)
    {
        access |= Platform::FileMode_Read;
    }
    if (mode & FileMode_Write)
    {
        access |= Platform::FileMode_Write;
    }

    const Platform::FileHandle handle =
        Platform::OpenFile(fname.Data(), access);

    if (!handle)
        return nullptr;

    BufferedFile* file = new BufferedFile{};
    file->mHandle = handle;
    file->mModeFlags = mode;

    file->mFileSize = Platform::GetFileSize(handle);
    return file;
}

File* FileSystem::OpenFileRead(StringView relativePath)
{
    for (const String& searchPath : mSearchPaths)
    {
        String fullPath = searchPath;
        fullPath.AppendPath(relativePath);
        const Platform::FileHandle handle =
            Platform::OpenFile(fullPath.CStr(), Platform::FileMode_Read);
        if (!handle)
            continue;

        BufferedFile* file = new BufferedFile{};
        file->mHandle = handle;
        file->mModeFlags = FileMode_Read;
        file->mFileSize = Platform::GetFileSize(handle);
        file->mName = relativePath;
        file->mPath = Move(fullPath);

        return file;
    }

    LOG_WARN("Failed to open file at %s", relativePath);
    return nullptr;
}

File* FileSystem::OpenFileWrite(StringView relativePath)
{
    String path = mBasePath;
    path.AppendPath(relativePath);

    const Platform::FileHandle handle =
        Platform::OpenFile(path.CStr(), Platform::FileMode_Write);
    if (!handle)
        return nullptr;

    BufferedFile* file = new BufferedFile{};
    file->mHandle = handle;
    file->mModeFlags = FileMode_Write;
    file->mFileSize = 0;
    file->mBufSize = BufferedFile::BufCapacity;
    file->mName = relativePath;
    file->mPath = Move(path);
    return file;
}

void FileSystem::Close(File* file)
{
    delete file;
}

bool32 FileSystem::CreateDir(StringView relativePath,
                                   bool32 createIntermediate)
{
    String path = String{mBasePath}.AppendPath(relativePath);

    if (createIntermediate)
    {
        FixSeparators(path);
        const StringView pathView{path};

        usize pos = 0;
        Platform::CreateDirResult result = Platform::CreateDirResult::NotFound;

        while ((pos = pathView.Find('/', pos)) != StringView::Npos)
        {
            // Need to create a new string to null terminate it
            const String dir = pathView.Substr(0, pos);
            result = Platform::CreateDir(dir.CStr());
            if (result == Platform::CreateDirResult::NotFound)
                return false;
            pos++;
        }

        // The loop doesn't pick up the last part if it doesn't end with
        // separator
        if (path && path.Back() != '/')
            result = Platform::CreateDir(pathView.Data());
        return result == Platform::CreateDirResult::Success;
    }
    else
    {
        return Platform::CreateDir(path.Data()) ==
               Platform::CreateDirResult::Success;
    }
}

FileSystem::DirIterator::DirIterator(StringView path)
{
    const Platform::DirEntry first =
        Platform::IterateFolderBegin(&mPlatIterator, path.Data());
    mCur.mPath = first.IsValid() ? String{first.name} : String{};
    mCur.mType = first.type;
    if (!first.IsValid())
        Platform::IterateFolderEnd(&mPlatIterator);
}

FileSystem::DirIterator& FileSystem::DirIterator::operator++()
{
    const Platform::DirEntry next = Platform::IterateFolderNext(&mPlatIterator);
    mCur.mPath = next.IsValid() ? String{next.name} : String{};
    mCur.mType = next.type;
    if (!next.IsValid())
    {
        Platform::IterateFolderEnd(&mPlatIterator);
    }
    return *this;
}

FileSystem::DirRange FileSystem::IterateDir(StringView path) const
{
    return {String{mBasePath}.AppendPath(path)};
}

FileSystem::RecursiveDirIterator::RecursiveDirIterator(StringView path)
{
    if (!path)
        return;
    mBasePath = String{path};
    Level level{};
    const Platform::DirEntry first =
        Platform::IterateFolderBegin(&level.platIt, path.Data());
    if (!first.IsValid())
    {
        Platform::IterateFolderEnd(&level.platIt);
        return;
    }
    mStack.Append(Move(level));
    SetCurFromEntry(first);
}

void FileSystem::RecursiveDirIterator::SetCurFromEntry(
    const Platform::DirEntry& entry)
{
    if (!mStack.Empty() && !mStack.Back().relativePath.Empty())
        mCur.mPath = String{mStack.Back().relativePath}.AppendPath(entry.name);
    else
        mCur.mPath = String{entry.name};
    mCur.mType = entry.type;
}

FileSystem::RecursiveDirIterator& FileSystem::RecursiveDirIterator::operator++()
{
    if (mStack.Empty())
        return *this;

    if (mCur.IsDirectory())
    {
        const String absolutePath = String{mBasePath}.AppendPath(mCur.mPath);
        Level subLevel{};
        subLevel.relativePath = mCur.mPath;
        const Platform::DirEntry first =
            Platform::IterateFolderBegin(&subLevel.platIt, absolutePath.Data());

        if (first.IsValid())
        {
            mStack.Append(Move(subLevel));
            SetCurFromEntry(first);
            return *this;
        }
        else
        {
            Platform::IterateFolderEnd(&subLevel.platIt);
        }
    }

    while (!mStack.Empty())
    {
        const Platform::DirEntry next =
            Platform::IterateFolderNext(&mStack.Back().platIt);
        if (next.IsValid())
        {
            SetCurFromEntry(next);
            return *this;
        }
        Platform::IterateFolderEnd(&mStack.Back().platIt);
        mStack.PopBack();
    }

    mCur = {};
    return *this;
}

FileSystem::RecursiveDirRange FileSystem::IterateDirRecursive(
    StringView relativePath) const
{
    return {String{mBasePath}.AppendPath(relativePath)};
}
