#include "Lib/File.h"

#include "Core/Memory.h"
#include "Lib/Math.h"
#include "Platform/Platform.h"
#include "Platform/Win32/Win32Common.h"
#include <cstring>

File::File(const char* path, FileMode mode)
{
    const HANDLE handle =
        CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                    FILE_ATTRIBUTE_NORMAL, nullptr);
    mHandle =
        handle == INVALID_HANDLE_VALUE ? nullptr : static_cast<void*>(handle);
    mModeFlags = mode;
    if (!mHandle)
    {
        mEOF = true;
        return;
    }

    DWORD fileSizeHigh;
    const DWORD fileSizeLow = GetFileSize(handle, &fileSizeHigh);
    mFileSize = (static_cast<u64>(fileSizeHigh) << 32) | fileSizeLow;
}

File::File(File&& other)
    : mHandle{other.mHandle}, mModeFlags{other.mModeFlags}, mEOF{other.mEOF},
      mFileSize{other.mFileSize}
{
    other.mHandle = nullptr;
}

File& File::operator=(File&& other)
{
    if (&other != this)
    {
        if (mHandle)
        {
            CloseHandle(mHandle);
        }

        mHandle = other.mHandle;
        mModeFlags = other.mModeFlags;
        mEOF = other.mEOF;
        mFileSize = other.mFileSize;
        other.mHandle = nullptr;
    }
    return *this;
}

File::ReadResult File::Read(void* buf, usize numBytes)
{
    if (!(mModeFlags & FileMode_Read))
    {
        Platform::DebugPrintf("File was not opened for reading!");
        return {};
    }

    DWORD bytesRead;
    const BOOL success = ReadFile(mHandle, buf, static_cast<DWORD>(numBytes),
                                  &bytesRead, nullptr);

    const File::ReadResult result{
        .success = static_cast<bool32>(success),
        .bytesRead = static_cast<u32>(bytesRead),
    };

    if (bytesRead == 0)
        mEOF = true;

    return result;
}

File::~File()
{
    if (mHandle)
    {
        CloseHandle(mHandle);
        mHandle = nullptr;
    }
}

BufferedInFile::BufferedInFile(const char* path, ArenaAllocator& arena)
    : File{path}, mBufCapacity{Math::Min(mFileSize, BufferSize)},
      mBuf{arena.AllocateArr<u8>(mBufCapacity)}
{
}

File::ReadResult BufferedInFile::Read(void* buf, usize numBytes)
{
    usize read = 0;
    u8* writeBuf = static_cast<u8*>(buf);

    while (read < numBytes)
    {
        if (mBufPos == mBufSize)
        {
            if (mEOF)
                return File::ReadResult{.success = true,
                                        .bytesRead = static_cast<u32>(read)};
            mBufPos = 0;

            File::ReadResult result = File::Read(mBuf, mBufCapacity);
            if (!result.success)
                return File::ReadResult{.success = false,
                                        .bytesRead = static_cast<u32>(read)};
            mBufSize = result.bytesRead;
        }
        const usize toRead = Math::Min(numBytes - read, mBufSize - mBufPos);
        std::memcpy(writeBuf + read, mBuf + mBufPos, toRead);
        read += toRead;
        mBufPos += toRead;
    }

    return File::ReadResult{.success = true,
                            .bytesRead = static_cast<u32>(read)};
}

BufferedInFile& BufferedInFile::GetLine(DynArray<char>& line)
{
    line.Clear();
    while (true)
    {
        if (mBufPos == mBufSize)
        {
            if (mEOF)
                return *this;
            mBufPos = 0;

            // TODO: This shouldn't be ignored
            File::ReadResult result = File::Read(mBuf, mBufCapacity);
            mBufSize = result.bytesRead;
        }

        const char c = mBuf[mBufPos++];

        if (c == '\r')
            continue;

        if (c == '\n')
            return *this;
        line.Append(c);
    }
}

void FileSystem::Init() {}

void FileSystem::Shutdown() {}

FileData FileSystem::ReadBinaryEntire(const char* fname, ArenaAllocator& arena)
{
    const HANDLE file =
        CreateFileA(fname, GENERIC_READ, FILE_SHARE_READ, nullptr,
                    OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return {};

    const DWORD size = GetFileSize(file, nullptr);
    if (size == INVALID_FILE_SIZE)
    {
        CloseHandle(file);
        return {};
    }

    void* mem = arena.Allocate(size);

    DWORD bytesRead;

    if (ReadFile(file, mem, size, &bytesRead, nullptr) == FALSE ||
        bytesRead != size)
    {
        CloseHandle(file);
        return {};
    }

    CloseHandle(file);
    return {.mem = mem, .size = size};
}
