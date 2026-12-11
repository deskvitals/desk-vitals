#pragma once
#include "Common/Platform.h"
#include "Common/SdkExport.h"
#include "Graphics/ICanvas.h"
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace Monitor {

// 跨平台持久化离屏 ARGB32 位图画布契约：按尺寸自动扩容复用底层像素块，并负责原子合成上屏
class WIDGETSDK_API ILayeredSurface {
public:
    virtual ~ILayeredSurface() = default;

    virtual ICanvas& GetMeasureCanvas() = 0;
    virtual ICanvas* BeginFrame(int width, int height) = 0;
    virtual bool Commit(NativeWindowHandle windowHandle, const PointI* dstPos = nullptr) = 0;
    virtual bool CopyPixelsBgra(int& outWidth, int& outHeight, std::vector<uint8_t>& outBgra) const = 0;
    virtual void Release() = 0;
};

// 面向组件与提示框的轻量离屏画布包装（由当前平台后端工厂实例化具体实现）
class WIDGETSDK_API LayeredCanvas {
public:
    LayeredCanvas();
    ~LayeredCanvas();

    LayeredCanvas(const LayeredCanvas&) = delete;
    LayeredCanvas& operator=(const LayeredCanvas&) = delete;

    ICanvas& GetMeasureCanvas();
    ICanvas* BeginFrame(int width, int height);
    bool Commit(NativeWindowHandle windowHandle, const PointI* dstPos = nullptr);
    bool CopyPixelsBgra(int& outWidth, int& outHeight, std::vector<uint8_t>& outBgra) const;
    void Release();

private:
    std::unique_ptr<ILayeredSurface> m_impl;
};

} // namespace Monitor
