#pragma once
#include "Common/SdkExport.h"
#include "Common/JsonValue.h"
#include <string>

namespace Monitor {

// 基于 JsonValue 的配置文件读写封装 (兼容扁平字段与嵌套 Layout/数组 无损保序写回)
class WIDGETSDK_API JsonConfig {
public:
    JsonConfig() : m_root(JsonValue::MakeObject()) {}

    bool Load(const std::wstring& filePath);
    bool Save(const std::wstring& filePath) const;

    bool GetBool(const std::string& key, bool defVal) const;
    int GetInt(const std::string& key, int defVal) const;
    float GetFloat(const std::string& key, float defVal) const;
    std::string GetString(const std::string& key, const std::string& defVal) const;
    const JsonValue* GetValue(const std::string& key) const;
    const JsonValue& Root() const { return m_root; }

    void SetBool(const std::string& key, bool val);
    void SetInt(const std::string& key, int val);
    void SetFloat(const std::string& key, float val);
    void SetString(const std::string& key, const std::string& val);
    void SetValue(const std::string& key, JsonValue val);
    void Remove(const std::string& key);

private:
    JsonValue m_root;
};

} // namespace Monitor
