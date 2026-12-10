#pragma once
#include "Common/SdkExport.h"
#include "Datasets/IDatasetManager.h"
#include "UI/MenuBuilder.h"
#include <functional>
#include <string>
#include <vector>

namespace Monitor {

// 数据源绑定与菜单构建公共辅助（消除 Status / ThroughputCard / Table 三处重复）
namespace DatasetMenuHelper {

WIDGETSDK_API bool PruneInvalidSingleDataset(IDatasetManager* dm, std::string& inOutDatasetId);

WIDGETSDK_API bool PruneInvalidMultiDatasets(IDatasetManager* dm, std::vector<std::string>& inOutDatasetIds);

WIDGETSDK_API void AppendSingleSelectMenu(
    MenuBuilder& menu,
    IDatasetManager* dm,
    const std::string& selectedDatasetId,
    std::function<void(const std::string&)> onSelect);

WIDGETSDK_API void AppendMultiSelectMenu(
    MenuBuilder& menu,
    IDatasetManager* dm,
    const std::vector<std::string>& selectedDatasetIds,
    std::function<void(const std::string&)> onToggle);

} // namespace DatasetMenuHelper

} // namespace Monitor
