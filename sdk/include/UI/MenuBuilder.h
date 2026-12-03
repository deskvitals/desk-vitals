#pragma once
#include "Common/SdkExport.h"
#include "UI/MenuTree.h"
#include <functional>
#include <string>
#include <vector>

namespace Monitor {

// 系统菜单预设分区标识：未指定目标时默认插入根菜单自定义区（customAnchorId 之前，即“点击穿透”下方）
enum class MenuTarget {
    Root = 0,
    Layer,
    Opacity,
    Scale,
    More
};

// 通用内存菜单构造器：围绕 MenuNode 树提供目标分区挂载、锚点前后插及节点裁剪能力，不直接耦合 Win32 HMENU
class WIDGETSDK_API MenuBuilder {
public:
    explicit MenuBuilder(MenuNode& root, std::string customAnchorId = "sep.system");

    MenuNode& Root() { return m_root; }
    MenuNode* GetTarget(MenuTarget target = MenuTarget::Root);
    MenuNode* Find(const std::string& id) { return m_root.Find(id); }

    bool Add(MenuNode node, MenuTarget target = MenuTarget::Root);
    bool AddTo(const std::string& targetId, MenuNode node);
    bool AddItem(std::string id, std::wstring text, std::function<void()> onClick = {},
        bool checked = false, bool enabled = true, MenuTarget target = MenuTarget::Root,
        int preferredOffset = -1);
    bool AddItem(std::string id, std::wstring text, std::function<void()> onClick,
        MenuTarget target, bool checked = false, bool enabled = true,
        int preferredOffset = -1);
    // 返回新增子菜单节点指针；若后续继续向同一父级增删兄弟节点，建议按 id 重新 Find() 或通过 children 参数一次性传入
    MenuNode* AddSubmenu(std::string id, std::wstring text,
        std::vector<MenuNode> children = {}, MenuTarget target = MenuTarget::Root);
    bool AddSeparator(MenuTarget target = MenuTarget::Root);

    bool InsertBefore(const std::string& anchorId, MenuNode node);
    bool InsertAfter(const std::string& anchorId, MenuNode node);
    bool Remove(MenuTarget target);
    bool Remove(const std::string& id) { return m_root.Remove(id); }

private:
    MenuNode& m_root;
    std::string m_customAnchorId;
    static const char* TargetId(MenuTarget target);
};

} // namespace Monitor
