# 架构与 SDK 概览

DeskVitals 采用「**微宿主（Host） + 共享开发套件（WidgetSdk） + 动态组件插件（Plugin DLL）**」三层解耦架构，允许在不重新编译主程序的情况下独立开发、发布与更新桌面组件插件。

---

## 1. 模块分层

| 模块 | 产物 | 职责 |
| :--- | :--- | :--- |
| **WidgetSdk** | `WidgetSdk.dll` + 公开头文件 / 导入库 | 导出基础组件基类（`BaseWidget`）、图层/窗口宿主（`FloatingWindowHost`）、GDI+/DComp 渲染引擎（`LayeredCanvas`/`RenderHelper`）、声明式图元树（`Primitives`）、通用菜单树（`MenuTree`/`MenuBuilder`）、国际化（`I18n`）与数据源契约（`IDatasetManager`/`DatasetSnapshot`） |
| **DeskVitals Host** | `DeskVitals.exe` | 负责单实例管理、系统托盘菜单、插件自动发现加载（`WidgetLoader`）、统一遥测调度（`TelemetryEngine`/`DatasetManager`）以及全屏场景探测（`ScreenDetector`） |
| **Widget Plugin** | `widgets/<Id>/<Entry>.dll` | 独立的 C++20 动态库插件，实现业务视图绘制、扩展菜单与数据源按需订阅逻辑 |

---

## 2. 插件目录结构规范

宿主 `WidgetLoader` 启动时会扫描运行目录下的 `widgets/<WidgetId>/` 文件夹，要求每个插件目录至少包含 `widget.json` 与入口 DLL：

```text
widgets/
└── MyWidget/
    ├── widget.json              # 必需：插件清单（id / entry / multiple 等）
    ├── MyWidget.dll             # 必需：导出的插件动态库
    ├── config.json              # 可选：出厂默认配置（首次加载作为基准值）
    ├── new-instance.json        # 可选：多实例组件新建实例时的默认字段（由宿主 CreateInstance 写入）
    ├── lang/                    # 可选：组件级多语言包（按 <code>.json 加载）
    │   ├── zh-CN.json
    │   └── en-US.json
    └── schemas/                 # 可选：组件配置 JSON Schema
        ├── zh-CN.schema.json
        └── en-US.schema.json
```

### `widget.json` 清单字段说明

```json
{
  "id": "MyWidget",
  "name": "My Custom Widget",
  "version": "1.0.0",
  "author": "Your Name",
  "entry": "MyWidget.dll",
  "enabled": true,
  "multiple": false,
  "description": "插件一句话功能描述"
}
```

- `id`：插件唯一标识，同时作为组件多语言前缀（`I18n::T("<WidgetId>", key)`）及用户配置文件名前缀。
- `entry`：插件 DLL 文件名。
- `enabled`：是否启用加载该插件。
- `multiple`：
  - `false`（单实例）：配置文件固定为 `%APPDATA%\DeskVitals\widgets\<WidgetId>.json`，导出 `DECLARE_WIDGET_PLUGIN`。
  - `true`（多实例）：支持在托盘菜单新建/删除实例，配置文件为 `widgets\<WidgetId>_<InstanceId>.json`，导出 `DECLARE_MULTI_WIDGET_PLUGIN`。

---

## 3. C-ABI 接口契约（`WIDGET_API_VERSION = 105`）

插件通过 `IWidgetHost.h` 提供的标准宏导出 C-ABI 符号，确保二进制兼容性校验与安全销毁：

- `uint32_t GetWidgetApiVersion()`：当前 SDK 契约版本号为 `105`。宿主加载 DLL 时会核对版本。
- `IWidget* CreateWidget(IWidgetHost* host)`：创建单实例组件对象。
- `IWidget* CreateWidgetInstance(IWidgetHost* host, const char* instanceId)`：多实例模式下由宿主传入实例 ID（如 `"1"`、`"2"`）。
- `void DestroyWidget(IWidget* widget)`：释放组件实例，同时由宿主钉扎模块引用计数（`GetModuleHandleExW`）防止提前卸载崩溃。

---

## 4. 组件生命周期

1. **构造期**：仅保存 `host` 与 `instanceId`，切勿在构造函数内创建窗口或调用虚函数。
2. **两阶段初始化（`Initialize(const WidgetMetadata& meta)`）**：
   - `BaseWidget` 自动完成：加载插件默认 `config.json` -> 叠加用户配置 -> 计算防越界初始坐标 -> 创建 Win32 分层窗口（或 DComp 桌底子窗口）-> 调用子类 `OnInitialized()` -> 调用 `SyncDatasetSubscriptions()` 上报订阅掩码 -> 执行首帧 `Redraw()`。
3. **运行期**：
   - 当关联数据源更新时，宿主主线程派发 `OnDatasetUpdated(const std::string& datasetId)`。
   - 语言、全局单位或数据源集合变更时，宿主调用 `OnHostStateChanged()`。
   - 用户右键菜单点击 **刷新** 时，`BaseWidget::Refresh()` 重新读取配置并触发 `OnRefresh()`。
4. **销毁期**：主程序退出或删除实例时先释放组件（清空数据源订阅），再关闭窗口并释放 GDI+/DComp 资源。
