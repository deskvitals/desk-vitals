#pragma once
#include "Common/SdkExport.h"
#include "Common/Win32Common.h"
#include <functional>
#include <string>
#include <utility>
#include <vector>

namespace Monitor {

enum class MenuNodeKind {
    Command = 0,
    Separator,
    Submenu
};

struct MenuActionEntry {
    int cmdId = 0;
    std::function<void()> callback;
};

// 轻量内存菜单树节点：支持语义 ID 检索、前插/后插/删除、直接绑定点击回调并一次性编译为 Win32 HMENU
struct WIDGETSDK_API MenuNode {
    std::string id;
    std::wstring text;
    MenuNodeKind kind = MenuNodeKind::Command;
    bool checked = false;
    bool enabled = true;
    bool isRadio = false;         // 单选互斥项：checked 时使用 Win32 圆点 MFT_RADIOCHECK
    uint32_t iconDotArgb = 0; // 非零时在 Win32 菜单左侧渲染高 DPI 抗锯齿圆点状态图标 (0xAARRGGBB)
    HBITMAP iconBitmap = nullptr; // 可选非托管 32bpp PARGB 图标位图（优先级高于 iconDotArgb）
    int preferredOffset = -1; // >= 0 时固定使用 baseCmdId + preferredOffset；< 0 时自动分配不冲突 ID
    std::function<void()> onClick;
    std::vector<MenuNode> children;

    static MenuNode Item(std::string id, std::wstring text, std::function<void()> onClick = {},
        bool checked = false, bool enabled = true, int preferredOffset = -1);
    static MenuNode Submenu(std::string id, std::wstring text,
        std::vector<MenuNode> children = {}, bool enabled = true);
    static MenuNode Separator(std::string id = "");

    MenuNode& SetRadio(bool radio = true) { isRadio = radio; return *this; }
    MenuNode& SetChildrenRadio(bool radio = true);

    MenuNode* Find(const std::string& targetId);
    const MenuNode* Find(const std::string& targetId) const;
    bool InsertBefore(const std::string& anchorId, MenuNode node);
    bool InsertAfter(const std::string& anchorId, MenuNode node);
    bool AppendChild(MenuNode node);
    bool Remove(const std::string& targetId);
    void CleanupSeparators();
    // 递归清除所有命令节点的固定命令偏移，便于把独立组件的菜单树安全嵌入父级聚合菜单而不发生 ID 冲突
    void ClearPreferredOffsets();

    // 遍历子节点并填充命令动作映射；当 hMenu != nullptr 时同步追加 Win32 菜单项
    void AppendChildrenToWin32Menu(HMENU hMenu, int baseCmdId,
        std::vector<MenuActionEntry>& outActions, int autoStartOffset = 200) const;
    void CollectActions(int baseCmdId,
        std::vector<MenuActionEntry>& outActions, int autoStartOffset = 200) const;

    static bool DispatchAction(const std::vector<MenuActionEntry>& actions, int cmdId);
};

} // namespace Monitor
