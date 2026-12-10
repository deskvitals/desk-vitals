#pragma once
#include "Common/Platform.h"
#include "Common/SdkExport.h"
#include "Platform/ScreenDetector.h"
#include "Graphics/ICanvas.h"
#include "UI/MenuTree.h"
#include <string>

namespace Monitor {

// 由宿主从 widget.json 清单解析并在 Initialize() 阶段统一注入插件实例的元数据
struct WidgetMetadata {
    std::string id;
    std::string instanceId;
    std::wstring pluginDir;
    bool multiple = false;
};

// 跨平台桌面组件核心契约 (v106)
class WIDGETSDK_API IWidget {
public:
    virtual ~IWidget() = default;

    // 两阶段初始化入口：由宿主注入清单元数据后驱动配置加载与窗口创建，避免构造期虚函数调用
    virtual bool Initialize(const WidgetMetadata& meta) = 0;

    virtual std::string GetWidgetId() const = 0;
    virtual std::string GetInstanceId() const { return GetWidgetId(); }
    virtual bool IsMultiInstance() const { return false; }
    virtual std::wstring GetDisplayName() const = 0;

    // 托盘一级菜单中搭配组件图标展示的简短实例名（默认回退 GetDisplayName()）
    virtual std::wstring GetMenuLabel() const { return GetDisplayName(); }
    // 去重前的基础菜单名；宿主使用它为同名组件计算稳定编号
    virtual std::wstring GetMenuLabelBase() const { return GetMenuLabel(); }
    virtual std::string GetMenuLabelDataSourceId() const { return {}; }
    virtual bool HasCustomName() const { return false; }

    virtual bool DrawMenuIcon(ICanvas& canvas, float sizePx) const {
        (void)canvas;
        (void)sizePx;
        return false;
    }

    virtual bool IsVisible() const = 0;
    virtual void SetVisible(bool visible) = 0;

    virtual int GetLayer() const = 0;
    virtual void SetLayer(int layer) = 0;

    virtual bool IsClickThrough() const = 0;
    virtual void SetClickThrough(bool enable) = 0;

    virtual float GetScale() const = 0;
    virtual void SetScale(float scale) = 0;

    virtual int GetOpacityMode() const = 0;
    virtual void SetOpacityMode(int mode) = 0;

    virtual void Redraw() = 0;

    // 平台无关菜单树生成（托盘菜单与组件右键菜单共用）
    virtual MenuNode CreateMenuTree() = 0;

    // 全屏避让与屏幕场景统一通知接口 (由 ScreenDetector 一次扫描后共享下发)
    virtual void CheckFullScreenAvoidance() {}
    virtual void UpdateScreenState(const ScreenState& state) { (void)state; }

    // 底层原生窗口句柄（无窗口时返回 0）
    virtual NativeWindowHandle GetWindowHandle() const = 0;

    // 宿主全局配置、语言或数据源集合变更通知
    virtual void OnHostStateChanged() {}

    // 同类组件改名/增删/切源导致展示名或重名序号变化时的轻量刷新（仅更新标题与重绘，不重建订阅）
    virtual void OnWidgetTitlesChanged() { Redraw(); }

    // 切换语言时仅刷新用户配置文件中的 $schema 语言提示 URI（不覆盖其他配置字段）
    virtual void RefreshConfigSchemaUri() {}

    // 数据源快照更新通知（由宿主在主 UI 线程派发，组件按绑定关系决定是否重绘）
    virtual void OnDatasetUpdated(const std::string& datasetId) { (void)datasetId; }
};

} // namespace Monitor
