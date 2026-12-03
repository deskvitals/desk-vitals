#pragma once
#include "Common/SdkExport.h"
#include <string>

namespace Monitor {

// 用户可持久化配置中心（读写 <ConfigDir>/app.json）
struct WIDGETSDK_API AppConfig {
    static constexpr int kCurrentConfigVersion = 1;

    int configVersion = kCurrentConfigVersion;
    bool autoStart = false;
    std::string language = "zh-CN";
    std::string unitStyle = "compact"; // compact | standard
    bool netSpeedBits = false;

    static AppConfig& Instance();
    bool Load();
    bool Save();
};

} // namespace Monitor
