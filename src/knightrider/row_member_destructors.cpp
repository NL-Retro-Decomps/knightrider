// Deleting destructors of classes that hold rows. The class names are the game's (from its RTTI); the member
// names are ours. Each constructor here is empty: it is only there so that the compiler writes the table.

#include "davi_array.h"
#include "davi_menu_node.h"
#include "davi_string.h"

class CDaviMenuFocusFollower : public CDaviMenuNode {
public:
    CDaviMenuFocusFollower();

    int m_unk0xc8;
    DaviArray<DaviString> m_unk0xcc; // 0xcc
    DaviString m_unk0xd8;
    DaviString m_unk0xdc;
};

// SYNTHETIC: KNIGHTRIDER 0x0049dfc0
// CDaviMenuFocusFollower::`scalar deleting destructor'

CDaviMenuFocusFollower::CDaviMenuFocusFollower() : CDaviMenuNode(0, 0)
{
}

class CDebugMenuItem {
public:
    CDebugMenuItem();
    virtual ~CDebugMenuItem();

    char m_unk0x04[0x94];
};

class CDebugMenuItemToggleList : public CDebugMenuItem {
public:
    CDebugMenuItemToggleList();

    DaviArray<DaviString> m_unk0x98; // 0x98
    int m_unk0xa4;
    DaviString m_unk0xa8;
};

// SYNTHETIC: KNIGHTRIDER 0x00420e50
// CDebugMenuItemToggleList::`scalar deleting destructor'

CDebugMenuItemToggleList::CDebugMenuItemToggleList()
{
}
