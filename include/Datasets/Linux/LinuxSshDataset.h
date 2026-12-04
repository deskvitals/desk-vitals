#pragma once
#include "Datasets/BaseSshDataset.h"
#include "Datasets/Linux/LinuxProcParser.h"

namespace Monitor {

// 远端 Linux SSH 数据源：复用 BaseSshDataset + LinuxProcParser，按字段并集动态裁剪远端采集命令，零订阅自动断开 SSH
class WIDGETSDK_API LinuxSshDataset : public BaseSshDataset {
public:
    explicit LinuxSshDataset(std::string id);
    ~LinuxSshDataset() override = default;

    uint32_t GetSupportedFields() const override {
        return MetricField::Core | MetricField::DiskIo | MetricField::ProcessNet | MetricField::ProcessDisk;
    }

protected:
    std::string GetSchemaName() const override { return "linux-ssh.schema.json"; }
    std::wstring BuildRemoteCommand(uint32_t activeFields, int intervalMs) const override;
    bool ParseRemoteBlockLocked(const char* data, size_t len, DatasetSnapshot& outSnap) override;
    void ResetParserStateLocked() override;
    void ResetParserProcessSessionLocked() override;

private:
    LinuxProcState m_procState;
};

} // namespace Monitor
