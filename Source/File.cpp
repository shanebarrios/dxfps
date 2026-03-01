#include "File.h"

#include "Memory.h"
#include "Platform.h"
#include "Win32Common.h"

enum FileMode : u32
{
    FILE_READ = 1 << 0,
    FILE_WRITE = 1 << 1
};

File::ReadResult File::Read(void* buf, usize numBytes)
{
    if (!(mModeFlags & FILE_READ))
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

void FileSystem::Init() {}

void FileSystem::Shutdown() {}

File FileSystem::OpenFileRead(const char* path)
{
    const HANDLE handle =
        CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                    FILE_ATTRIBUTE_NORMAL, nullptr);
    File file;
    file.mHandle =
        (handle == INVALID_HANDLE_VALUE) ? nullptr : static_cast<void*>(handle);
    file.mModeFlags = FILE_READ;
    DWORD fileSizeHigh;
    const DWORD fileSizeLow = GetFileSize(handle, &fileSizeHigh);
    file.mFileSize = (static_cast<u64>(fileSizeHigh) << 32) | fileSizeLow;
    return file;
}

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
