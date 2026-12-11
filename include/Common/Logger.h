#pragma once
#include "Common/SdkExport.h"
#include <string>

namespace Monitor {

// 轻量线程安全按天轮转日志文件记录器（写入 <LogDir>/app-YYYY-MM-DD.log，UTF-8 正序追加，自动保留最近 30 天）
class WIDGETSDK_API Logger {
public:
    static constexpr int kDefaultRetentionDays = 30;

    static void Info(const std::string& message);
    static void Warn(const std::string& message);
    static void Error(const std::string& message);
    static void Write(const char* level, const std::string& message);

    // 清理 logDir 下超过 retentionDays 天的 app-YYYY-MM-DD.log（todayYyyymmdd=0 时取当前本地日期，返回清理文件数）
    static size_t PruneExpiredLogs(
        const std::wstring& logDir,
        int retentionDays = kDefaultRetentionDays,
        int todayYyyymmdd = 0);
};

} // namespace Monitor
