// What the type of a sky box does with a corona in the scene of the sky. CDaviGameObjectSkyBoxType, CDaviObjectRefProp,
// CDaviRC, CDaviRCPtr and NiNode are names of the game and its engine (from the RTTI); the other names are ours.

// The original has the release of the old corona in place where m_corona is emptied and calls it where it gets a new one.
// Found by trying: one release for both is put in place twice, also with a smaller inline_depth.
#define DAVI_RC_CALLS_DELETE_THIS
#define DAVI_RC_CALLS_RELEASE

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

#include <string.h>

DaviString Unk0x0048df10(void* p_from); // hundred_byte_methods.cpp: the settings of the node

class CUnkRtti {
public:
    const char* m_name;
    const CUnkRtti* m_base; // 0x04
};

extern int g_unk0x0065cdb0; // the type NiNode, of name_links.cpp

// A node of the scene.
class NiNode {
public:
    virtual ~NiNode();
    virtual const CUnkRtti* GetRtti() const; // vtable+0x04

    bool IsKindOf(const void* p_rtti) const
    {
        for (const CUnkRtti* rtti = GetRtti(); rtti; rtti = rtti->m_base) {
            if (rtti == p_rtti) {
                return true;
            }
        }
        return false;
    }

    char m_unk0x04[0xe4 - 0x04];
    NiNode** m_children; // 0xe4
    int m_unk0xe8;
    int m_unk0xec;
    unsigned int m_used; // 0xf0
};

// The nested choice makes the compiler test the result again, as the original does.
inline NiNode* Cast(const void* p_rtti, NiNode* p_node)
{
    return p_node ? (p_node->IsKindOf(p_rtti) ? p_node : 0) : 0;
}

// One step more than the call itself: the argument is then taken as the original does (graphical_object_shadow.cpp).
inline DaviString TextOf(NiNode* p_node)
{
    return Unk0x0048df10(p_node);
}

// The counted pointer to a node, whose constructor is a call.
template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // 0x00490050, leaf_getters_100c.cpp

    NiNode* m_object;
};

class CDaviGameState;

class CUnkStateMaker {
public:
    // state_maker_forward.cpp
    void* Unk0x004bded0(CDaviRCPtr<CDaviGameState> p_state, int p_first, int p_second, int p_third);
};

// For the constructor of the argument, which is a call here.
typedef void* (CUnkStateMaker::*CUnkMakeObject)(CDaviRCPtr<NiNode>, int, int, int);

class CLeaf0x00401c60 {
public:
    int Unk0x00401c60(); // leaf_getters_100d.cpp: the number of pointers to an object
};

// An object that such a pointer can have: the game's CDaviObjectWithRefProp.
class CUnkPointedAt {
public:
    virtual void Delete(int p_flags); // the deleting destructor
};

class CFixedProperty : public CDaviRC {
public:
    // As Release, in place.
    void Drop()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }

    CUnkPointedAt* m_object; // 0x08
};

// Its end is in ini_file_system.cpp.
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    CDaviRCPtr(CFixedProperty* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CDaviRCPtr();

    void operator=(CFixedProperty* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }

    void Empty()
    {
        if (m_object) {
            m_object->Drop();
        }
        m_object = 0;
    }

    CFixedProperty* operator->() const { return m_object; }
    CFixedProperty* Get() const { return m_object; }

    CFixedProperty* m_object; // 0x00
};

// The pointer whose end also deletes an object that only one pointer still has (CUnkMenuPtr in menu_object_pointers.h).
class CUnkMadePtr {
public:
    ~CUnkMadePtr()
    {
        if (m_proxy.m_object) {
            CUnkPointedAt* object = m_proxy.m_object->m_object;
            if (object) {
                int uses = reinterpret_cast<CLeaf0x00401c60*>(object)->Unk0x00401c60();
                if (uses == 1) {
                    object->Delete(1);
                }
            }
        }
    }

    CDaviRCPtr<CFixedProperty> m_proxy; // 0x00
};

class CDaviObjectRefProp;

class CDaviObjectWithRefProp {
public:
    CDaviRCPtr<CDaviObjectRefProp> Unk0x004da710(); // object_ref_prop.cpp
};

// Through another type of the same function, so that the pointer it gives ends as CUnkMadePtr does, as in the original.
typedef CUnkMadePtr (CDaviObjectWithRefProp::*CUnkGetRef)();

struct CUnkSortedTable;
void* Unk0x004c5a90(const CUnkSortedTable* p_table); // leaf_methods_three.cpp: the type Corona of a level

class CUnkLevelObjects {
public:
    void Unk0x004b5560(void* p_object); // level_object_adding.cpp
};

struct CUnkSkyScene {
    char m_unk0x00[0x08];
    NiNode* m_root; // 0x08
};

// game_object_sky_box_type.cpp has the table.
class CDaviGameObjectSkyBoxType {
public:
    void Unk0x004bd490(CUnkLevelObjects* p_level, int p_third);

    char m_unk0x00[0x40];
    CUnkSkyScene* m_scene;               // 0x40
    CDaviRCPtr<CFixedProperty> m_corona; // 0x44
};

// Makes the first corona in the scene of the sky and puts it in the level: the first group below the root whose text has
// Corona as Type, or has a section GENERAL without a Type.
// FUNCTION: KNIGHTRIDER 0x004bd490
void CDaviGameObjectSkyBoxType::Unk0x004bd490(CUnkLevelObjects* p_level, int p_third)
{
    if (m_scene) {
        for (unsigned int i = 0; i < m_scene->m_root->m_used; i++) {
            NiNode* node = Cast(&g_unk0x0065cdb0, m_scene->m_root->m_children[i]);
            if (node) {
                CDaviIniFakeFile file("UserSettings", TextOf(node));
                CDaviSettingCategory* general = reinterpret_cast<CDaviSettingCategory*>(file.FindSection("GENERAL"));
                if (general && !_strcmpi("Corona", general->Unk0x004dca10("Type", "Corona")->Unk0x004dd850().Text())) {
                    CUnkMakeObject make = reinterpret_cast<CUnkMakeObject>(&CUnkStateMaker::Unk0x004bded0);
                    CDaviObjectWithRefProp* corona = static_cast<CDaviObjectWithRefProp*>(
                        (static_cast<CUnkStateMaker*>(Unk0x004c5a90(reinterpret_cast<CUnkSortedTable*>(p_level)))->*make)(
                            node, reinterpret_cast<int>(&file), reinterpret_cast<int>(p_level), p_third));
                    if (!corona) {
                        m_corona.Empty();
                    }
                    else {
                        CUnkGetRef get = reinterpret_cast<CUnkGetRef>(&CDaviObjectWithRefProp::Unk0x004da710);
                        CDaviRCPtr<CFixedProperty> made((corona->*get)().m_proxy.Get());
                        m_corona = made.Get();
                    }
                    p_level->Unk0x004b5560(!m_corona.Get() ? 0 : m_corona->m_object);
                    return;
                }
            }
        }
    }
}
