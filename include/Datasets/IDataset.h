#pragma once
#include "Common/SdkExport.h"
#include "Datasets/DatasetSnapshot.h"
#include <cstdint>
#include <functional>
#include <memory>
#include <string>

namespace Monitor {

// 数据源统一抽象接口：负责连接管理、按订阅字段并集按需采集与只读快照发布
class WIDGETSDK_API IDataset {
public:
    using UpdatedCallback = std::function<void(const std::string& datasetId)>;

    virtual ~IDataset() = default;

    virtual std::string GetId() const = 0;
    virtual std::string GetType() const = 0;
    virtual std::wstring GetDisplayName() const = 0;
    virtual bool IsBuiltIn() const = 0;
    virtual bool IsEnabled() const = 0;
    virtual void SetEnabled(bool enabled) = 0;
    virtual std::wstring GetConfigPath() const = 0;
    virtual uint32_t GetSupportedFields() const = 0;

    // 订阅者按自身展示状态上报所需字段掩码；fieldsMask == 0 时释放绑定，全释放后自动停采
    virtual void SetSubscriberFields(const std::string& subscriberKey, uint32_t fieldsMask) = 0;
    virtual void Unsubscribe(const std::string& subscriberKey) = 0;
    virtual uint32_t GetActiveFields() const = 0;
    virtual size_t GetSubscriberCount() const = 0;

    virtual std::shared_ptr<const DatasetSnapshot> GetSnapshot() const = 0;
    virtual DatasetDescriptor GetDescriptor() const = 0;

    virtual int GetIntervalMs() const = 0;
    virtual void SetIntervalMs(int intervalMs) = 0;

    virtual bool LoadConfig() = 0;
    virtual bool SaveConfig() const = 0;
    virtual bool RefreshSchemaUri() { return false; }
    virtual void OpenConfigFile() = 0;
    virtual void Refresh() = 0;
    virtual void ResetSessionData() {}
    virtual bool ExecuteCommand(const std::string& command) { (void)command; return false; }
    virtual void Stop() = 0;

    virtual void SetUpdatedCallback(UpdatedCallback cb) = 0;
};

} // namespace Monitor
