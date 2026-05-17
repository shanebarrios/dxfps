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

    while (read < numBytes)
    {
        if (mBufPos == mBufSize)
        {
            if (mEOF)
                return static_cast<int>(read);
            mBufPos = 0;

            const int result = Platform::ReadFile(mHandle, mBuf, BufCapacity);
            if (result == -1)
            {
                return -1;
            }
            if (result == 0)
            {
                mEOF = true;
                return static_cast<int>(read);
            }
            mBufSize = result;
        }
        const usize toRead = Math::Min(numBytes - read, mBufSize - mBufPos);
        memcpy(writeBuf + read, mBuf + mBufPos, toRead);
        read += toRead;
        mBufPos += toRead;
    }

    return static_cast<u32>(read);
}

int BufferedFile::Write(const void* data, usize size)
{
    ASSERT(mModeFlags & FileMode_Write);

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

    // TODO
    return static_cast<int>(written);
}

void BufferedFile::Flush()
{
    mBufPos = 0;
    Platform::WriteFile(mHandle, mBuf, mBufSize);
}

BufferedFile::~BufferedFile()
{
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
    mSearchPaths.Append(path.AppendPath("Assets"));
}

void FileSystem::Shutdown() {}

FileData FileSystem::ReadBinaryEntire(StringView fname, Arena& arena)
{
    File* file = OpenFileRead(fname);
    if (!file)
        return {};

    const usize fileSize = file->GetSize();
    void* mem = arena.Allocate(fileSize);

    if (file->Read(mem, fileSize) != fileSize)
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
    file->mName = relativePath;
    file->mPath = Move(path);
    return file;
}

void FileSystem::Close(File* file)
{
    delete file;
}

DynArray<String> FileSystem::EnumerateFiles(StringView relativePath,
                                            StringView extension)
{
    DynArray<String> files{};
    for (const String& searchPath : mSearchPaths)
    {
        const String fullPath = String{searchPath}.AppendPath(relativePath);
        Platform::EnumerateFiles(fullPath, files);
    }

    EraseIf(files, [&](const String& filename) {
        return filename.GetExtension() != extension;
    });

    return files;
}
