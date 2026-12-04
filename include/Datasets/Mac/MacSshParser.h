#pragma once
#include "Common/SdkExport.h"
#include "Datasets/DatasetSnapshot.h"
#include <chrono>
#include <cstdint>
#include <string>
#include <unordered_map>

namespace Monitor {

// 远端 macOS SSH 差值采样状态（纯标准 C++，供 MacSshDataset 与单元测试共用）
struct MacSshState {
    struct ProcCounter {
        uint64_t rxBytes = 0;
        uint64_t txBytes = 0;
    };

    struct ProcCumulative {
        uint64_t downBytes = 0;
        uint64_t upBytes = 0;
        uint64_t lastSeq = 0;
    };

    bool hasPrevSample = false;
    bool hasPrevTime = false;
    double prevRemoteEpoch = 0.0;
    std::chrono::steady_clock::time_point prevSampleTime{};

    uint64_t prevNetRx = 0;
    uint64_t prevNetTx = 0;
    std::string prevNetIface;
    bool hasPrevNet = false;

    uint64_t prevDiskReadBytes = 0;
    uint64_t prevDiskWriteBytes = 0;
    bool hasPrevDiskIo = false;

    std::unordered_map<std::string, ProcCounter> prevProcs;
    std::unordered_map<std::string, ProcCumulative> procCumulative;
    uint64_t procSeq = 0;
    bool hasProcBaseline = false;

    void Reset() {
        hasPrevSample = false;
        hasPrevTime = false;
        prevRemoteEpoch = 0.0;
        prevNetIface.clear();
        hasPrevNet = false;
        hasPrevDiskIo = false;
        prevProcs.clear();
        hasProcBaseline = false;
    }

    void ResetProcessSession() {
        procCumulative.clear();
        prevProcs.clear();
        procSeq = 0;
        hasProcBaseline = false;
    }
};

// 零依赖 macOS SSH 命令构造与输出块解析器（top / sysctl / vm_stat / df / ioreg / netstat / nettop）
class WIDGETSDK_API MacSshParser {
public:
    static constexpr const char* kBlockEndMarker = "__AIMON_END__";

    static std::wstring BuildRemoteLoopCommand(uint32_t fieldsMask, int intervalMs);
    static bool ParseBlock(const char* data, size_t len, MacSshState& state, DatasetSnapshot& outSnap);
};

} // namespace Monitor
