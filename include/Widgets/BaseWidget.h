#pragma once
#include "Common/AppConfig.h"
#include "Common/I18n.h"
#include "Common/JsonConfig.h"
#include "Common/SdkExport.h"
#include "Graphics/LayeredSurface.h"
#include "Platform/IWidgetPlatform.h"
#include "Primitives/IPrimitive.h"
#include "Primitives/RenderContext.h"
#include "UI/MenuBuilder.h"
#include "UI/MenuTree.h"
#include "UI/RenderHelper.h"
#include "Widgets/IWidget.h"
#include "Widgets/IWidgetHost.h"
#include <chrono>
#include <climits>
#include <functional>
#include <memory>
#include <string>

namespace Monitor {

// 跨平台桌面组件公共基类：托管平台窗口、离屏 ICanvas 画布、平滑尺寸动画、分层 Z 序与通用配置持久化
class WIDGETSDK_API BaseWidget : public IWidget, protected IWidgetWindowHost {
public:
    struct InitialRect {
        int x = 100;
        int y = 100;
        int width = 260;
        int height = 120;
    };

    explicit BaseWidget(IWidgetHost* host = nullptr, std::string instanceId = "");
    ~BaseWidget() override;

    bool Initialize(const WidgetMetadata& meta) override;

    std::string GetWidgetId() const override { return m_widgetId; }
    std::string GetInstanceId() const override { return m_instanceId.empty() ? GetWidgetId() : m_instanceId; }
    bool IsMultiInstance() const override { return m_multiple; }
    std::wstring GetDisplayName() const override;
    std::wstring GetMenuLabel() const override;
    std::wstring GetMenuLabelBase() const override;
    bool HasCustomName() const override { return !m_customName.empty(); }
    const std::wstring& GetPluginDir() const { return m_pluginDir; }
    NativeWindowHandle GetWindowHandle() const override;

    bool IsVisible() const override;
    void SetVisible(bool visible) override;

    int GetLayer() const override;
    void SetLayer(int layer) override;

    bool IsClickThrough() const override;
    void SetClickThrough(bool enable) override;

    float GetScale() const override;
    void SetScale(float scale) override;

    int GetOpacityMode() const override;
    void SetOpacityMode(int mode) override;

    virtual void Refresh();
    void SetCustomName(const std::wstring& name);
    void ClearCustomNameState() { m_customName.clear(); }
    virtual void PromptRename();
    void OnHostStateChanged() override;
    void OnWidgetTitlesChanged() override;
    void RefreshConfigSchemaUri() override;

    void CheckFullScreenAvoidance() override;
    void UpdateScreenState(const ScreenState& state) override;

    // 平台无关菜单树与自绘菜单弹出
    MenuNode CreateMenuTree() override;
    virtual void OpenConfigFile();
    bool ExportToPngFile(const std::wstring& filePath) override;
    bool CopySnapshotToClipboard();
    void PromptExportPng();

    enum CommonMenuOffset {
        CMD_VISIBLE = 1,
        CMD_CLICK_THROUGH = 2,
        CMD_LAYER_TOP = 11,
        CMD_LAYER_DESKTOP = 12,
        CMD_LAYER_WALLPAPER = 13,
        CMD_OPACITY_BASE = 30, // 30..40 for 0%..100%
        CMD_RENAME = 86,
        CMD_CONFIG = 87,
        CMD_REFRESH = 89,
        CMD_DELETE_INSTANCE = 91,
        CMD_EXPORT_PNG = 92,
        CMD_EXPORT_CLIPBOARD = 93
    };

    static int NormalizeOpacityMode(int mode);

protected:
    // 两阶段生命周期挂钩
    virtual InitialRect GetInitialRect(int screenW, int screenH) const;
    virtual void OnInitialized() {}
    virtual float GetMacScaleBaseline() const { return 0.82f; }

    // 组件作用域本地化快捷接口：自动拼接 "<WidgetId>.<key>"
    std::wstring Tr(const std::string& key) const;

    std::wstring GetDefaultLabelBase() const;
    virtual void OnBuildCustomSubmenus(MenuBuilder& menu) { (void)menu; }
    virtual void OnRefresh() {}
    virtual void OnVisibilityChanged(bool visible) { (void)visible; }

    // 数据源按需字段订阅挂钩
    std::string GetSubscriberKey() const { return GetWidgetId() + "/" + GetInstanceId(); }
    void SyncDatasetSubscriptions();
    virtual void OnSyncDatasetSubscriptions(IDatasetManager& dm, const std::string& subscriberKey) {
        (void)dm;
        (void)subscriberKey;
    }

    // 子类专属配置持久化挂钩
    std::string ResolveConfigSchemaUri() const;
    virtual void OnLoadCustomConfig(const JsonConfig& cfg) { (void)cfg; }
    virtual void OnSaveCustomConfig(JsonConfig& cfg) const { (void)cfg; }
    void ApplyConfigObject(const JsonConfig& cfg, bool applyVisibility = true, bool applyPosition = true);
    bool LoadWidgetConfig();
    void SaveWidgetConfig() const;
    std::wstring GetDefaultConfigPath() const;
    std::wstring GetOwnConfigPath() const;
    std::wstring ResolveAssetPath(const std::wstring& assetPath) const;

    bool HasCustomLayout() const { return m_customLayout != nullptr; }
    virtual bool IsWindowShownAllowed() const { return IsVisible() && !m_isAutoHiddenForFullScreen; }
    bool ShouldSkipRender() const { return !m_window || !m_window->IsValid() || !IsWindowShownAllowed(); }

    // 轻量 64 位 FNV-1a 脏帧签名构造器（零堆分配，用于组件跳过未变化帧的无效 GDI+/UpdateLayeredWindow 重绘）
    class FrameSignatureBuilder {
    public:
        void MixU64(uint64_t v) {
            m_hash ^= v;
            m_hash *= 1099511628211ULL;
        }
        void MixInt(int64_t v) { MixU64(static_cast<uint64_t>(v)); }
        void MixBool(bool v) { MixU64(v ? 1ULL : 0ULL); }
        void MixDouble(double v, double scale = 1.0) {
            MixInt(static_cast<int64_t>(v * scale + (v >= 0.0 ? 0.5 : -0.5)));
        }
        void MixString(const std::string& s) {
            MixU64(static_cast<uint64_t>(s.size()));
            for (unsigned char c : s) MixU64(c);
        }
        void MixWString(const std::wstring& s) {
            MixU64(static_cast<uint64_t>(s.size()));
            for (wchar_t c : s) MixU64(static_cast<uint64_t>(c));
        }
        uint64_t Finish() const { return m_hash; }
    private:
        uint64_t m_hash = 14695981039346656037ULL;
    };

    void InvalidateFrameSignature();
    bool ShouldSkipUnchangedFrame(uint64_t contentHash);
    uint64_t GetSkippedFrameCount() const;

    virtual void OnPopulateRenderContext(RenderContext& ctx) { (void)ctx; }
    void UpdateCustomLayout();
    bool RenderCustomLayout();

    // 缩放辅助：GetEffectiveScale() 返回应用平台基准后的逻辑缩放（不含 Windows DPI 倍率），
    // GetUiScale() 返回 GetEffectiveScale() * GetDpiScale()（仅用于按 96-DPI 基准建模的组件/弹窗）
    float GetEffectiveScale() const;
    float GetUiScale() const;

    // 平台无关初始位置、背景渲染、离屏帧与矢量图标工具
    void EnsureInitialPosition(int width, int height, int defaultX, int defaultY, bool configLoaded);
    ICanvas& GetMeasureCanvas();
    ICanvas* BeginLayeredFrame(int targetW, int targetH, int& outRenderW, int& outRenderH);
    ICanvas* BeginLayeredFrameImmediate(int targetW, int targetH, int& outRenderW, int& outRenderH,
        PointI* outAnchoredDstPos = nullptr, bool* outHasAnchoredDstPos = nullptr);
    bool CommitLayeredFrame(const PointI* pDstPos = nullptr);
    void DrawWidgetBackground(
        ICanvas& canvas,
        const RectF& rect,
        float radius,
        Color topColor,
        Color bottomColor,
        Color borderColor,
        float borderWidth = 1.0f) const;
    bool DrawHeaderIcon(ICanvas& canvas, float x, float y, float sizePx) const;

    void SetInlineRenameTarget(float textLeftX, float textCenterY, float rightReservePx = 10.0f);
    void ClearInlineRenameTarget();
    virtual bool GetRenamePopupAnchorRect(const RectI& widgetRect, int defaultBoxW, int defaultBoxH, RectI& outRect) const {
        (void)widgetRect; (void)defaultBoxW; (void)defaultBoxH; (void)outRect;
        return false;
    }

    // 窗口/显示器查询与定时器包装
    float GetDpiScale() const;
    RectI GetWindowBounds() const;
    void MoveWindowScreen(int screenX, int screenY);
    bool GetMonitorBounds(MonitorBounds& outBounds) const;
    PointI GetCursorScreenPos() const;
    PointI GetCursorClientPos() const;
    int GetDragThreshold() const;
    void StartTimer(uint32_t timerId, uint32_t intervalMs);
    void StopTimer(uint32_t timerId);

    // 交互与事件钩子（由子类按需重写，彻底脱离 Win32 MSG/WPARAM/LPARAM）
    virtual bool SupportsInteractiveClick() const { return false; }
    virtual bool HitTestInteractive(PointI clientPt) const { (void)clientPt; return false; }
    virtual bool ShouldDragWindowAt(PointI clientPt) const {
        return !SupportsInteractiveClick() && !HitTestInteractive(clientPt);
    }
    virtual CursorShape HitTestCursor(PointI clientPt) const {
        return HitTestInteractive(clientPt) ? CursorShape::Hand : CursorShape::Default;
    }
    virtual bool HandleDoubleClick(PointI clientPt);
    virtual void OnPointerMove(PointI clientPt) { (void)clientPt; }
    virtual void OnPointerLeave() {}
    virtual bool OnPointerDown(PointI clientPt, bool isRight) { (void)clientPt; (void)isRight; return false; }
    virtual void OnPointerUp(PointI clientPt, bool isRight) { (void)clientPt; (void)isRight; }
    virtual void OnCaptureLost() {}
    virtual void OnWidgetClick(PointI clientPt) { (void)clientPt; }
    virtual void OnTimer(uint32_t timerId) { (void)timerId; }
    virtual void OnPositionChanged(int x, int y);
    virtual void ShowContextMenu(PointI screenPt);

    // 通用轻量 60fps 帧动画驱动（Timer 9002）
    void StartAnimationLoop(uint32_t intervalMs = 16);
    void StopAnimationLoop();
    bool IsAnimationLoopRunning() const { return m_isChildAnimating; }
    virtual void OnAnimationFrame(float dtSec) { (void)dtSec; }

    void ResolveAnchoredPosition(int width, int height, int defaultX, int defaultY, int& outX, int& outY) const;
    bool ResolveResizedScreenOrigin(int width, int height, RectI& outCurRc, int& outScreenX, int& outScreenY) const;
    void ApplyResizedBounds(int width, int height);
    void UpdateSizeSmooth(int targetW, int targetH);

    bool CreateWidgetWindow(const std::wstring& title, int x, int y, int w, int h);
    bool RecreateLostWindow();
    void RecreateWindowForLayerChange(int width, int height);
    void ApplyWindowLayerInternal(int layer);
    void ApplyClickThroughInternal(bool enable);

    // IWidgetWindowHost 接口实现
    bool IsShownAllowed() const override { return IsWindowShownAllowed(); }
    int GetCurrentLayer() const override { return m_layer; }
    bool IsWidgetClickThrough() const override { return m_clickThrough; }
    CursorShape OnWindowHitTestCursor(PointI clientPt) const override { return HitTestCursor(clientPt); }
    bool OnWindowShouldDragAt(PointI clientPt) const override { return ShouldDragWindowAt(clientPt); }
    bool OnWindowHandleDoubleClick(PointI clientPt) override { return HandleDoubleClick(clientPt); }
    void OnWindowPointerMove(PointI clientPt) override;
    void OnWindowPointerLeave() override;
    void OnWindowPointerDown(PointI clientPt, bool isRight) override;
    void OnWindowPointerUp(PointI clientPt, bool isRight) override;
    void OnWindowCaptureLost() override;
    void OnWindowPositionChanged(int screenX, int screenY) override { OnPositionChanged(screenX, screenY); }
    void OnWindowDragEnded(int /*screenX*/, int /*screenY*/) override {}
    void OnWindowTimer(uint32_t timerId) override;
    void OnWindowContextMenu(PointI screenPt) override { ShowContextMenu(screenPt); }
    void OnWindowLayerRedrawNeeded() override;
    void OnWindowDestroying() override {}
    void OnWindowDestroyedUnexpectedly() override;

    std::unique_ptr<IPlatformWindow> m_window;
    IWidgetHost* m_host = nullptr;
    std::string m_widgetId;
    std::string m_instanceId;
    std::wstring m_pluginDir;
    bool m_multiple = false;
    RenderContext m_renderContext;
    LayeredCanvas m_canvas;
    std::unique_ptr<IPrimitive> m_customLayout;
    bool m_isAutoHiddenForFullScreen = false;

    // 通用持久化状态字段
    std::string m_customName;
    bool m_visible = true;
    int m_layer = 0;
    bool m_clickThrough = false;
    float m_scaleFactor = 1.0f;
    int m_opacityMode = 20;
    std::string m_backgroundImage;
    std::string m_backgroundImageMode = "cover";
    float m_backgroundImageOpacity = 1.0f;
    int m_posX = INT_MIN;
    int m_posY = INT_MIN;
    bool m_hasAnchorX = false;
    bool m_anchorRight = false;
    int m_anchorOffsetX = 0;
    bool m_hasAnchorY = false;
    bool m_anchorBottom = false;
    int m_anchorOffsetY = 0;
    bool m_hasExplicitPosX = false;
    bool m_hasExplicitPosY = false;

    float m_animCurrentWidth = 0.0f;
    float m_animCurrentHeight = 0.0f;
    int m_animTargetWidth = 0;
    int m_animTargetHeight = 0;
    bool m_isSizeAnimating = false;
    bool m_isChildAnimating = false;
    bool m_isIntentionalDestroy = false;
    std::chrono::steady_clock::time_point m_lastAnimFrameTime;
    bool m_isPointerDown = false;
    bool m_isDragMoved = false;
    PointI m_pressScreenPt{};
    PointI m_pressWinPos{};

private:
    struct Impl;
    std::unique_ptr<Impl> m_impl;
    static constexpr uint32_t kSizeAnimTimerId = 9001;
    static constexpr uint32_t kChildAnimTimerId = 9002;
};

} // namespace Monitor
