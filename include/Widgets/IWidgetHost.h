#pragma once
#include "Common/SdkExport.h"
#include <cstddef>
#include <cstdint>
#include <string>

namespace Monitor {

class IWidget;
class IDatasetManager;

class WIDGETSDK_API IWidgetHost {
public:
    virtual ~IWidgetHost() = default;

    // 通用宿主指令分发通道 (例如 "telemetry.reset_session")，避免基础宿主接口耦合具体组件业务方法
    virtual bool ExecuteHostCommand(const std::string& command) {
        (void)command;
        return false;
    }

    // 多实例生命周期管理 (由宿主主消息循环安全异步执行)
    virtual bool CreateWidgetInstance(const std::string& widgetId) = 0;
    virtual bool RemoveWidgetInstance(const std::string& widgetId, const std::string& instanceId) = 0;

    // 通知宿主组件可见性/能力需求已变更，便于即时同步按需遥测采集掩码
    virtual void NotifyWidgetStateChanged() {}

    // 通知宿主刚结束一次窗口/菜单交互，请求在下一帧采样重绘前静默回收系统冷页
    virtual void RequestMemoryTrim() {}

    // 获取宿主统一数据源管理器（用于组件绑定 1 个或多个数据源并按展示字段并集驱动采集）
    virtual IDatasetManager* GetDatasetManager() { return nullptr; }

    // 返回同组件类型、同基础菜单名实例中的 1-based 序号
    virtual size_t GetWidgetMenuLabelOrdinal(const IWidget* widget, const std::wstring& baseLabel) const {
        (void)widget;
        (void)baseLabel;
        return 1;
    }
};

// 跨平台 C-ABI 导出与加载函数契约
typedef IWidget* (*CreateWidgetFn)(IWidgetHost* host);
typedef IWidget* (*CreateWidgetInstanceFn)(IWidgetHost* host, const char* instanceId);
typedef void (*DestroyWidgetFn)(IWidget* widget);
typedef uint32_t (*GetWidgetApiVersionFn)();

constexpr uint32_t WIDGET_API_VERSION = 106;

} // namespace Monitor

// 单实例组件动态库统一 C-ABI 导出宏
#define DECLARE_WIDGET_PLUGIN(WidgetClass)                                          \
    extern "C" {                                                                    \
        MON_PLUGIN_EXPORT uint32_t GetWidgetApiVersion() {                          \
            return Monitor::WIDGET_API_VERSION;                                     \
        }                                                                           \
        MON_PLUGIN_EXPORT Monitor::IWidget* CreateWidget(                           \
            Monitor::IWidgetHost* host) {                                           \
            return new WidgetClass(host);                                           \
        }                                                                           \
        MON_PLUGIN_EXPORT void DestroyWidget(Monitor::IWidget* widget) {            \
            delete widget;                                                          \
        }                                                                           \
    }

// 多实例组件动态库统一 C-ABI 导出宏 (兼容 CreateWidget 与带 instanceId 的 CreateWidgetInstance)
#define DECLARE_MULTI_WIDGET_PLUGIN(WidgetClass)                                    \
    extern "C" {                                                                    \
        MON_PLUGIN_EXPORT uint32_t GetWidgetApiVersion() {                          \
            return Monitor::WIDGET_API_VERSION;                                     \
        }                                                                           \
        MON_PLUGIN_EXPORT Monitor::IWidget* CreateWidget(                           \
            Monitor::IWidgetHost* host) {                                           \
            return new WidgetClass(host, "");                                       \
        }                                                                           \
        MON_PLUGIN_EXPORT Monitor::IWidget* CreateWidgetInstance(                   \
            Monitor::IWidgetHost* host, const char* instanceId) {                   \
            return new WidgetClass(host, instanceId ? instanceId : "");             \
        }                                                                           \
        MON_PLUGIN_EXPORT void DestroyWidget(Monitor::IWidget* widget) {            \
            delete widget;                                                          \
        }                                                                           \
    }
