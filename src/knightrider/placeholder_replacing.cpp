// A placeholder in a scene: a node that is replaced by a part of another scene file, and the making of the game object
// that the part stands for. CDaviGameObjectPlaceHolderType and CDaviRCPtr are the game's names (from its RTTI and its
// templates), the others are ours. The names of the settings are in launch_settings.cpp.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_sorted_array.h"
#include "davi_string.h"
#include "ini_file.h"

#include <math.h>
#include <string.h>

class CDaviGameState;

// The linker kept one copy constructor for all counted pointers (0x004b4340).
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

    CDaviGameState* m_object;
};

typedef CDaviRCPtr<CDaviGameState> CUnkPassedPart;

struct CUnkPartPlace {
    float m_x;
    float m_y;
    float m_z;
};

struct CUnkPartTurn {
    float m_values[9];
};

// A node of a scene.
class CUnkOwnCounted {
public:
    virtual ~CUnkOwnCounted();
    virtual void v04(), v08(), v0c(), v10(), v14(), v18(), v1c(), v20(), v24(), v28(), v2c(), v30(), v34(), v38();
    virtual void v3c(), v40(), v44(), v48(), v4c(), v50(), v54(), v58(), v5c();
    virtual void Update(float p_time, int p_unk); // 0x60

    void AddRef() { m_refCount++; }
    // The release, as in node_iterators.cpp.
    void Unk0x00403d90()
    {
        if (--m_refCount == 0) {
            delete this;
        }
    }

    int m_refCount; // 0x04
    char m_unk0x08[0x18 - 0x08];
    CUnkOwnCounted* m_parent; // 0x18
    char m_unk0x1c[0x2c - 0x1c];
    CUnkPartTurn m_turn;   // 0x2c
    CUnkPartPlace m_place; // 0x50
    float m_scale;         // 0x5c
};

struct CUnkPart {
    CUnkPart() : m_object(0) {}
    CUnkPart(CUnkOwnCounted* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    CUnkPart(const CUnkPart& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkPart()
    {
        if (m_object) {
            m_object->Unk0x00403d90();
        }
    }
    void operator=(CUnkOwnCounted* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Unk0x00403d90();
        }
        m_object = p_object;
    }
    void operator=(const CUnkPart& p_other)
    {
        if (p_other.m_object) {
            p_other.m_object->AddRef();
        }
        if (m_object) {
            m_object->Unk0x00403d90();
        }
        m_object = p_other.m_object;
    }

    CUnkOwnCounted* Get() const { return m_object; }
    CUnkOwnCounted* operator->() const { return m_object; }

    CUnkOwnCounted* m_object;
};

// The classes that the functions have in the files that hold them. The pointers to functions below only serve the
// match: each file has its own class for a node, so these functions take the same arguments under other names. The
// casts change nothing in the code and let the calls pair.
class CUnkKindObject;
class CUnkGraphicalNode;
class CUnkSceneNode;
class NiNode;

bool Unk0x0048e130(const DaviString& p_path, CDaviRCPtr<CUnkKindObject> p_parent, const DaviString& p_name,
    CDaviRCPtr<CUnkKindObject>& p_part); // named_part_attaching.cpp
typedef bool (*CUnkPartLoad)(
    const DaviString& p_path, CUnkPassedPart p_parent, const DaviString& p_name, CUnkPart& p_part);

bool Unk0x0048deb0(CDaviRCPtr<CUnkSceneNode> p_scene, CDaviGameState* p_node); // start_position.cpp
typedef bool (*CUnkPartDetach)(CUnkPassedPart p_parent, CUnkOwnCounted* p_node);

// The files of parts that are kept loaded: the game's CDaviNiGeometryCache (geometry_cache_parts.cpp).
class CUnkPartCache {
public:
    bool Unk0x004892c0(const DaviString& p_path, CDaviRCPtr<NiNode> p_parent, const DaviString& p_name,
        CDaviRCPtr<CUnkGraphicalNode>& p_part, DaviString p_look, bool p_unk); // geometry_cache_parts.cpp
};
typedef bool (CUnkPartCache::*CUnkPartFind)(const DaviString& p_path, CUnkPassedPart p_parent,
    const DaviString& p_name, CUnkPart& p_part, DaviString p_look, bool p_unk);

class CUnk0x004a6b10 {
public:
    int Unk0x004a6b10(); // trivial_methods.cpp: gives the object
};

// The settings of a placeholder. 0x004bcb50 reads them from the section "Replace". The same object is CUnk0x004bcb50
// in launch_settings.cpp, which reads it, and CUnkReplaceSettings in level_node_and_log_methods.cpp, which has the
// constructor.
class CUnkReplaceSettings {
public:
    CUnkReplaceSettings(); // level_node_and_log_methods.cpp

    CUnkPart Unk0x004bcd10();

    bool m_copyTransform;        // 0x00
    bool m_childrenOnly;         // 0x01
    DaviString m_type;           // 0x04
    DaviString m_fileName;       // 0x08
    DaviString m_objectName;     // 0x0c
    CUnkPart m_node;             // 0x10: the placeholder
    CUnkPart m_made;             // 0x14: what comes in its place
    CDaviRCPtr<CDaviRC> m_cache; // 0x18: the geometry cache, a CUnkPartCache
};

class CUnkRefObject;

class CUnk0x004bcb50 {
public:
    void Unk0x004bcb50(CUnkRefObject* p_object, CDaviIniFile* p_file, CDaviRC* p_geometry); // launch_settings.cpp
};

DaviString Unk0x0048dda0(void* p_node); // small_forwards.cpp: the name of the node
DaviString Unk0x0048df10(void* p_from); // hundred_byte_methods.cpp: the settings of the node
DaviString Unk0x0048e3d0(
    void* p_unk, const char* p_section, const char* p_key, const char* p_default); // scene_node_texts.cpp

extern const char g_unk0x00610d8c[]; // the empty text, of sound_and_pad_settings.cpp

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp
};

// An object that a type made; the only member used here. LIKELY the game's CDaviGameObject, which has a bool in the
// same place (game_object_constructor.cpp).
struct CUnkTypeMadeObject {
    char m_unk0x00[0x08];
    bool m_unk0x08; // 0x08
};

class CUnkStateMaker {
public:
    // state_maker_forward.cpp
    void* Unk0x004bded0(CUnkPassedPart p_state, int p_first, int p_second, int p_third);
};

// A type of game objects, as in node_type_finding.cpp.
class CUnkNamedItem;

// The same object as CDaviGameLevel in game_level_constructor.cpp; named as in node_type_finding.cpp.
class CUnkLevelTypes {
public:
    CUnkNamedItem* Find(const DaviString& p_name)
    {
        int index = m_types.IndexOf(p_name);
        if (index < 0) {
            return 0;
        }
        return m_types[index];
    }

    char m_unk0x00[0x18];
    DaviSortedArray<CUnkNamedItem*, DaviString> m_types; // 0x18
};

// Replaces the placeholder and makes the object of the type that it or the new part names. Gives nothing when the part
// could not be loaded, when there is no type, or when the level does not know it.
// Quirk of the original: when both name a type, the two are compared and nothing is done with the answer; the type of the
// placeholder is used.
// FUNCTION: KNIGHTRIDER 0x004bc7b0
void* Unk0x004bc7b0(CUnkReplaceSettings* p_replace, CUnkLevelTypes* p_level, CUnk0x004844c0* p_application, bool p_unk)
{
    p_replace->m_fileName = p_application->Unk0x004844c0(p_replace->m_fileName, "nif");
    CUnkPart node = p_replace->Unk0x004bcd10();
    if (!node.Get()) {
        return 0;
    }
    DaviString name = Unk0x0048dda0(node.Get());
    DaviString text = Unk0x0048df10(node.Get());
    CDaviIniFakeFile file(name, text);
    DaviString type = p_replace->m_type;
    DaviString nodeType = Unk0x0048e3d0(node.Get(), "General", "Type", g_unk0x00610d8c);
    if (strcmp(nodeType.Text(), g_unk0x00610d8c) != 0) {
        if (type.IsSpace()) {
            type = nodeType;
        }
        else {
            type.CompareNoCase(nodeType);
        }
    }
    if (type.IsSpace()) {
        return 0;
    }
    CUnkNamedItem* found = p_level->Find(type);
    if (!found) {
        return 0;
    }
    CUnkTypeMadeObject* made = static_cast<CUnkTypeMadeObject*>(
        reinterpret_cast<CUnkStateMaker*>(found)->Unk0x004bded0(reinterpret_cast<const CUnkPassedPart&>(node), reinterpret_cast<int>(&file),
            reinterpret_cast<int>(p_level), reinterpret_cast<int>(p_application)));
    if (made && p_unk) {
        made->m_unk0x08 = true;
    }
    return made;
}

// game_object_types.cpp has the constructor.
class CDaviGameObjectPlaceHolderType {
public:
    void* Unk0x004bca60(CUnkPart p_node, CDaviIniFile* p_file, int p_level, int p_application);

    char m_unk0x00[0x14];
    bool m_unk0x14; // 0x14
    char m_unk0x15[0x34 - 0x15];
    CDaviRCPtr<CDaviRC> m_cache; // 0x34
};

// The first function of the table (0x0061310c): makes the object for a placeholder. The class in
// game_object_types.cpp, which has that table, does not declare it, so there the first place LIKELY still holds that
// of the base, 0x004ad690.
// FUNCTION: KNIGHTRIDER 0x004bca60
void* CDaviGameObjectPlaceHolderType::Unk0x004bca60(
    CUnkPart p_node, CDaviIniFile* p_file, int p_level, int p_application)
{
    CUnkReplaceSettings replace;
    reinterpret_cast<CUnk0x004bcb50*>(&replace)->Unk0x004bcb50(reinterpret_cast<CUnkRefObject*>(p_node.Get()), p_file,
        m_cache.Get());
    // Found by trying forms: the flag in a local.
    bool unk = m_unk0x14;
    return Unk0x004bc7b0(&replace, reinterpret_cast<CUnkLevelTypes*>(p_level),
        reinterpret_cast<CUnk0x004844c0*>(p_application), unk);
}

// Loads the part under the parent of the placeholder, gives it the place, the turn and the size (without its sign) of the
// placeholder when CopyTransform is set, and takes the placeholder from the scene if it has a parent. m_childrenOnly
// is not used here.
// FUNCTION: KNIGHTRIDER 0x004bcd10
CUnkPart CUnkReplaceSettings::Unk0x004bcd10()
{
    CUnkOwnCounted* above = m_node.Get();
    if (above) {
        above = above->m_parent;
    }
    CUnkPart parent(above);
    CUnkPart part;
    bool loaded;
    if (m_cache.Get()) {
        loaded = (reinterpret_cast<CUnkPartCache*>(reinterpret_cast<CUnk0x004a6b10*>(&m_cache)->Unk0x004a6b10())
                      ->*reinterpret_cast<CUnkPartFind>(&CUnkPartCache::Unk0x004892c0))(
            m_fileName, reinterpret_cast<const CUnkPassedPart&>(parent), m_objectName, part, "", false);
    }
    else {
        loaded = reinterpret_cast<CUnkPartLoad>(Unk0x0048e130)(m_fileName, reinterpret_cast<const CUnkPassedPart&>(parent), m_objectName, part);
    }
    if (!loaded) {
        m_made = 0;
        return 0;
    }
    if (m_node.Get()) {
        if (m_copyTransform) {
            part->m_place = m_node->m_place;
            part->m_turn = m_node->m_turn;
            part->m_scale = static_cast<float>(fabs(m_node->m_scale));
            part->Update(-1.0f, 1);
        }
        if (parent.Get()) {
            reinterpret_cast<CUnkPartDetach>(Unk0x0048deb0)(reinterpret_cast<const CUnkPassedPart&>(parent), m_node.Get());
            parent->Update(-1.0f, 1);
        }
    }
    m_made = part;
    return part;
}
