// What makes the sun of a level. CDaviGameObject, CDaviGameObjectSun and CDaviGameObjectSunType are the game's
// names (from its RTTI); the other names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

DaviString Unk0x0048dda0(void* p_node); // small_forwards.cpp: the name of the node

class CUnkRtti {
public:
    const char* m_name;
    const CUnkRtti* m_base; // 0x04
};

extern CUnkRtti g_unk0x0065ce40; // scene_collect.cpp: the type of a light

class CUnkNiObject {
public:
    virtual void Unk0x00();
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
};

// The nested choice makes the compiler test the result again, as the original does.
inline CUnkNiObject* Cast(const CUnkRtti* p_rtti, CUnkNiObject* p_object)
{
    return p_object ? (p_object->IsKindOf(p_rtti) ? p_object : 0) : 0;
}

// What a counted pointer to a state counts; its release does not mark the count.
class CDaviGameState {
public:
    virtual ~CDaviGameState();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0xe4 - 0x08];
    CUnkNiObject** m_effects; // 0xe4
};

template <class T>
class CDaviRCPtr;

template <>
class CDaviRCPtr<CDaviGameState> {
public:
    ~CDaviRCPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CDaviGameState* m_object;
};

class CDaviGameObject {
public:
    CDaviGameObject(void* p_name, void* p_type); // game_object_constructor.cpp
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc4 - 0x04];
};

class CUnkTextureNode;

class CUnkSunLight {
public:
    void Unk0x00605ad0(CUnkTextureNode* p_node, void* p_scene); // shape_clones.cpp
};

struct CUnkSunOwner {
    char m_unk0x00[0x5c];
    CUnkSunLight* m_light; // 0x5c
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
    CDaviGameObjectSun* Unk0x004bda50(
        CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, CUnkSunOwner* p_owner, int p_unk);

    int Number() const { return m_number; }

    char m_unk0x00[0x0c];
    int m_number; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x004bda50
CDaviGameObjectSun* CDaviGameObjectSunType::Unk0x004bda50(
    CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, CUnkSunOwner* p_owner, int)
{
    CUnkNiObject* light = Cast(&g_unk0x0065ce40, p_state.m_object->m_effects[0]);
    if (light) {
        DaviString name = DaviString::Format("%s_%d", Unk0x0048dda0(p_state.m_object).Text(), Number());
        IniSection* section = p_file->FindSection("LIGHTING");
        int flags = 0;
        if (section) {
            CDaviSettingCategory* settings = reinterpret_cast<CDaviSettingCategory*>(section);
            int dynamic = settings->Unk0x004dca10("Dynamic", "0")->Unk0x004dd850().ToInt();
            int shadowMaps = settings->Unk0x004dca10("CastRuntimeShadowMaps", "0")->Unk0x004dd850().ToInt();
            int onDynamic = settings->Unk0x004dca10("CastRuntimeNiLightingOnDynamic", "0")->Unk0x004dd850().ToInt();
            int onStatic = settings->Unk0x004dca10("CastRuntimeNiLightingOnStatic", "0")->Unk0x004dd850().ToInt();
            if (dynamic == 1) {
                flags = 2;
            }
            if (shadowMaps == 1) {
                flags |= 0x40000;
            }
            if (onDynamic == 1) {
                flags |= 0x80000;
            }
            if (onStatic == 1) {
                flags |= 0x100000;
            }
        }
        return new CDaviGameObjectSun(
            &name,
            this,
            p_owner->m_light,
            reinterpret_cast<CUnkTextureNode*>(light),
            reinterpret_cast<void*>(flags)
        );
    }
    return 0;
}
