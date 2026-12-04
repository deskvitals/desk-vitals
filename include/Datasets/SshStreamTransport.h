#pragma once
#include "Common/Platform.h"
#include "Common/SdkExport.h"
#include <atomic>
#include <condition_variable>
#include <functional>
#include <mutex>
#include <string>
#include <thread>

namespace Monitor {

struct SshConnectionConfig {
    std::string host;
    int port = 22;
    std::string username;
    std::string keyPath;
};

// 公共 SSH 常驻流管道传输层：跨平台支持 Windows (CreatePipe/CreateProcessW) 与 POSIX (pipe/fork/execvp)
class WIDGETSDK_API SshStreamTransport {
public:
    using CommandBuilder = std::function<std::wstring()>;
    using BlockCallback = std::function<void(const char* data, size_t len)>;
    using StateCallback = std::function<void(bool connected, const std::string& errorDetail)>;

    SshStreamTransport() = default;
    ~SshStreamTransport();

    SshStreamTransport(const SshStreamTransport&) = delete;
    SshStreamTransport& operator=(const SshStreamTransport&) = delete;

    void Configure(const SshConnectionConfig& cfg, std::string blockEndMarker);
    void Start(CommandBuilder buildRemoteCmd, BlockCallback onBlock, StateCallback onStateChanged);
    void Stop();
    void TriggerReconnect();
    bool IsRunning() const { return m_worker.joinable(); }

private:
    void WorkerLoop();
    void RunPersistentSession(const SshConnectionConfig& cfg, const std::string& marker,
        const std::wstring& remoteCmd, bool& outGotAnyBlock, std::string& outError);
    void AbortActiveChildLocked();

    mutable std::mutex m_cfgMutex;
    SshConnectionConfig m_cfg;
    std::string m_blockEndMarker = "__AIMON_END__";
    CommandBuilder m_buildCmd;
    BlockCallback m_onBlock;
    StateCallback m_onStateChanged;

    std::mutex m_procMutex;
    std::condition_variable m_cv;
    std::thread m_worker;
#if MON_PLATFORM_WINDOWS
    void* m_activeChildProc = nullptr;
    void* m_workerThreadHandle = nullptr;
#else
    int m_activeChildPid = -1;
    int m_activeReadFd = -1;
#endif
    std::atomic<bool> m_stop{ false };
    std::atomic<bool> m_reconnect{ false };
};

} // namespace Monitor
