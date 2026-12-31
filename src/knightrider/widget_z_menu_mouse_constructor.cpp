// The constructor of the menu's mouse. CDaviMenuMouse, CDaviMenuNode and CDaviGameObject are the game's names (from
// its RTTI); the other names are ours. The file sorts late on purpose: the linker keeps the first copy of the shared
// functions, and those of the other files are the ones that match.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CDaviGameObject {
public:
    CDaviGameObject(void* p_name, void* p_type); // game_object_constructor.cpp
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc0];
};

class CDaviMenuAnimationManager : public CDaviRC {
public:
    CDaviMenuAnimationManager(); // animation_manager.cpp

    char m_unk0x08[0x34 - 0x08];
};

class CDaviMenuNode : public CDaviGameObject {
public:
    CDaviMenuNode(void* p_unk, void* p_type) : CDaviGameObject(p_unk, p_type)
    {
        m_unk0xc4 = new CDaviMenuAnimationManager;
    }
    virtual ~CDaviMenuNode() {}

    CDaviRCPtr<CDaviMenuAnimationManager> m_unk0xc4; // 0xc4
};

class CLeaf0x00485990 {
public:
    CLeaf0x00485990* Unk0x00485990(); // leaf_getters_100c.cpp
};

struct CUnkMouseRows {
    CUnkMouseRows() { reinterpret_cast<CLeaf0x00485990*>(this)->Unk0x00485990(); }

    char m_unk0x00[0x14];
};

class CDaviMenuMouse : public CDaviMenuNode {
public:
    CDaviMenuMouse(void* p_unk, void* p_type);
    virtual ~CDaviMenuMouse() {}

    CUnkMouseRows m_unk0xc8; // 0xc8
    DaviString m_unk0xdc;    // 0xdc
    int m_unk0xe0;           // 0xe0
    bool m_unk0xe4;          // 0xe4
    int m_unk0xe8;           // 0xe8
    int m_unk0xec;           // 0xec
    int m_unk0xf0;           // 0xf0
    int m_unk0xf4;           // 0xf4
};

// FUNCTION: KNIGHTRIDER 0x004a0350
CDaviMenuMouse::CDaviMenuMouse(void* p_unk, void* p_type)
    : CDaviMenuNode(p_unk, p_type), m_unk0xe0(0), m_unk0xe4(false), m_unk0xe8(0), m_unk0xec(0), m_unk0xf0(0),
      m_unk0xf4(0)
{
}
