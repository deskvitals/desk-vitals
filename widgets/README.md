# 社区共建桌面组件目录 (`widgets/`)

本目录预留用于存放大家共建的第三方 `DeskMonitor` 桌面组件源码。

## 贡献约定

1. 每个组件使用独立子目录，如 `widgets/MyWeatherWidget/`，结构可参考 [../examples/MinimalWidget/](../examples/MinimalWidget/)。
2. 子目录内需包含 `CMakeLists.txt`（通过 `widget_add_plugin(...)` 定义目标）以及 `widget.json`、`schemas/` 等运行资产；根 [../CMakeLists.txt](../CMakeLists.txt) 会自动扫描并纳入构建。
3. 请勿提交 `build/`、`.dll`、`.lib` 等编译产物，提交 PR 前请确认在 `Release x64` 下可独立编译通过。
