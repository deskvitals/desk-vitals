#pragma once
#include "Common/SdkExport.h"
#include "IPrimitive.h"
#include <memory>

namespace Monitor {

// 图元构建工厂：根据 JSON 的 "type" 字段实例化对应的独立图元对象
class WIDGETSDK_API PrimitiveFactory {
public:
    static std::unique_ptr<IPrimitive> CreateFromJson(const JsonValue& json);
};

} // namespace Monitor
