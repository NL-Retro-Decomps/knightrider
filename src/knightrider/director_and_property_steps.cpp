// A step of the cinematic director, the constructor of a menu property and a test of the shadow iterator.
// CDaviGameObjectCinematicDirector, CDaviMenuObject, CDaviMenuPropertyBase, CDaviMenuProperty,
// CDaviMenuPropertyBool, CDaviShadowSkinIterator and CDaviGameLevelNodeInfo are the game's names (from its
// RTTI), the others are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

struct CUnkOwner;

class CUnkTeller {
public:
    void Unk0x0041dec0(CUnkOwner* p_owner); // sibling_shapes.cpp
};

class CUnkListeners {
public:
    void Unk0x0041de80(CUnkOwner* p_owner); // leaf_methods_elements.cpp
    void Unk0x0041df00(CUnkOwner* p_owner);
};

class CUnkListenedTo {
public:
    void Unk0x004b7d40(); // level_node_and_log_methods.cpp
};

class CUnk0x004d2870 {
public:
    char m_unk0x00[0x38];
    bool m_unk0x38; // 0x38
};

extern CUnk0x004d2870* g_unk0x0065b5f4;

class CDaviGameObjectCinematicDirector {
public:
    void Unk0x00420210(CUnkOwner* p_owner);
    void Unk0x004206e0(CUnkOwner* p_owner);

    char m_unk0x00[0xc4];
    CUnkListeners** m_shots; // 0xc4
    char m_unk0xc8[0xdc - 0xc8];
    int m_shot;     // 0xdc
    int m_nextShot; // 0xe0
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004206e0
void CDaviGameObjectCinematicDirector::Unk0x004206e0(CUnkOwner* p_owner)
{
}
#pragma auto_inline(on)

// Goes on with the shot that plays; at a change the old shot is ended and the new one started.
// FUNCTION: KNIGHTRIDER 0x00420210
void CDaviGameObjectCinematicDirector::Unk0x00420210(CUnkOwner* p_owner)
{
    bool changed = false;
    int old = -1;
    if (m_nextShot != m_shot) {
        old = m_shot;
        m_shot = m_nextShot;
        changed = true;
    }
    if (m_shot >= 0) {
        CUnkListeners* shot = m_shots[m_shot];
        if (shot) {
            if (changed) {
                reinterpret_cast<CUnkListenedTo*>(this)->Unk0x004b7d40();
                if (old >= 0) {
                    reinterpret_cast<CUnkTeller*>(m_shots[old])->Unk0x0041dec0(p_owner);
                }
                shot->Unk0x0041de80(p_owner);
            }
            shot->Unk0x0041df00(p_owner);
        }
    }
    if (g_unk0x0065b5f4->m_unk0x38) {
        Unk0x004206e0(p_owner);
    }
}

template <class T>
class DaviArray;

struct IniUse;

// Its constructor is a call in the original.
template <>
class DaviArray<IniUse*> {
public:
    DaviArray();

    int m_items;
    int m_count;
    int m_capacity;
};

class CDaviMenuObject : public CDaviRC {
public:
    CDaviMenuObject();
    virtual void* Unk0x00490a70();
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004a16c0
CDaviMenuObject::CDaviMenuObject()
{
}
#pragma auto_inline(on)

class CDaviMenuPropertyBase : public CDaviMenuObject {
public:
    CDaviMenuPropertyBase(const DaviString& p_name) : m_unk0x08(0), m_name(p_name) {}
    virtual ~CDaviMenuPropertyBase();

    int m_unk0x08;     // 0x08
    DaviString m_name; // 0x0c
};

struct CUnkEmptyRow {
    CUnkEmptyRow() : m_items(0), m_count(0), m_capacity(0) {}

    int m_items;
    int m_count;
    int m_capacity;
};

template <class T>
class CDaviMenuProperty : public CDaviMenuPropertyBase {
public:
    CDaviMenuProperty(const DaviString& p_name, T p_value, bool p_unk0x10)
        : CDaviMenuPropertyBase(p_name), m_unk0x10(p_unk0x10), m_unk0x11(false), m_value(p_value),
          m_unk0x2d(p_value), m_unk0x2e(p_value)
    {
    }

    bool m_unk0x10;
    bool m_unk0x11;
    DaviArray<IniUse*> m_unk0x14;
    DaviArray<IniUse*> m_unk0x20;
    T m_value; // 0x2c
    T m_unk0x2d;
    T m_unk0x2e;
    CUnkEmptyRow m_unk0x30;
    CUnkEmptyRow m_unk0x3c;
    CUnkEmptyRow m_unk0x48;
    CUnkEmptyRow m_unk0x54;
};

// VTABLE: KNIGHTRIDER 0x0061113c
class CDaviMenuPropertyBool : public CDaviMenuProperty<bool> {
public:
    CDaviMenuPropertyBool(const DaviString& p_name, bool p_value, bool p_unk0x10);
    virtual ~CDaviMenuPropertyBool();
};

// FUNCTION: KNIGHTRIDER 0x00491950
CDaviMenuPropertyBool::CDaviMenuPropertyBool(const DaviString& p_name, bool p_value, bool p_unk0x10)
    : CDaviMenuProperty<bool>(p_name, p_value, p_unk0x10)
{
}

struct CUnkRtti {
    const char* m_name;
    const CUnkRtti* m_base; // 0x04
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp

class CUnkSceneNode {
public:
    virtual ~CUnkSceneNode();
    virtual const CUnkRtti* GetRtti() const; // vtable+0x04

    bool IsKindOf(const CUnkRtti* p_rtti) const
    {
        for (const CUnkRtti* rtti = GetRtti(); rtti; rtti = rtti->m_base) {
            if (rtti == p_rtti) {
                return true;
            }
        }
        return false;
    }

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CDaviGameLevelNodeInfo {
public:
    CDaviGameLevelNodeInfo(int p_unk0, int p_unk1, int p_unk2); // level_node_and_log_methods.cpp
    virtual ~CDaviGameLevelNodeInfo();

    char m_unk0x04[0x1a - 0x04];
    bool m_unk0x1a; // 0x1a
};

struct CUnkShadowSettings {
    char m_unk0x00[0x0c];
    int m_unk0x0c;
};

class CUnkShadowMaker {
public:
    void Unk0x004b2880(CDaviRCPtr<CUnkSceneNode> p_node);
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004b2880
void CUnkShadowMaker::Unk0x004b2880(CDaviRCPtr<CUnkSceneNode> p_node)
{
}
#pragma auto_inline(on)

class CDaviShadowSkinIterator {
public:
    void Unk0x004b30b0(CUnkSceneNode* p_node, bool* p_goOn);

    char m_unk0x00[0x14];
    CUnkShadowMaker* m_maker;       // 0x14
    CUnkShadowSettings* m_settings; // 0x18
};

// FUNCTION: KNIGHTRIDER 0x004b30b0
void CDaviShadowSkinIterator::Unk0x004b30b0(CUnkSceneNode* p_node, bool* p_goOn)
{
    if (p_node && p_node->IsKindOf(reinterpret_cast<const CUnkRtti*>(&g_unk0x0065cdb0))) {
        CDaviRCPtr<CUnkSceneNode> node(p_node);
        CDaviGameLevelNodeInfo info(reinterpret_cast<int>(p_node), m_settings->m_unk0x0c, 0);
        if (info.m_unk0x1a) {
            m_maker->Unk0x004b2880(p_node);
            *p_goOn = false;
        }
    }
}
