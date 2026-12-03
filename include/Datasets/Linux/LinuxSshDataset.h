#pragma once
#include "Datasets/BaseDataset.h"
#include "Datasets/Linux/LinuxProcParser.h"
#include "Datasets/Transports/SshStreamTransport.h"
#include <atomic>
#include <mutex>

namespace Monitor {

// 远端 Linux SSH 数据源：复用 SshStreamTransport + LinuxProcParser，按字段并集动态裁剪远端采集命令，零订阅自动断开 SSH
class WIDGETSDK_API LinuxSshDataset : public BaseDataset {
public:
    explicit LinuxSshDataset(std::string id);
    ~LinuxSshDataset() override;

    uint32_t GetSupportedFields() const override {
        return MetricField::Core | MetricField::DiskIo | MetricField::ProcessNet | MetricField::ProcessDisk;
    }
    void ResetSessionData() override;
    void Stop() override;

protected:
    std::string GetSchemaName() const override { return "linux-ssh.schema.json"; }
    std::wstring GetDefaultDisplayName() const override;
    bool IsConfiguredInternal() const override;
    void OnLoadCustomConfig(const JsonConfig& cfg) override;
    void OnSaveCustomConfig(JsonConfig& cfg) const override;
    void OnActiveFieldsChanged(uint32_t activeFields) override;
    void OnIntervalChanged(int intervalMs) override;
    void OnConfigReloaded() override;

private:
    void SyncTransportState();
    void HandleProcBlock(const char* data, size_t len);
    void HandleConnectionState(bool connected, const std::string& errorDetail);

    mutable std::mutex m_sshMutex;
    SshConnectionConfig m_conn;
    LinuxProcState m_procState;
    uint64_t m_sessionInBytes = 0;
    uint64_t m_sessionOutBytes = 0;
    uint64_t m_sessionDiskReadBytes = 0;
    uint64_t m_sessionDiskWriteBytes = 0;
    bool m_wasConnected = false;
    std::string m_lastLoggedError;
    SshStreamTransport m_transport;
};

} // namespace Monitor
