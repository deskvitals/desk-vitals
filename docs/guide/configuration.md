# 配置与高级定制

## 1. 配置文件存放路径

默认情况下，用户数据持久化保存在系统用户配置目录（Windows 为 `%APPDATA%\DeskVitals\`，macOS 为 `~/Library/Application Support/DeskVitals/`）：

```text
%APPDATA%\DeskVitals\
├── app.json                    # 全局配置（ConfigVersion、自启、语言、单位样式等）
├── backups\                    # 配置版本自动升级前留存的快照备份目录
├── datasets\                   # 数据源配置文件目录
│   ├── windows_local_1.json    # macOS 端为 macos_local_1.json
│   ├── linux_ssh_*.json
│   └── macos_ssh_*.json
├── widgets\                    # 各组件实例配置与自定义资源目录
│   ├── Status_1.json
│   ├── Traffic_1.json
│   ├── Disk_1.json
│   ├── Table_1.json
│   ├── Booster_1.json
│   └── Clock_1.json
└── log\                        # 按天切割的运行日志（app-YYYY-MM-DD.log，自动保留 30 天）与崩溃记录（crash.log）
```

> [!TIP]
> 如需便携版或多环境隔离，可在启动前设置环境变量 `DESKVITALS_CONFIG_DIR` 指向任意自定义目录，程序将完全从该目录读写 `app.json`、`datasets/`、`widgets/` 与 `log/`。

---

## 2. 全局单位规则（托盘 -> 设置 -> 单位）

为了同时兼顾低干扰阅读体验与专业精度，全局单位提供两个显示级别外加一个独立网速开关：

- **紧凑（默认风格）**：简洁低占地格式（例如 `1.2M/s`、`850K`）。
- **标准**：完整标准字节单位（例如 `1.2 MB/s`、`850 KB`）。
- **比特网速（独立复选）**：开启后仅将 **网速** 切换为网络运营商口径的比特率（`Mbps` / `Kbps`），磁盘读写速度与流量累计容量仍保持字节单位格式。

---

## 3. 多语言支持

当前内置 **9 种界面与 Schema 语言**，可在托盘 **设置 -> 语言** 中即时切换：

- 简体中文（`zh-CN`）
- 繁體中文（`zh-TW`）
- English（`en-US`）
- 日本語（`ja-JP`）
- 한국어（`ko-KR`）
- Русский（`ru-RU`）
- Deutsch（`de-DE`）
- Español（`es-ES`）
- Português（`pt-BR`）

切换语言时，组件菜单、渲染表头以及保存组件配置时自动写入的 `$schema` 路径均会同步切换为对应语种。

---

## 4. JSON Schema 智能提示与自定义外观

通过组件右键菜单打开 **更多 -> 配置** 后，配置文件首行会自动关联对应的本地 `$schema`（如 `schemas/zh-CN.schema.json` 或 `widget-base.schema.json`）。在 VS Code 等现代编辑器中打开即可直接获得枚举值提示、类型校验与字段中文说明。

常见扩展定制能力包括：

- **屏幕边缘锚定**：使用 `Left` / `Right` 与 `Top` / `Bottom`（以 96-DPI 逻辑像素计）替代固定的 `PosX` / `PosY`。当组件内容动态变宽或变窄时，指定锚定边会稳固贴边不漂移。
- **自定义背景图**：配置 `BackgroundImage`（支持绝对路径或相对于 `widgets/`、插件目录的路径）、`BackgroundImageMode`（`cover` / `contain` / `stretch` / `center`）及 `BackgroundImageOpacity`。
- **自定义 `Layout` 图元树**：在配置中添加 `"Layout": { ... }` 即可用纯 JSON 接管组件绘制布局，详细写法请参阅 [声明式图元 Layout 规范](../dev/declarative-layout.md)。
