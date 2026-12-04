#pragma once
#include "Datasets/BaseDataset.h"
#include "Datasets/SshStreamTransport.h"
#include <mutex>
#include <string>

namespace Monitor {

// 远端 SSH 流式数据源公共基类：统一管理连接参数、脱敏错误日志、会话累计流量/磁盘读写及 SshStreamTransport 生命周期
class WIDGETSDK_API BaseSshDataset : public BaseDataset {
public:
    BaseSshDataset(std::string id, std::string typeId, std::string defaultUsername, std::string blockEndMarker);
    ~BaseSshDataset() override;

    void ResetSessionData() override;
    void Stop() override;

protected:
    std::wstring GetDefaultDisplayName() const override;
    bool IsConfiguredInternal() const override;
    void OnLoadCustomConfig(const JsonConfig& cfg) override;
    void OnSaveCustomConfig(JsonConfig& cfg) const override;
    void OnActiveFieldsChanged(uint32_t activeFields) override;
    void OnIntervalChanged(int intervalMs) override;
    void OnConfigReloaded() override;

    virtual std::wstring BuildRemoteCommand(uint32_t activeFields, int intervalMs) const = 0;
    // 调用时已持有 m_sshMutex
    virtual bool ParseRemoteBlockLocked(const char* data, size_t len, DatasetSnapshot& outSnap) = 0;
    // 调用时已持有 m_sshMutex
    virtual void ResetParserStateLocked() = 0;
    // 调用时已持有 m_sshMutex
    virtual void ResetParserProcessSessionLocked() = 0;

    mutable std::mutex m_sshMutex;
    SshConnectionConfig m_conn;

private:
    void SyncTransportState();
    void HandleProcBlock(const char* data, size_t len);
    void HandleConnectionState(bool connected, const std::string& errorDetail);

    std::string m_blockEndMarker;
    uint64_t m_sessionInBytes = 0;
    uint64_t m_sessionOutBytes = 0;
    uint64_t m_sessionDiskReadBytes = 0;
    uint64_t m_sessionDiskWriteBytes = 0;
    bool m_wasConnected = false;
    std::string m_lastLoggedError;
    SshStreamTransport m_transport;
};

} // namespace Monitor
