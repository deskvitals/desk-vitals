#pragma once
#include "Common/SdkExport.h"
#include "Common/Win32Common.h"
#include "Widgets/IWidget.h"
#include "Widgets/IWidgetHost.h"
#include "Common/AppConfig.h"
#include "Common/JsonConfig.h"
#include "Primitives/IPrimitive.h"
#include "Primitives/RenderContext.h"
#include "UI/MenuBuilder.h"
#include "UI/RenderHelper.h"
#include "UI/Win32Native.h"
#include <windows.h>
#include <chrono>
#include <climits>
#include <functional>

namespace Monitor {

class WIDGETSDK_API BaseWidget : public IWidget {
public:
    struct InitialRect {
        int x = 100;
        int y = 100;
        int width = 260;
        int height = 120;
    };

    explicit BaseWidget(IWidgetHost* host = nullptr, std::string instanceId = "");
    virtual ~BaseWidget();

    bool Initialize(const WidgetMetadata& meta) override;

    std::string GetWidgetId() const override { return m_widgetId; }
    std::string GetInstanceId() const override { return m_instanceId.empty() ? GetWidgetId() : m_instanceId; }
    bool IsMultiInstance() const override { return m_multiple; }
    std::wstring GetDisplayName() const override;
    std::wstring GetMenuLabel() const override;
    std::wstring GetMenuLabelBase() const override;
    bool HasCustomName() const override { return !m_customName.empty(); }
    const std::wstring& GetPluginDir() const { return m_pluginDir; }
    HWND GetHwnd() const override { return m_hWnd; }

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

    virtual void Redraw() = 0;
    void CheckFullScreenAvoidance() override;
    void UpdateScreenState(const ScreenState& state) override;

    // 基础菜单构建与通用命令处理 (高内聚多态分发)
    MenuNode CreateMenuTree();
    void BuildMenu(HMENU hMenu, int baseCmdId) override;
    bool HandleMenuCommand(int cmd, int baseCmdId) override;
    virtual void OpenConfigFile();

    enum CommonMenuOffset {
        CMD_VISIBLE = 1,
        CMD_CLICK_THROUGH = 2,
        CMD_LAYER_TOP = 11,
        CMD_LAYER_DESKTOP = 12,
        CMD_LAYER_WALLPAPER = 13,
        CMD_OPACITY_BASE = 30, // 30..40 for 0%..100%
        CMD_RENAME = 86,
        CMD_CONFIG = 87,
        CMD_NEW_INSTANCE = 88,
        CMD_REFRESH = 89,
        CMD_DELETE_INSTANCE = 91
    };

    static int NormalizeOpacityMode(int mode);
    std::function<void()> OnStateChanged;

protected:
    // 两阶段生命周期挂钩：提供默认窗口几何参数与初始化完成回调（默认配置统一由插件目录 config.json 驱动）
    virtual InitialRect GetInitialRect(int screenW, int screenH) const;
    virtual void OnInitialized() {}

    // 组件作用域本地化快捷接口：自动拼接 "<WidgetId>.<key>"
    std::wstring Tr(const std::string& key) const;

    std::wstring GetDefaultLabelBase() const;
    // 子类专属菜单构建挂钩：通过 MenuBuilder 直接扩展/修改菜单树并绑定回调，无需管理命令 ID
    virtual void OnBuildCustomSubmenus(MenuBuilder& menu) {}
    // 当前实例是否作为独立窗口展示；返回 false（如已合并进总览表格）时自动隐藏窗口外观菜单并扁平化常用动作
    virtual bool ShouldShowWindowAppearanceMenu() const { return true; }
    virtual void OnRefresh() {}
    virtual void OnVisibilityChanged(bool visible) { (void)visible; }

    // 数据源按需字段订阅挂钩：组件重写此方法向 IDatasetManager 上报各绑定数据源的当前展示字段掩码
    std::string GetSubscriberKey() const { return GetWidgetId() + "/" + GetInstanceId(); }
    std::wstring GetUniqueFileStem() const;
    std::wstring FormatDuplicateLabel(const std::wstring& baseLabel) const;
    void SyncDatasetSubscriptions();
    virtual void OnSyncDatasetSubscriptions(IDatasetManager& dm, const std::string& subscriberKey) {
        (void)dm; (void)subscriberKey;
    }

    // 子类专属配置持久化挂钩 (默认配置存于 <PluginDir>/config.json；用户配置单实例为 widgets/<WidgetId>.json，多实例为 widgets/<WidgetId>_<Id>.json)
    // Schema 默认优先查找插件自身 <PluginDir>/schemas/<lang>.schema.json，不存在时回退宿主公共 widget-base.schema.json
    virtual std::string GetConfigSchemaName() const { return "widget-base.schema.json"; }
    std::string ResolveConfigSchemaUri() const;
    virtual void OnLoadCustomConfig(const JsonConfig& cfg) {}
    virtual void OnSaveCustomConfig(JsonConfig& cfg) const {}
    void ApplyConfigObject(const JsonConfig& cfg, bool applyVisibility = true, bool applyPosition = true);
    bool LoadWidgetConfig();
    void SaveWidgetConfig() const;
    std::wstring GetDefaultConfigPath() const;
    std::wstring GetOwnConfigPath() const;

    bool HasCustomLayout() const { return m_customLayout != nullptr; }
    virtual bool IsWindowShownAllowed() const { return IsVisible() && !m_isAutoHiddenForFullScreen; }
    bool ShouldSkipRender() const { return !m_hWnd || !IsWindowShownAllowed(); }
    void UpdateCustomLayout();
    bool RenderCustomLayout();

    // 零闭包开销的初始坐标越界修正、通用背景(含背景图)与分层窗口帧绘制方法
    void EnsureInitialPosition(int width, int height, int defaultX, int defaultY, bool configLoaded);
    Gdiplus::Graphics* BeginLayeredFrame(int targetW, int targetH, int& outRenderW, int& outRenderH);
    bool CommitLayeredFrame(const POINT* pDstPos = nullptr) { return m_canvas.Commit(m_hWnd, pDstPos); }
    void DrawWidgetBackground(
        Gdiplus::Graphics& g,
        const Gdiplus::Rect& rect,
        int radius,
        Gdiplus::Color topColor,
        Gdiplus::Color bottomColor,
        Gdiplus::Color borderColor,
        float borderWidth = 1.0f) const;
    // 在指定坐标平铺绘制组件自带的 DrawMenuIcon 矢量图标（用于卡片标题栏等位置）
    bool DrawHeaderIcon(Gdiplus::Graphics& g, float x, float y, float sizePx) const;
    // 允许子类声明行内重命名标题文本锚点（客户区像素坐标：左边界与垂直中心）
    void SetInlineRenameTarget(float textLeftX, float textCenterY, float rightReservePx = 10.0f);
    void ClearInlineRenameTarget();
    // 允许子类完全自定义行内重命名编辑框相对于窗口矩形 (widgetRect) 的屏幕坐标区域；返回 true 时使用 outRect
    virtual bool GetRenamePopupAnchorRect(const RECT& widgetRect, int defaultBoxW, int defaultBoxH, RECT& outRect) const {
        (void)widgetRect; (void)defaultBoxW; (void)defaultBoxH; (void)outRect;
        return false;
    }

    HWND m_hWnd = nullptr;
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
    int m_anchorOffsetX = 0; // 相对屏幕左/右边缘的逻辑像素偏移 (96-DPI DIP)
    bool m_hasAnchorY = false;
    bool m_anchorBottom = false;
    int m_anchorOffsetY = 0; // 相对屏幕上/下边缘的逻辑像素偏移 (96-DPI DIP)
    bool m_hasExplicitPosX = false;
    bool m_hasExplicitPosY = false;

    // 交互式组件开关（如加速球/按钮类组件）：开启后整个客户区既支持拖拽移动，也支持轻点触发 OnWidgetClick
    virtual bool SupportsInteractiveClick() const { return false; }
    virtual void OnWidgetClick(POINT clientPt) { (void)clientPt; }

    // 通用轻量 60fps 帧动画驱动（Timer 9002），供任意插件驱动自身矢量动画
    void StartAnimationLoop(UINT intervalMs = 16);
    void StopAnimationLoop();
    bool IsAnimationLoopRunning() const { return m_isChildAnimating; }
    virtual void OnAnimationFrame(float dtSec) { (void)dtSec; }

    // 尺寸平滑过渡状态（变宽保底防贴边微缓动 + 变窄丝滑阻尼回缩）
    float m_animCurrentWidth = 0.0f;
    float m_animCurrentHeight = 0.0f;
    int m_animTargetWidth = 0;
    int m_animTargetHeight = 0;
    bool m_isSizeAnimating = false;
    bool m_isChildAnimating = false;
    bool m_isIntentionalDestroy = false;
    std::chrono::steady_clock::time_point m_lastAnimFrameTime;
    bool m_isPointerDown = false;
    bool m_isDragMoving = false;
    POINT m_pressScreenPt{};
    POINT m_pressWinPos{};

    void ResolveAnchoredPosition(int width, int height, int defaultX, int defaultY, int& outX, int& outY) const;
    bool ResolveResizedScreenOrigin(int width, int height, RECT& outCurRc, int& outScreenX, int& outScreenY) const;
    void ApplyResizedBounds(int width, int height);
    void UpdateSizeSmooth(int targetW, int targetH);
    void RecreateLostWindow();
    static VOID CALLBACK RecreateWidgetTimerProc(HWND, UINT, UINT_PTR timerId, DWORD);

    bool CreateWidgetWindow(const wchar_t* title, int x, int y, int w, int h);
    void ApplyWindowLayerInternal(int layer);
    void ApplyClickThroughInternal(bool enable);
    void CheckDesktopHostHealth();

    virtual LRESULT HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam);
    virtual void OnPositionChanged(int x, int y);
    virtual void ShowContextMenu(POINT pt);

private:
    std::vector<MenuActionEntry> m_menuActions;
    int m_menuBaseCmdId = 0;
    bool m_hasMenuActions = false;
    static LRESULT CALLBACK StaticWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
};

} // namespace Monitor
