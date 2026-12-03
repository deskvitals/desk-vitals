#pragma once
#include "Common/SdkExport.h"
#include <string>
#include <map>
#include <vector>

namespace Monitor {

struct LanguageItem {
    std::string code;      // 如 "zh-CN"
    std::wstring name;     // 如 "简体中文" 或文件名
};

class WIDGETSDK_API I18n {
public:
    static void Initialize(const std::string& preferredLang);
    static void SetLanguage(const std::string& langCode);
    static std::string GetCurrentLanguage();

    static std::wstring T(const std::string& key);
    static std::wstring T(const std::string& prefix, const std::string& key);

    static void RegisterWidgetLangDir(const std::string& widgetId, const std::wstring& widgetDir);
    static void UnregisterAllWidgetLangDirs();

    static std::vector<LanguageItem> GetAvailableLanguages();

private:
    static std::wstring GetLangDir();
    static void LoadLanguageFile(const std::wstring& filePath, std::map<std::string, std::wstring>& dict, const std::string& defaultPrefix = "");
};

} // namespace Monitor
