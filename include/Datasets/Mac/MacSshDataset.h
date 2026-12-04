#pragma once
#include "Datasets/BaseSshDataset.h"
#include "Datasets/Mac/MacSshParser.h"

namespace Monitor {

// 远端 macOS SSH 数据源：复用 BaseSshDataset + MacSshParser，按字段并集动态裁剪远端采集命令
class WIDGETSDK_API MacSshDataset : public BaseSshDataset {
public:
    explicit MacSshDataset(std::string id);
    ~MacSshDataset() override = default;

    uint32_t GetSupportedFields() const override {
        return MetricField::Core | MetricField::DiskIo | MetricField::ProcessNet;
    }

protected:
    std::string GetSchemaName() const override { return "mac-ssh.schema.json"; }
    std::wstring BuildRemoteCommand(uint32_t activeFields, int intervalMs) const override;
    bool ParseRemoteBlockLocked(const char* data, size_t len, DatasetSnapshot& outSnap) override;
    void ResetParserStateLocked() override;
    void ResetParserProcessSessionLocked() override;

private:
    MacSshState m_macState;
};

} // namespace Monitor
