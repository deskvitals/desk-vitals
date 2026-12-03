#pragma once
#include "Common/SdkExport.h"
#include "Datasets/DatasetSnapshot.h"
#include <chrono>
#include <cstdint>
#include <string>
#include <unordered_map>

namespace Monitor {

// Linux /proc 与 ss 持久化差值采样状态（独立纯 C++ 结构，供 LinuxSshDataset 及单元测试共用）
struct LinuxProcState {
    struct SocketCounter {
        uint64_t rxBytes = 0;
        uint64_t txBytes = 0;
    };

    struct ProcCumulative {
        uint64_t downBytes = 0;
        uint64_t upBytes = 0;
        uint64_t lastSeq = 0;
    };

    bool hasPrevSample = false;
    bool hasPrevUptime = false;
    double prevRemoteUptime = 0.0;
    uint64_t prevCpuTotal = 0;
    uint64_t prevCpuIdle = 0;
    uint64_t prevNetRx = 0;
    uint64_t prevNetTx = 0;
    std::string prevNetIface;
    bool hasPrevDiskStats = false;
    uint64_t prevDiskReadSectors = 0;
    uint64_t prevDiskWriteSectors = 0;
    std::chrono::steady_clock::time_point prevSampleTime{};

    struct ProcDiskCumulative {
        uint64_t readBytes = 0;
        uint64_t writeBytes = 0;
        uint64_t lastSeq = 0;
    };

    std::unordered_map<std::string, SocketCounter> prevSockets;
    std::unordered_map<std::string, ProcCumulative> procCumulative;
    uint64_t procSeq = 0;
    bool hasProcBaseline = false;

    std::unordered_map<std::string, SocketCounter> prevDiskProcs;
    std::unordered_map<std::string, ProcDiskCumulative> procDiskCumulative;
    uint64_t procDiskSeq = 0;
    bool hasProcDiskBaseline = false;

    void Reset() {
        hasPrevSample = false;
        hasPrevUptime = false;
        prevRemoteUptime = 0.0;
        prevNetIface.clear();
        hasPrevDiskStats = false;
        prevDiskReadSectors = 0;
        prevDiskWriteSectors = 0;
        prevSockets.clear();
        hasProcBaseline = false;
        prevDiskProcs.clear();
        hasProcDiskBaseline = false;
    }

    void ResetProcessSession() {
        procCumulative.clear();
        prevSockets.clear();
        procSeq = 0;
        hasProcBaseline = false;
    }

    void ResetDiskProcessSession() {
        procDiskCumulative.clear();
        prevDiskProcs.clear();
        procDiskSeq = 0;
        hasProcDiskBaseline = false;
    }
};

// 零平台依赖 Linux /proc + df + ss 快照块解析与按需采集命令构造器
class WIDGETSDK_API LinuxProcParser {
public:
    static constexpr const char* kBlockEndMarker = "__AIMON_END__";

    // 根据当前字段并集动态构造零 Shell 变量远端循环命令（未订阅的模块不执行采集）
    static std::wstring BuildRemoteLoopCommand(uint32_t fieldsMask, int intervalMs);

    // 解析单帧快照块：远端 /proc/uptime 单调时间差 + 单一物理网卡过滤 + 可选 ss -Htinp 进程流量解析
    static bool ParseBlock(const char* data, size_t len, LinuxProcState& state, DatasetSnapshot& outSnap);
};

} // namespace Monitor
