#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace Monitor {

struct ProcessNetworkItem {
    std::string processName;
    uint32_t pid = 0;
    double downloadBps = 0.0;
    double uploadBps = 0.0;
    uint64_t totalDownloadBytes = 0;
    uint64_t totalUploadBytes = 0;
};

struct DiskVolumeItem {
    std::string mount;     // 如 "C:" 或 "/" 或 "/data"
    double usedGb = 0.0;
    double totalGb = 0.0;
    double percent = 0.0;
};

struct ProcessDiskItem {
    std::string processName;
    uint32_t pid = 0;
    double readBps = 0.0;
    double writeBps = 0.0;
    uint64_t totalReadBytes = 0;
    uint64_t totalWriteBytes = 0;
};

// 数据源按需采集字段位掩码：每个组件按当前展示状态上报所需字段，数据源对其取并集调度采集
namespace MetricField {
    constexpr uint32_t None        = 0;
    constexpr uint32_t Cpu         = 1u << 0;
    constexpr uint32_t Ram         = 1u << 1;
    constexpr uint32_t Disk        = 1u << 2;
    constexpr uint32_t Net         = 1u << 3;
    constexpr uint32_t Gpu         = 1u << 4;
    constexpr uint32_t Fps         = 1u << 5;
    constexpr uint32_t ProcessNet  = 1u << 6;
    constexpr uint32_t DiskIo      = 1u << 7;
    constexpr uint32_t ProcessDisk = 1u << 8;
    constexpr uint32_t GpuPower    = 1u << 9;
    constexpr uint32_t Core        = Cpu | Ram | Disk | Net;
    constexpr uint32_t All         = Cpu | Ram | Disk | Net | Gpu | GpuPower | Fps | ProcessNet | DiskIo | ProcessDisk;
}

// CPU 温度传感器不可用原因（供 UI 禁用对应菜单项并向用户展示精准原因）
enum class CpuTempUnavailableReason : uint8_t {
    None = 0,          // 可用或尚未判定
    NoSensor,          // 硬件/固件未暴露免驱温度传感器（或当前平台不支持）
    NeedPawnIo,        // Windows 直发版：主板无免驱 ACPI 热区且未安装可选 PawnIO 驱动
    NeedAdmin,         // Windows 直发版：已安装 PawnIO 驱动但需管理员权限访问设备
    DriverUnavailable, // Windows 直发版：PawnIO 驱动/签名字节码异常或未返回有效传感器数据
};

// 数据源统一只读指标快照（核心字段全平台通用，GPU/FPS/进程流量按 supportedFields 可选提供）
struct DatasetSnapshot {
    std::string datasetId;
    bool configured = true;
    bool enabled = true;
    bool connected = false;
    bool hasData = false;
    uint32_t supportedFields = MetricField::None;
    std::string errorMessage;

    // 屏幕场景与游戏帧率（仅本机数据源提供）
    bool isFullScreenForeground = false;
    bool isFocusForeground = false;
    bool isGameForeground = false;
    std::string gameProcessName;
    int gameFps = 0;
    double frametimeMs = 0.0;

    // GPU 指标（可选；gpuUnavailable 仅在本机无可用 GPU 传感器时为 true，UI 显示 "-"）
    bool gpuUnavailable = false;
    float gpuUtilization = 0.0f;
    float gpuTemperature = 0.0f;
    uint32_t gpuClockMhz = 0;
    float gpuPowerWatts = 0.0f;
    uint64_t gpuVramUsedMb = 0;
    uint64_t gpuVramTotalMb = 0;

    // CPU 指标
    double cpuPercent = 0.0;
    float cpuTemperature = 0.0f;
    CpuTempUnavailableReason cpuTempUnavailableReason = CpuTempUnavailableReason::None;
    uint32_t cpuClockMhz = 0;
    float cpuPowerWatts = 0.0f;
    bool cpuPowerUnavailable = false;

    // 内存指标
    double ramPercent = 0.0;
    double ramUsedGb = 0.0;
    double ramTotalGb = 0.0;

    // 磁盘指标
    double diskPercent = 0.0;
    double diskUsedGb = 0.0;
    double diskTotalGb = 0.0;
    double diskReadBps = 0.0;
    double diskWriteBps = 0.0;
    uint64_t sessionDiskReadBytes = 0;
    uint64_t sessionDiskWriteBytes = 0;
    bool procDiskRequiresRoot = false;
    std::vector<DiskVolumeItem> diskVolumes;

    // 网络指标
    double netDownBps = 0.0;
    double netUpBps = 0.0;
    uint64_t sessionTotalInBytes = 0;
    uint64_t sessionTotalOutBytes = 0;

    // Top 进程流量明细与 Top 进程磁盘读写明细（可选）
    std::vector<ProcessNetworkItem> topProcesses;
    std::vector<ProcessDiskItem> topDiskProcesses;

    int64_t timestampTicks = 0;

    bool Supports(uint32_t field) const {
        return (supportedFields & field) == field;
    }
};

// 数据源元数据摘要（供组件菜单勾选绑定与托盘数据源区展示）
struct DatasetDescriptor {
    std::string id;
    std::string type;          // 例如 "windows.local" | "linux.ssh" | "macos.ssh"
    std::wstring displayName;
    bool builtIn = false;
    bool enabled = true;
    bool configured = true;
    bool connected = false;
    bool active = false;       // 是否存在活跃订阅者
    size_t subscriberCount = 0;
    uint32_t supportedFields = MetricField::None;
    int intervalMs = 1000;
};

} // namespace Monitor
