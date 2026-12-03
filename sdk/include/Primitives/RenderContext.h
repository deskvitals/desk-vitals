#pragma once
#include "Common/SdkExport.h"
#include <set>
#include <string>
#include <unordered_map>

namespace Monitor {

struct MetricValue {
    double value = 0.0;
    std::wstring text;
    std::wstring unit;
    bool valid = true;
};

// 标准化指标字典与场景上下文 (解耦组件数据采集与图元展示)
class WIDGETSDK_API RenderContext {
public:
    void Clear();

    void SetMetric(const std::string& key, double value, const std::wstring& text, const std::wstring& unit = L"");
    void SetTextMetric(const std::string& key, const std::wstring& text);
    const MetricValue* FindMetric(const std::string& key) const;

    void SetMode(const std::string& mode, bool active = true);
    bool HasMode(const std::string& mode) const;
    bool MatchesDisplayMode(const std::string& displayMode) const;

    void SetWidgetOpacity(int opacityPercent) { m_widgetOpacity = opacityPercent; }
    int GetWidgetOpacity() const { return m_widgetOpacity; }

    void SetAssetBaseDir(const std::wstring& dir) { m_assetBaseDir = dir; }
    const std::wstring& GetAssetBaseDir() const { return m_assetBaseDir; }

    void SetPluginAssetDir(const std::wstring& dir) { m_pluginAssetDir = dir; }
    const std::wstring& GetPluginAssetDir() const { return m_pluginAssetDir; }

    // 解析相对资源路径：优先匹配用户配置目录覆盖文件，不存在则回退至插件自身目录
    std::wstring ResolveAssetPath(const std::wstring& path) const;

private:
    std::unordered_map<std::string, MetricValue> m_metrics;
    std::set<std::string> m_modes;
    int m_widgetOpacity = 20;
    std::wstring m_assetBaseDir;
    std::wstring m_pluginAssetDir;
};

} // namespace Monitor
