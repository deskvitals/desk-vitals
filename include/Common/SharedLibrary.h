#pragma once
#include "Common/SdkExport.h"
#include <string>

namespace Monitor {

// 跨平台动态库加载器（Windows LoadLibraryW / POSIX dlopen）
class WIDGETSDK_API SharedLibrary {
public:
    SharedLibrary() = default;
    ~SharedLibrary();

    SharedLibrary(const SharedLibrary&) = delete;
    SharedLibrary& operator=(const SharedLibrary&) = delete;
    SharedLibrary(SharedLibrary&& other) noexcept;
    SharedLibrary& operator=(SharedLibrary&& other) noexcept;

    bool Load(const std::wstring& filePath);
    void Unload();
    bool IsLoaded() const { return m_handle != nullptr; }
    void* GetSymbol(const char* symbolName) const;
    void* NativeHandle() const { return m_handle; }

private:
    void* m_handle = nullptr;
};

} // namespace Monitor
