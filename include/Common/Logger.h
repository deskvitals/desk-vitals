#pragma once
#include "Common/SdkExport.h"
#include <string>

namespace Monitor {

// 轻量线程安全日志文件记录器（写入 <LogDir>/app.log，UTF-8 编码）
class WIDGETSDK_API Logger {
public:
    static void Info(const std::string& message);
    static void Warn(const std::string& message);
    static void Error(const std::string& message);
    static void Write(const char* level, const std::string& message);
};

} // namespace Monitor
