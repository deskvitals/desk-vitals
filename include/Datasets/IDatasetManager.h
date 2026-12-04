#pragma once
#include "Common/SdkExport.h"
#include "Datasets/DatasetSnapshot.h"
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace Monitor {

// 暴露给插件组件的数据源注册表与按需订阅接口（经由 IWidgetHost::GetDatasetManager() 获取）
class WIDGETSDK_API IDatasetManager {
public:
    virtual ~IDatasetManager() = default;

    // 枚举当前所有可用数据源（按内置本机优先 + ID 排序）
    virtual std::vector<DatasetDescriptor> ListDatasets() const = 0;
    virtual bool FindDescriptor(const std::string& datasetId, DatasetDescriptor& outDesc) const = 0;

    // 读取指定数据源的最新只读快照
    virtual std::shared_ptr<const DatasetSnapshot> GetSnapshot(const std::string& datasetId) const = 0;

    // 更新订阅者对指定数据源的展示字段需求（fieldsMask == 0 等价于解除该绑定）
    virtual void UpdateSubscription(const std::string& subscriberKey, const std::string& datasetId, uint32_t fieldsMask) = 0;
    // 一次性清空该订阅者在所有数据源上的绑定（组件销毁或隐藏时调用）
    virtual void ClearSubscriber(const std::string& subscriberKey) = 0;

    // 原子订阅事务：避免“先清零全部订阅再重新订阅”造成底层采集器唤醒或 SSH 断线重连抖动
    virtual bool SupportsSubscriptionTransaction() const { return false; }
    virtual void BeginSubscriptionTransaction(const std::string& subscriberKey) { (void)subscriberKey; }
    virtual void CommitSubscriptionTransaction(const std::string& subscriberKey) { (void)subscriberKey; }

    // 语言切换后局部刷新现有配置文件中的 $schema 语言提示 URI
    virtual void RefreshSchemas() {}

    // 重置指定数据源的会话累计数据（如流量卡片一键清零）
    virtual void ResetSessionData(const std::string& datasetId) = 0;
    virtual bool ExecuteDatasetCommand(const std::string& datasetId, const std::string& command) {
        (void)datasetId;
        (void)command;
        return false;
    }

    // 数据源管理操作（供托盘「数据源」菜单及外部扩展调用）
    virtual std::string CreateDataset(const std::string& type) = 0;
    virtual bool RemoveDataset(const std::string& datasetId) = 0;
    virtual void OpenDatasetConfig(const std::string& datasetId) = 0;
    virtual void RefreshDataset(const std::string& datasetId) = 0;
    virtual void SetDatasetInterval(const std::string& datasetId, int intervalMs) = 0;
    virtual bool SetDatasetEnabled(const std::string& datasetId, bool enabled) {
        (void)datasetId;
        (void)enabled;
        return false;
    }
    virtual void EnforceMultiDatasetQuota(bool allowMultiDatasets) {
        (void)allowMultiDatasets;
    }
};

} // namespace Monitor
