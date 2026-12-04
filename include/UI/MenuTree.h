#pragma once
#include "Common/SdkExport.h"
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace Monitor {

class ICanvas;

enum class MenuNodeKind {
    Command = 0,
    Submenu,
    Separator,
};

struct MenuActionEntry {
    int cmdId = 0;
    std::function<void()> callback;
};

struct WIDGETSDK_API MenuNode {
    std::string id;
    std::wstring text;
    MenuNodeKind kind = MenuNodeKind::Command;
    bool checked = false;
    bool enabled = true;
    bool isRadio = false;
    int preferredOffset = -1; // >=0 时优先使用固定偏移 ID，便于兼容既有测试断言
    std::function<void()> onClick;
    std::vector<MenuNode> children;
    uint32_t iconDotArgb = 0; // 非 0 时在菜单项左侧绘制对应颜色的状态小圆点（仅未勾选时生效）
    std::string iconCacheKey; // 非空时按 key 复用或缓存图标位图（例如 "widget.status"）
    std::function<bool(ICanvas&, float sizePx)> iconPainter; // 可选：用 ICanvas 绘制自定义菜单图标

    static MenuNode Item(
        std::string id,
        std::wstring text,
        std::function<void()> onClick = nullptr,
        bool checked = false,
        bool enabled = true,
        int preferredOffset = -1);

    static MenuNode Submenu(
        std::string id,
        std::wstring text,
        std::vector<MenuNode> children = {},
        bool enabled = true);

    static MenuNode Separator(std::string id = "");

    MenuNode& SetRadio(bool radio = true) { isRadio = radio; return *this; }
    MenuNode& SetChildrenRadio(bool radio = true);

    MenuNode* Find(const std::string& targetId);
    const MenuNode* Find(const std::string& targetId) const;
    MenuNode* FindByText(const std::wstring& targetText);
    const MenuNode* FindByText(const std::wstring& targetText) const;

    bool InsertBefore(const std::string& anchorId, MenuNode node);
    bool InsertAfter(const std::string& anchorId, MenuNode node);
    bool AppendChild(MenuNode node);
    bool Remove(const std::string& targetId);

    // 清理首尾与连续重复分隔线（递归处理所有子菜单）
    void CleanupSeparators();
    void ClearPreferredOffsets();

    // 遍历树生成命令列表（平台无关：用于统一命令调度与自动化测试）
    void CollectActions(int baseCmdId, std::vector<MenuActionEntry>& outActions, int autoStartOffset = 100) const;
    static bool DispatchAction(const std::vector<MenuActionEntry>& actions, int cmdId);
};

} // namespace Monitor
