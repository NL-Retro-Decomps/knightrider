// The constructor of CDaviGameObjectSkidMark, and its table. The class name is the game's (from its RTTI), the others are ours.

#include "davi_game_object_skidmark.h"
#include "davi_string.h"

extern const float g_unk0x00614940; // float_constants.cpp: 0.025
struct CUnkTriple3;
extern CUnkTriple3 g_unk0x0065ce60; // small_vectors.cpp: zero

// The node that a mark hangs from.
class CUnkMarkerNode {
public:
    CUnkMarkerNode(); // 0x00580770, not written yet

    char m_unk0x00[0x110];
};

class CUnkNamedParticles {
public:
    void Unk0x0058c460(const char* p_name); // the engine's: gives the node its name
};

class CDaviGameState;

class CDaviGameObjectSPOSimWait {
public:
    void Unk0x004b7820(CDaviGameState* p_node, int p_unk); // object_node_setting.cpp
};

class CUnkMarkParent {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4c();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5c();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6c();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7c();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8c();
    virtual void V90(); virtual void V94(); virtual void V98();
    virtual void Attach(void* p_child, bool p_first); // vtable+0x9c

    char m_unk0x04[0x50 - 0x04];
    CUnkMarkPlace m_place; // 0x50
};

// FUNCTION: KNIGHTRIDER 0x00500880
CDaviGameObjectSkidMark::CDaviGameObjectSkidMark(
    const DaviString& p_name, CTriStrip* p_strip, int p_place, CUnkKeyedStore* p_type)
    : CDaviGameObject(const_cast<DaviString*>(&p_name), p_type), m_unk0xcc(0), m_unk0xd0(g_unk0x00613b5c),
      m_unk0xe0(g_unk0x00614940), m_unk0xf0(-1.0f), m_unk0xf4(-1.0f), m_unk0xf8(false),
      m_unk0xfc(reinterpret_cast<const CUnkMarkPlace&>(g_unk0x0065ce60))
{
    m_strip = reinterpret_cast<CUnkCountedSkidMark*>(p_strip);
    m_node = reinterpret_cast<CUnkCountedSkidMark*>(new CUnkMarkerNode);
    reinterpret_cast<CUnkNamedParticles*>(m_node.m_object)->Unk0x0058c460(p_name.Text());
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(this)->Unk0x004b7820(
        reinterpret_cast<CDaviGameState*>(m_node.m_object), 1);
    Unk0x004b9740(m_node.m_object, true);
    reinterpret_cast<CUnkMarkParent*>(m_node.m_object)->Attach(m_strip.m_object, true);
    reinterpret_cast<CUnkMarkParent*>(m_node.m_object)->m_place = *reinterpret_cast<const CUnkMarkPlace*>(p_place);
}
