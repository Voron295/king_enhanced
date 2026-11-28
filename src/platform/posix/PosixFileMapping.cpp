#ifndef _WIN32

#include "platform/FileMapping.h"

#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

namespace platform {

namespace {

int AsDescriptor(intptr file) {
    return static_cast<int>(file);
}

} // namespace

FileMapping::~FileMapping() {
    Close();
}

bool FileMapping::OpenReadOnly(const char* path) {
    Close();
    const int fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) {
        return false;
    }
    mFile = fd;
    struct stat info;
    if (fstat(fd, &info) != 0 || info.st_size <= 0) {
        Close();
        return false;
    }
    const size_t size = static_cast<size_t>(info.st_size);
    void* data        = mmap(nullptr, size, PROT_READ, MAP_SHARED, fd, 0);
    if (data == MAP_FAILED) {
        Close();
        return false;
    }
    mData = data;
    mSize = size;
    return true;
}

bool FileMapping::CreateReadWrite(const char* path, size_t size) {
    Close();
    const int fd = open(path, O_RDWR | O_CREAT | O_TRUNC | O_CLOEXEC, 0644);
    if (fd < 0) {
        return false;
    }
    mFile = fd;
    if (size == 0 || ftruncate(fd, static_cast<off_t>(size)) != 0) {
        Close();
        return false;
    }
    void* data = mmap(nullptr, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (data == MAP_FAILED) {
        Close();
        return false;
    }
    mData = data;
    mSize = size;
    return true;
}

void FileMapping::Close() {
    if (mData) {
        munmap(mData, mSize);
        mData = nullptr;
    }
    if (mFile != -1) {
        close(AsDescriptor(mFile));
        mFile = -1;
    }
    mSize = 0;
}

} // namespace platform

#endif
