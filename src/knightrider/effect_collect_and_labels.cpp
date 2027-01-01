// Collects the parts of an effect's node, and shows a text of the language file on a car's state. The names are
// ours.

#include "davi_language.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CUnkSceneGroup;
class CDaviGameState;

class CUnkSceneCollector {
public:
    void Unk0x004eb710(CUnkSceneGroup* p_node);
    int Unk0x004eb3d0(CUnkSceneGroup* p_group); // scene_collect.cpp
    int Unk0x004eb570(CUnkSceneGroup* p_group);
};

// Counted like a CDaviRC, but its count is not marked before it goes.
class CUnkEffectMesh {
public:
    virtual ~CUnkEffectMesh();

    void AddRef() { m_refs++; }
    int Drop() { return --m_refs; }
    void Release()
    {
        if (Drop() == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkModelNode {
    CUnkEffectMesh* Unk0x004f9860(); // maker_factory_methods.cpp

    DaviString m_name;                 // 0x00
    CDaviRCPtr<CUnkEffectMesh> m_node; // 0x04
};

CUnkModelNode Unk0x004f96a0(void* p_state, const DaviString& p_name);
DaviString Unk0x004e9130(void* p_unk);
void Unk0x004e9200(CDaviGameState* p_node, bool p_children);

// The effect can name a part of the node; without a name the whole node counts.
// FUNCTION: KNIGHTRIDER 0x004eb710
void CUnkSceneCollector::Unk0x004eb710(CUnkSceneGroup* p_node)
{
    DaviString name = Unk0x004e9130(p_node);
    if (name.Length() != 0) {
        CUnkModelNode model = Unk0x004f96a0(p_node, name);
        CUnkSceneGroup* part = reinterpret_cast<CUnkSceneGroup*>(model.Unk0x004f9860());
        if (part) {
            Unk0x004eb3d0(part);
            Unk0x004eb570(part);
            Unk0x004e9200(reinterpret_cast<CDaviGameState*>(part), false);
        }
    }
    else {
        Unk0x004eb3d0(p_node);
        Unk0x004eb570(p_node);
    }
}

extern CUnk0x004ddfc0* g_unk0x0065b624; // small_calls.cpp

static __forceinline CUnk0x004ddfc0* Texts()
{
    if (!g_unk0x0065b624) {
        g_unk0x0065b624 = new CUnk0x004ddfc0;
    }
    return g_unk0x0065b624;
}

class CUnkCallee0x00488630 {
public:
    bool Unk0x00488630(const DaviString* p_unk);
};

struct CUnkWarningState {
    char m_unk0x00[0x11];
    bool m_first;  // 0x11: at 0xa5 of the car
    bool m_second; // 0x12
};

struct CUnkWarnedCar {
    char m_unk0x00[0x94];
    CUnkWarningState m_warning; // 0x94
};

struct CUnkWarnedDriver {
    char m_unk0x00[0x3ac];
    CUnkWarnedCar* m_car; // 0x3ac
};

struct CUnkWarningSource {
    char m_unk0x00[0x08];
    CUnkWarnedDriver* m_driver; // 0x08
};

class CUnkWarningLabel {
public:
    void Unk0x0040b390(const CUnkWarningSource* p_source);
    __forceinline void Show(int p_id)
    {
        CUnk0x004ddfc0* texts = Texts();
        CUnkCallee0x00488630* label = m_label;
        label->Unk0x00488630(&texts->Unk0x004de250(p_id));
    }

    char m_unk0x00[0x0c];
    CUnkCallee0x00488630* m_label; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x0040b390
void CUnkWarningLabel::Unk0x0040b390(const CUnkWarningSource* p_source)
{
    CUnkWarningState* state = &p_source->m_driver->m_car->m_warning;
    if (state->m_first) {
        Show(0x4e7);
    }
    else if (state->m_second) {
        Show(0x4e8);
    }
}

