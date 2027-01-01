// Reading the skins of a bolt effect. CEffectBolt is the game's name (from its RTTI), the others are ours.

#include "bolt_effect.h"
#include "davi_string.h"

struct CUnkDivided; // tiny_methods2.cpp: the settings of a bolt, of which 0x004ebfb0 reads the frequency
class CDaviGameState;
class CDaviIniFile;
class CDaviSettingList;

class CUnkEffectMesh : public CUnkPlainCounted {};

struct CUnkModelNode {
    CUnkEffectMesh* Unk0x004f9860(); // maker_factory_methods.cpp

    DaviString m_name;                 // 0x00
    CDaviRCPtr<CUnkEffectMesh> m_node; // 0x04
};

CUnkModelNode Unk0x004f96a0(void* p_state, const DaviString& p_name);
void Unk0x004e9200(CDaviGameState* p_node, bool p_children);

class CUnkBoltSettings {
public:
    void Unk0x004ebf60(CDaviSettingList* p_file, int p_index, const CUnkDivided* p_divided); // bolt_settings.cpp
};

// The settings of one skin as they are before the file is read, as in bolt_settings.cpp.
struct CUnkBoltSkinDefaults {
    CUnkBoltSkinDefaults() : m_frequency(20.0f) {}

    DaviString m_material; // 0x00
    float m_frequency;     // 0x04
};

class CLeaf0x004ecbe0 {
public:
    CLeaf0x004ecbe0* Unk0x004ecbe0(); // leaf_getters_50d.cpp: the constructor of CUnkBoltSkinDefaults
};

// The same settings, of which the constructor is a call.
struct CUnkSkinSettings {
    CUnkSkinSettings() { reinterpret_cast<CLeaf0x004ecbe0*>(this)->Unk0x004ecbe0(); }
    ~CUnkSkinSettings() { Settings()->m_material.~DaviString(); }

    void operator=(const CUnkBoltSkinDefaults& p_other)
    {
        Settings()->m_material = p_other.m_material;
        Settings()->m_frequency = p_other.m_frequency;
    }
    CUnkBoltSkinDefaults* Settings() { return reinterpret_cast<CUnkBoltSkinDefaults*>(this); }

    int m_storage[2];
};

struct CUnkSkinSourcePointer {
    CUnkSkinSourcePointer() : m_object(0) {}
    ~CUnkSkinSourcePointer()
    {
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
    }
    void operator=(CUnkPlainCounted* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }

    CUnkPlainCounted* m_object; // 0x00
};

struct CUnkSkinShapePointer {
    CUnkSkinShapePointer() : m_pointer(0) {}
    ~CUnkSkinShapePointer()
    {
        if (m_pointer.m_object) {
            reinterpret_cast<CUnkPlainCounted*>(m_pointer.m_object)->Release();
        }
    }

    CDaviRCPtr<NiNode> m_pointer; // 0x00
};

// A CUnkBoltSkin (bolt_effect.h) while it is read.
struct CUnkReadSkin {
    CUnkReadSkin() : m_shown(false), m_elapsed(0.0f) {}

    CUnkSkinSourcePointer m_source; // 0x00
    CUnkSkinShapePointer m_shape;   // 0x04
    bool m_shown;                   // 0x08
    float m_elapsed;                // 0x0c
    CUnkSkinSettings m_settings;    // 0x10
};

// The growth and the copy of the row are functions of their own, under the names that other files have for them.
struct CUnkOwnedPair;

template <>
class DaviArray<CUnkOwnedPair> {
public:
    void Reserve(int p_capacity); // row_growth_and_walks.cpp
};

struct CUnkCopiedEntry {
    CUnkCopiedEntry(const CUnkCopiedEntry& p_other); // handlers_and_factories.cpp

    int m_unk0x00[6];
};

struct CUnkSkinRow {
    void Add(const CUnkReadSkin& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (m_count > 1 ? m_count : 1);
            if (capacity > 0x5555555) {
                capacity = 0x5555555;
            }
            reinterpret_cast<DaviArray<CUnkOwnedPair>*>(this)->Reserve(capacity);
        }
        new (m_items + m_count) CUnkCopiedEntry(reinterpret_cast<const CUnkCopiedEntry&>(p_item));
        m_count++;
    }

    CUnkBoltSkin* m_items; // 0x00
    int m_count;           // 0x04
    int m_capacity;        // 0x08
};

// A skin takes the looks of the node that its settings name. What happens to the children of that node then is up to
// its own setting "EffectChildrenAction" (0x004e9200): "Hide" hides them, "Remove" takes them off, and anything else,
// such as "Leave", which is the default, does nothing.
// FUNCTION: KNIGHTRIDER 0x004eca10
void CEffectBolt::Unk0x004eca10(void* p_state, CDaviIniFile* p_file)
{
    for (int i = 0; i < m_wantedSkins; i++) {
        CUnkReadSkin skin;
        CUnkBoltSkinDefaults settings;
        reinterpret_cast<CUnkBoltSettings*>(&settings)->Unk0x004ebf60(
            reinterpret_cast<CDaviSettingList*>(p_file), i, reinterpret_cast<const CUnkDivided*>(&m_amplitude));
        skin.m_settings = settings;
        if (settings.m_material.Length() != 0) {
            CUnkModelNode model = Unk0x004f96a0(p_state, settings.m_material);
            CUnkEffectMesh* mesh = model.Unk0x004f9860();
            if (mesh) {
                skin.m_source = mesh;
                Unk0x004e9200(reinterpret_cast<CDaviGameState*>(mesh), false);
            }
        }
        reinterpret_cast<CUnkSkinRow*>(&m_skins)->Add(skin);
    }
}
