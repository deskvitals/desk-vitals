#pragma once
#include "Common/JsonConfig.h"
#include "Datasets/IDataset.h"
#include <mutex>
#include <shared_mutex>
#include <unordered_map>

namespace Monitor {

// 数据源公共基类：统一实现订阅者字段映射、FieldMask 并集计算、零引用自动休眠与配置持久化
class WIDGETSDK_API BaseDataset : public IDataset {
public:
    BaseDataset(std::string id, std::string type, bool builtIn = false);
    ~BaseDataset() override = default;

    std::string GetId() const override { return m_id; }
    std::string GetType() const override { return m_type; }
    std::wstring GetDisplayName() const override;
    bool IsBuiltIn() const override { return m_builtIn; }
    bool IsEnabled() const override;
    void SetEnabled(bool enabled) override;
    std::wstring GetConfigPath() const override;

    void SetSubscriberFields(const std::string& subscriberKey, uint32_t fieldsMask) override;
    void Unsubscribe(const std::string& subscriberKey) override;
    uint32_t GetActiveFields() const override;
    size_t GetSubscriberCount() const override;

    std::shared_ptr<const DatasetSnapshot> GetSnapshot() const override;
    DatasetDescriptor GetDescriptor() const override;

    int GetIntervalMs() const override;
    void SetIntervalMs(int intervalMs) override;

    bool LoadConfig() override;
    bool SaveConfig() const override;
    bool RefreshSchemaUri() override;
    void OpenConfigFile() override;
    void Refresh() override;

    void SetUpdatedCallback(UpdatedCallback cb) override;

protected:
    virtual std::string GetSchemaName() const { return ""; }
    virtual std::wstring GetDefaultDisplayName() const;
    virtual bool IsConfiguredInternal() const { return true; }
    virtual void OnLoadCustomConfig(const JsonConfig& cfg) { (void)cfg; }
    virtual void OnSaveCustomConfig(JsonConfig& cfg) const { (void)cfg; }
    virtual void OnActiveFieldsChanged(uint32_t activeFields) = 0;
    virtual void OnIntervalChanged(int intervalMs) { (void)intervalMs; }
    virtual void OnConfigReloaded() {}

    void PublishSnapshot(std::shared_ptr<const DatasetSnapshot> snap);
    void NotifyUpdated();

    std::string m_id;
    std::string m_type;
    bool m_builtIn = false;

    mutable std::mutex m_metaMutex;
    std::string m_name;
    bool m_enabled = true;
    int m_intervalMs = 1000;
    std::unordered_map<std::string, uint32_t> m_subscriberFields;
    uint32_t m_activeFields = MetricField::None;

    mutable std::shared_mutex m_snapMutex;
    std::shared_ptr<const DatasetSnapshot> m_snapshot;
    UpdatedCallback m_onUpdated;
};

} // namespace Monitor
