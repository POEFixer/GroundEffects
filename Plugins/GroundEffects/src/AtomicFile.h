// Unicode-safe whole-file read and atomic replace: a temporary file, flushed to
// disk, then renamed over the target, so a crash, a full disk or a power loss
// leaves the old file or the new one, never a partial or empty one. Failures are
// return values; only std::bad_alloc can be thrown, and the callers catch it.
// Amanamu Void Alert, Ground Effects and Where Are You Going hold identical
// copies of this file: change all three.
#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstdio>
#include <filesystem>
#include <io.h>
#include <string>
#include <system_error>

namespace AtomicFile {

constexpr long long kMaxReadBytes = 8ll << 20;   // a settings file is never this large

// True when something exists at `path`, even if it cannot be opened right now
// (another program holds it, access denied). Only "not found" counts as absent,
// so a temporarily locked settings file is never mistaken for a first start.
inline bool Present(const std::filesystem::path& path) {
    if (::GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES) return true;
    const DWORD err = ::GetLastError();
    return err != ERROR_FILE_NOT_FOUND && err != ERROR_PATH_NOT_FOUND;
}

inline bool ReadAll(const std::filesystem::path& path, std::string& out) {
    out.clear();
    FILE* f = nullptr;
    if (_wfopen_s(&f, path.c_str(), L"rb") != 0 || !f) return false;
    // An oversized file fails at once instead of after reading 8 MiB.
    if (_filelengthi64(_fileno(f)) > kMaxReadBytes) {
        std::fclose(f);
        return false;
    }
    char buf[8192];
    size_t n = 0;
    bool ok = true;
    while ((n = std::fread(buf, 1, sizeof(buf), f)) > 0) {
        out.append(buf, n);
        if (static_cast<long long>(out.size()) > kMaxReadBytes) { ok = false; break; }
    }
    if (std::ferror(f)) ok = false;
    std::fclose(f);
    if (!ok) out.clear();
    return ok;
}

// `error` (optional) gets the Windows error of the step that failed.
inline bool WriteAll(const std::filesystem::path& path, const std::string& data, DWORD* error = nullptr) {
    std::error_code ec;
    std::filesystem::create_directories(path.parent_path(), ec);
    std::filesystem::path tmp = path;
    tmp += L".tmp";
    const HANDLE f = ::CreateFileW(tmp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) {
        if (error) *error = ::GetLastError();
        return false;
    }
    const DWORD size = static_cast<DWORD>(data.size());
    DWORD written = 0;
    bool ok = ::WriteFile(f, data.data(), size, &written, nullptr) && written == size && ::FlushFileBuffers(f);
    DWORD failure = ok ? 0 : ::GetLastError();   // before the calls below replace it
    ::CloseHandle(f);
    if (ok) {
        ok = ::MoveFileExW(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
        if (!ok) failure = ::GetLastError();
    }
    if (!ok) {
        ::DeleteFileW(tmp.c_str());
        if (error) *error = failure;
    }
    return ok;
}

// The program log's line for a settings file that cannot be written: which file,
// why, and what happens to the change.
inline std::string WriteFailedText(const char* plugin, const char* file, DWORD error) {
    const char* cause = "Windows refused it";
    switch (error) {
    case ERROR_ACCESS_DENIED:
    case ERROR_WRITE_PROTECT:
        cause = "the file or its folder is read-only, or another program blocks it";
        break;
    case ERROR_SHARING_VIOLATION:
    case ERROR_LOCK_VIOLATION:
        cause = "another program holds it open";
        break;
    case ERROR_DISK_FULL:
    case ERROR_HANDLE_DISK_FULL:
        cause = "the disk is full";
        break;
    case ERROR_PATH_NOT_FOUND:
        cause = "its folder does not exist and could not be created";
        break;
    }
    return std::string(plugin) + ": " + file + " could not be saved: " + cause + " (Windows error " +
           std::to_string(error) + "). The changed settings stay in use and are saved again with the next autosave";
}

} // namespace AtomicFile
