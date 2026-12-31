// The constructor of a strip of triangles, the maker of a sun and the first step of a list of objects.
// CTriStrip, NiTriStrips, CDaviGameObject, CDaviGameObjectSun and CDaviGameObjectSunType are the game's names
// (from its RTTI), the others are ours.

#include "davi_string.h"

// What typeid gives, as far as it is used. The compiler's own header needs one that not every copy has.
class type_info {
public:
    const char* name() const;
};

unsigned short* Unk0x004ff880(unsigned int p_count); // handlers_and_factories.cpp

class CUnkShortKeeper {
public:
    short* Unk0x004ff8d0(int p_value); // leaf_methods_three.cpp
};

class CUnkGrower {
public:
    void Unk0x004ff900(int p_unk); // medium_passers.cpp
};

// The engine's own, so only declared to be called.
class NiTriStrips {
public:
    NiTriStrips(unsigned short p_points, void* p_a, void* p_b, void* p_c, void* p_d, unsigned short p_triangles,
                unsigned short p_strips, short* p_lengths, unsigned short* p_indices); // 0x005af7e0
    virtual ~NiTriStrips();

    char m_unk0x04[0x100 - 0x04];
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x005af7e0
// NiTriStrips::NiTriStrips

NiTriStrips::NiTriStrips(unsigned short p_points, void* p_a, void* p_b, void* p_c, void* p_d,
                         unsigned short p_triangles, unsigned short p_strips, short* p_lengths,
                         unsigned short* p_indices)
{
}
#pragma auto_inline(on)

// VTABLE: KNIGHTRIDER 0x00614c04
class CTriStrip : public NiTriStrips {
public:
    CTriStrip(void* p_a, void* p_b, void* p_c, void* p_d, unsigned short p_triangles);
    virtual ~CTriStrip();

    int m_points;     // 0x100
    int m_count;      // 0x104
    int m_unk0x108;   // 0x108
    short* m_lengths; // 0x10c: written before the base is constructed
};

// FUNCTION: KNIGHTRIDER 0x004ff7f0
CTriStrip::CTriStrip(void* p_a, void* p_b, void* p_c, void* p_d, unsigned short p_triangles)
    : NiTriStrips(p_triangles + 2, p_a, p_b, p_c, p_d, p_triangles, 1,
                  reinterpret_cast<CUnkShortKeeper*>(this)->Unk0x004ff8d0(p_triangles + 2),
                  Unk0x004ff880(p_triangles + 2)),
      m_points(p_triangles + 2), m_count(-1), m_unk0x108(0)
{
    reinterpret_cast<CUnkGrower*>(this)->Unk0x004ff900(0);
}

class CDaviGameObject {
public:
    CDaviGameObject(void* p_name, void* p_type); // game_object_constructor.cpp
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc4 - 0x04];
};

class CUnkTextureNode {
public:
    void Unk0x00578d40(); // texture_change_check.cpp
};

class CUnkSunLight {
public:
    void Unk0x00605ad0(CUnkTextureNode* p_node, void* p_scene);
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x00605ad0
void CUnkSunLight::Unk0x00605ad0(CUnkTextureNode* p_node, void* p_scene)
{
}
#pragma auto_inline(on)

struct CUnkSunOwner {
    char m_unk0x00[0x5c];
    CUnkSunLight* m_light; // 0x5c
};

struct CUnkMakeInfo {
    char m_unk0x00[0x0c];
    CUnkSunOwner* m_owner; // 0x0c
};

class CDaviGameObjectSun : public CDaviGameObject {
public:
    CDaviGameObjectSun(DaviString* p_name, void* p_type, CUnkSunLight* p_light, CUnkTextureNode* p_node, void* p_scene)
        : CDaviGameObject(p_name, p_type), m_light(p_light)
    {
        m_light->Unk0x00605ad0(p_node, p_scene);
    }
    virtual ~CDaviGameObjectSun();

    CUnkSunLight* m_light; // 0xc4
};

class CDaviGameObjectSunType {
public:
    CDaviGameObject* Unk0x004bdce0(CUnkTextureNode* p_node, void* p_scene, CUnkMakeInfo* p_info);

    char m_unk0x00[0x0c];
    int m_objects; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x004bdce0
CDaviGameObject* CDaviGameObjectSunType::Unk0x004bdce0(CUnkTextureNode* p_node, void* p_scene, CUnkMakeInfo* p_info)
{
    DaviString name = DaviString::Format("Sun%d", m_objects);
    CDaviGameObject* sun = new CDaviGameObjectSun(&name, this, p_info->m_owner->m_light, p_node, p_scene);
    p_node->Unk0x00578d40();
    return sun;
}

class CUnkInitialized {
public:
    virtual void V00();
    virtual void Unk0x04(void* p_unk);

    int m_unk0x04;
    DaviString m_name; // 0x08
};

class CUnkInitializer {
public:
    void Unk0x004b4b80(void* p_unk);
    void Unk0x004b4bf0(void* p_unk);

    char m_unk0x00[0x18];
    CUnkInitialized** m_items; // 0x18
    int m_count;               // 0x1c
    char m_unk0x20[0x49 - 0x20];
    bool m_done; // 0x49
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004b4bf0
void CUnkInitializer::Unk0x004b4bf0(void* p_unk)
{
}
#pragma auto_inline(on)

// The text was for a log; it is made and thrown away.
// FUNCTION: KNIGHTRIDER 0x004b4b80
void CUnkInitializer::Unk0x004b4b80(void* p_unk)
{
    for (int i = 0; i < m_count; i++) {
        CUnkInitialized* item = m_items[i];
        DaviString::Format("    %s::Initialize() type '%s'", typeid(*item).name(), item->m_name.Text());
        item->Unk0x04(p_unk);
    }
    Unk0x004b4bf0(p_unk);
    m_done = true;
}
