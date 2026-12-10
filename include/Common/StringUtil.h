#pragma once
#include "Common/SdkExport.h"
#include <string>
#include <vector>
#include <cstdint>

namespace Monitor {

enum class UnitStyle : int {
    Compact = 0,  // K/s, M/s, G/s 与 K, M, G（1024 进制）
    Standard = 1, // KB/s, MB/s, GB/s 与 KB, MB, GB（1024 进制）
};

class WIDGETSDK_API StringUtil {
public:
    static std::wstring Utf8ToWide(const std::string& utf8Str);
    static std::string WideToUtf8(const std::wstring& wideStr);

    static void SetUnitStyle(UnitStyle style);
    static UnitStyle GetUnitStyle();
    static UnitStyle ParseUnitStyle(const std::string& key);
    static std::string UnitStyleToString(UnitStyle style);

    static void SetNetSpeedBits(bool bits);
    static bool IsNetSpeedBits();

    static std::wstring FormatBytes(uint64_t bytes);
    static void SplitBytes(uint64_t bytes, std::wstring& outVal, std::wstring& outUnit);
    static void SplitCapacityPair(double usedGb, double totalGb, double fallbackPct, std::wstring& outVal, std::wstring& outUnit);
    static std::wstring FormatCapacityPair(double usedGb, double totalGb, double fallbackPct);
    static std::wstring FormatNetSpeed(double bytesPerSec);
    static std::wstring FormatDiskSpeed(double bytesPerSec);
    static std::wstring GetMaxNetSpeedSample();
    static std::wstring GetMaxDiskSpeedSample();
    static std::wstring FormatTimeSpan(int64_t totalSeconds);
    static std::wstring GetExePath();
    static std::wstring GetExeDir();
    static std::wstring ResolveAppSubDir(const std::wstring& subDirName);
    static bool EqualsIgnoreCase(const std::wstring& a, const std::wstring& b);
    static bool EqualsIgnoreCase(const std::string& a, const std::string& b);
    static std::string ToLowerAscii(std::string s);
    static std::wstring TrimWide(const std::wstring& s);
    static std::wstring ReplaceAll(std::wstring text, const std::wstring& from, const std::wstring& to);
    static std::string ReplaceAll(std::string text, const std::string& from, const std::string& to);
    static std::string BytesToHex(const uint8_t* data, size_t len, bool uppercase = false);
    static bool DecodeBase64(const std::string& input, bool urlSafe, std::vector<uint8_t>& outBytes);
};

} // namespace Monitor
