#pragma once
#include "Common/SdkExport.h"
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace Monitor {

// 轻量通用 JSON AST (支持对象、数组、基本类型，保序读写且无 <regex>/第三方依赖)
class WIDGETSDK_API JsonValue {
public:
    enum class Type { Null, Bool, Number, String, Array, Object };

    JsonValue() = default;
    static JsonValue MakeNull() { return JsonValue(); }
    static JsonValue MakeBool(bool v);
    static JsonValue MakeInt(int v);
    static JsonValue MakeInt64(int64_t v);
    static JsonValue MakeDouble(double v);
    static JsonValue MakeString(const std::string& v);
    static JsonValue MakeArray();
    static JsonValue MakeObject();

    Type GetType() const { return m_type; }
    bool IsNull() const { return m_type == Type::Null; }
    bool IsBool() const { return m_type == Type::Bool; }
    bool IsNumber() const { return m_type == Type::Number; }
    bool IsString() const { return m_type == Type::String; }
    bool IsArray() const { return m_type == Type::Array; }
    bool IsObject() const { return m_type == Type::Object; }

    bool AsBool(bool defVal = false) const;
    int AsInt(int defVal = 0) const;
    double AsDouble(double defVal = 0.0) const;
    float AsFloat(float defVal = 0.0f) const;
    std::string AsString(const std::string& defVal = "") const;

    const std::vector<JsonValue>& AsArray() const { return m_array; }
    std::vector<JsonValue>& AsArrayMutable() { return m_array; }
    const std::vector<std::pair<std::string, JsonValue>>& AsObject() const { return m_object; }

    const JsonValue* Get(const std::string& key) const;
    JsonValue* GetMutable(const std::string& key);
    void Set(const std::string& key, JsonValue val);
    void Remove(const std::string& key);
    void PushBack(JsonValue val);

    bool GetBool(const std::string& key, bool defVal) const;
    int GetInt(const std::string& key, int defVal) const;
    float GetFloat(const std::string& key, float defVal) const;
    double GetDouble(const std::string& key, double defVal) const;
    std::string GetString(const std::string& key, const std::string& defVal) const;

    static bool Parse(const std::string& text, JsonValue& out);
    static bool ParseFile(const std::wstring& filePath, JsonValue& out);
    std::string Dump(int indent = 2) const;
    bool SaveFile(const std::wstring& filePath, int indent = 2) const;

private:
    Type m_type = Type::Null;
    bool m_bool = false;
    double m_number = 0.0;
    std::string m_string;
    std::vector<JsonValue> m_array;
    std::vector<std::pair<std::string, JsonValue>> m_object;

    void DumpToStream(std::ostringstream& ss, int indent, int depth) const;
};

} // namespace Monitor
