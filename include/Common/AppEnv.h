#pragma once
#include "Common/SdkExport.h"
#include <string>

namespace Monitor {

// 系统不可变元信息、窗口/互斥锁命名规范、环境变量与目录路径工厂
struct WIDGETSDK_API AppEnv {
    static const char* AppName();
    static const wchar_t* AppNameW();
    static const char* AppVersion();
    static const wchar_t* AppVersionW();
    static const char* AppShortVersion();
    static const wchar_t* AppShortVersionW();

    // 环境变量名：配置时覆盖默认 %APPDATA%/<AppName> 目录（用于测试隔离或便携模式）
    static const wchar_t* ConfigDirEnvVar();

    static const wchar_t* AutoStartValueName();
    static const wchar_t* StartupTaskId();
    static const wchar_t* SingleInstanceMutexName();
    static const wchar_t* MsgHostClassName();
    static const wchar_t* MsgHostWindowTitle();
    static const wchar_t* WidgetWindowClassName();
    static const wchar_t* DefaultWidgetTitle();
    static const wchar_t* TooltipClassName();
    static const char* BuiltInLocalDatasetId();

    static std::wstring GetConfigDir();
    static std::wstring GetLogDir();
    static std::wstring GetAppLogPath();
    static std::wstring GetCrashLogPath();
    static std::wstring GetWidgetConfigDir();
    static std::wstring GetDatasetConfigDir();
    static std::wstring GetAppConfigFilePath();
    static std::wstring GetWidgetConfigPath(const std::string& widgetId);
    static std::wstring GetWidgetInstanceConfigPath(const std::string& widgetId, const std::string& instanceId);
    static std::wstring GetDatasetConfigPath(const std::string& datasetId);

    // 将本地绝对路径转换为编辑器可识别的 file:/// URI
    static std::string PathToFileUri(const std::wstring& path);
    // 解析程序目录下按当前语言分发的 schemas/<lang>/<fileName> URI（供数据源与通用基础 Schema 使用）
    static std::string GetSchemaUri(const std::string& schemaFileName);
};

} // namespace Monitor
