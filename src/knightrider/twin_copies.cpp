// Further copies of functions that other files already hold: the compiler wrote the same code more than
// once. All names are ours unless noted; the class names of the classes with a virtual table are the game's.

#include <stddef.h>

#include "davi_rc.h"
#include "davi_string.h"

#pragma auto_inline(off)

// GLOBAL: KNIGHTRIDER 0x0065a878
int g_unk0x0065a878;

// GLOBAL: KNIGHTRIDER 0x0065a87c
int g_unk0x0065a87c;

// GLOBAL: KNIGHTRIDER 0x0065a880
int g_unk0x0065a880;

// FUNCTION: KNIGHTRIDER 0x0048fbb0
void Unk0x0048fbb0()
{
    ::operator delete((void*)g_unk0x0065a878);
    g_unk0x0065a880 = 0;
    g_unk0x0065a87c = 0;
    g_unk0x0065a878 = 0;
}

// A set of 128 bits.
struct CUnkBits128 {
    CUnkBits128()
    {
        m_bits[3] = 0;
        m_bits[2] = 0;
        m_bits[1] = 0;
        m_bits[0] = 0;
    }
    ~CUnkBits128() {}
    void Set(unsigned int p_bit) { m_bits[p_bit >> 5] |= 1u << (p_bit & 31); }

    unsigned int m_bits[4]; // 0x00
};

// GLOBAL: KNIGHTRIDER 0x00638381
bool g_unk0x00638381 = true;

// GLOBAL: KNIGHTRIDER 0x0065a858
// ?s_first@?1??FirstBits@@YAAAUCUnkBits128@@XZ@4U2@A

// GLOBAL: KNIGHTRIDER 0x0065a874
// ??_B?1??FirstBits@@YAAAUCUnkBits128@@XZ@51

inline CUnkBits128& FirstBits()
{
    static CUnkBits128 s_first;
    return s_first;
}

// The last set of the row above, or else one with its first eight bits, filled when it is first asked for.
// FUNCTION: KNIGHTRIDER 0x0048fbd0
CUnkBits128& Unk0x0048fbd0()
{
    if (g_unk0x0065a87c == 0) {
        CUnkBits128& s_first = FirstBits();
        if (g_unk0x00638381) {
            g_unk0x00638381 = false;
            for (int i = 0; i < 8; i++) {
                s_first.Set(i);
            }
        }
        return s_first;
    }
    return reinterpret_cast<CUnkBits128*>(g_unk0x0065a878)[g_unk0x0065a87c - 1];
}

// GLOBAL: KNIGHTRIDER 0x0065ab08
int g_unk0x0065ab08;

// GLOBAL: KNIGHTRIDER 0x0065ab0c
int g_unk0x0065ab0c;

// GLOBAL: KNIGHTRIDER 0x0065ab10
int g_unk0x0065ab10;

// FUNCTION: KNIGHTRIDER 0x004ab090
void Unk0x004ab090()
{
    ::operator delete((void*)g_unk0x0065ab08);
    g_unk0x0065ab10 = 0;
    g_unk0x0065ab0c = 0;
    g_unk0x0065ab08 = 0;
}

// GLOBAL: KNIGHTRIDER 0x0065bc18
int g_unk0x0065bc18;

// GLOBAL: KNIGHTRIDER 0x0065bc1c
int g_unk0x0065bc1c;

// GLOBAL: KNIGHTRIDER 0x0065bc20
int g_unk0x0065bc20;

// FUNCTION: KNIGHTRIDER 0x004e6df0
void Unk0x004e6df0()
{
    ::operator delete((void*)g_unk0x0065bc18);
    g_unk0x0065bc20 = 0;
    g_unk0x0065bc1c = 0;
    g_unk0x0065bc18 = 0;
}

// GLOBAL: KNIGHTRIDER 0x0065bd20
int g_unk0x0065bd20;

// GLOBAL: KNIGHTRIDER 0x0065bd24
int g_unk0x0065bd24;

// GLOBAL: KNIGHTRIDER 0x0065bd28
int g_unk0x0065bd28;

// FUNCTION: KNIGHTRIDER 0x0051b540
void Unk0x0051b540()
{
    ::operator delete((void*)g_unk0x0065bd20);
    g_unk0x0065bd28 = 0;
    g_unk0x0065bd24 = 0;
    g_unk0x0065bd20 = 0;
}

// GLOBAL: KNIGHTRIDER 0x0065bd08
int g_unk0x0065bd08;

// GLOBAL: KNIGHTRIDER 0x0065bd0c
int g_unk0x0065bd0c;

// GLOBAL: KNIGHTRIDER 0x0065bd10
int g_unk0x0065bd10;

// FUNCTION: KNIGHTRIDER 0x0051b560
void Unk0x0051b560()
{
    ::operator delete((void*)g_unk0x0065bd08);
    g_unk0x0065bd10 = 0;
    g_unk0x0065bd0c = 0;
    g_unk0x0065bd08 = 0;
}

// VTABLE: KNIGHTRIDER 0x00612d9c
class CDaviGameLevelVizMgr : public CDaviRC {
public:
    CDaviGameLevelVizMgr(const DaviString& p_name, bool p_unk);
    virtual ~CDaviGameLevelVizMgr();

    DaviString m_unk0x08;
};

// FUNCTION: KNIGHTRIDER 0x004b6be0
CDaviGameLevelVizMgr::~CDaviGameLevelVizMgr()
{
}

int __cdecl Unk0x00559ef2(int p_value);

// FUNCTION: KNIGHTRIDER 0x004de5c0
int __stdcall Unk0x004de5c0(int p_value)
{
    return Unk0x00559ef2(p_value);
}

bool Unk0x00432d80();
bool Unk0x0054d990();

// FUNCTION: KNIGHTRIDER 0x00432d60
bool Unk0x00432d60()
{
    if (Unk0x00432d80()) {
        return 1;
    }
    return Unk0x0054d990();
}

class CUnkIpionMember {
public:
    CUnkIpionMember(); // 0x00441270
};

class CUnk0x004cc150 : public CUnkIpionMember {
public:
    CUnk0x004cc150();
};

// FUNCTION: KNIGHTRIDER 0x004cc150
CUnk0x004cc150::CUnk0x004cc150()
{
}

class CUnk0x004e5240Copy {
public:
    void Unk0x00500540(int p_unused);
    void Unk0x00500510();
};

// FUNCTION: KNIGHTRIDER 0x00500540
void CUnk0x004e5240Copy::Unk0x00500540(int p_unused)
{
    Unk0x00500510();
}

class CLeaf0x004229c0 {
public:
    unsigned char Unk0x004229c0();
};

class CUnk0x0043a7d0 { // name guessed
public:
    unsigned char Unk0x0043a7d0();
};

// FUNCTION: KNIGHTRIDER 0x0043a7d0
unsigned char CUnk0x0043a7d0::Unk0x0043a7d0()
{
    return reinterpret_cast<CLeaf0x004229c0*>(this)->Unk0x004229c0() | 8;
}

class CUnk0x0056f730 { // name guessed
public:
    void Unk0x0056f730();
};

class CUnk0x004081e0 { // name guessed
public:
    void Unk0x004081e0(int p_unused, int p_value);

    char m_unk0x00[0x10];
    CUnk0x0056f730* m_unk0x10;
};

// FUNCTION: KNIGHTRIDER 0x004081e0
void CUnk0x004081e0::Unk0x004081e0(int p_unused, int p_value)
{
    if (p_value == 1) {
        m_unk0x10->Unk0x0056f730();
    }
}

extern const float g_unk0x00613b5c;

class CUnk0x0054a4d0 { // name guessed
public:
    void Unk0x0054a4d0(int p_value);
    void Unk0x0054a4f0(int p_value);

    void Start(int p_state, const float& p_target)
    {
        m_unk0x308 = p_state;
        m_unk0x2f4 = p_target;
        m_unk0x2fc = 1.0f;
        m_unk0x2f8 = g_unk0x00613b5c;
        m_unk0x300 = true;
    }

    char m_unk0x00[0x2e8];
    float m_unk0x2e8;
    float m_unk0x2ec;
    char m_unk0x2f0[4];
    float m_unk0x2f4;
    float m_unk0x2f8;
    float m_unk0x2fc;
    bool m_unk0x300;
    char m_unk0x301[7];
    int m_unk0x308;
};

// FUNCTION: KNIGHTRIDER 0x0054a4f0
void CUnk0x0054a4d0::Unk0x0054a4f0(int p_value)
{
    Start(2, m_unk0x2e8);
}

// FUNCTION: KNIGHTRIDER 0x0054a4d0
void CUnk0x0054a4d0::Unk0x0054a4d0(int p_value)
{
    if (!m_unk0x300) {
        Unk0x0054a4f0(p_value);
    }
}

class CUnk0x0054a530 { // name guessed
public:
    void Unk0x0054a530(int p_value);
    void Unk0x0054a590(int p_value);

    void Start(int p_state, const float& p_target)
    {
        m_unk0x308 = p_state;
        m_unk0x2f4 = p_target;
        m_unk0x2fc = 1.0f;
        m_unk0x2f8 = g_unk0x00613b5c;
        m_unk0x300 = true;
    }

    char m_unk0x00[0x2e8];
    float m_unk0x2e8;
    float m_unk0x2ec;
    char m_unk0x2f0[4];
    float m_unk0x2f4;
    float m_unk0x2f8;
    float m_unk0x2fc;
    bool m_unk0x300;
    char m_unk0x301[7];
    int m_unk0x308;
};

// FUNCTION: KNIGHTRIDER 0x0054a590
void CUnk0x0054a530::Unk0x0054a590(int p_value)
{
    Start(3, m_unk0x2ec);
}

// FUNCTION: KNIGHTRIDER 0x0054a530
void CUnk0x0054a530::Unk0x0054a530(int p_value)
{
    if (!m_unk0x300) {
        Unk0x0054a590(p_value);
    }
}

class CUnk0x0054a5d0 { // name guessed
public:
    void Unk0x0054a5d0(int p_value);
    void Unk0x0054a5f0(int p_value);

    char m_unk0x00[0x300];
    bool m_unk0x300;
};

// FUNCTION: KNIGHTRIDER 0x0054a5d0
void CUnk0x0054a5d0::Unk0x0054a5d0(int p_value)
{
    if (!m_unk0x300) {
        Unk0x0054a5f0(p_value);
    }
}

class CUnk0x00532020 { // name guessed
public:
    void Unk0x00532020(const DaviString& p_value);

    char m_unk0x00[0x14];
    DaviString m_unk0x14; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x00532020
void CUnk0x00532020::Unk0x00532020(const DaviString& p_value)
{
    if (p_value != m_unk0x14) {
        m_unk0x14 = p_value;
    }
}

class CUnk0x005315d0 { // name guessed
public:
    void Unk0x005315d0(const DaviString& p_value);

    char m_unk0x00[0xc4];
    DaviString m_unk0xc4; // 0xc4
};

// FUNCTION: KNIGHTRIDER 0x005315d0
void CUnk0x005315d0::Unk0x005315d0(const DaviString& p_value)
{
    if (p_value != m_unk0xc4) {
        m_unk0xc4 = p_value;
    }
}

class CUnk0x00502af0 { // name guessed
public:
    CUnk0x00502af0();

    char m_unk0x00[0x1c];
};

// GLOBAL: KNIGHTRIDER 0x0065bcc8
CUnk0x00502af0* g_unk0x0065bcc8;

// FUNCTION: KNIGHTRIDER 0x0050a600
CUnk0x00502af0* Unk0x0050a600()
{
    if (!g_unk0x0065bcc8) {
        g_unk0x0065bcc8 = new CUnk0x00502af0;
    }
    return g_unk0x0065bcc8;
}

// The engine's own, so only declared to be called.
class NiExtraData {
public:
    NiExtraData(); // 0x005796a0
    virtual ~NiExtraData();

    char m_unk0x04[0x10];
};

// VTABLE: KNIGHTRIDER 0x00612e38
class CDaviGameObjectNiNodeExtraData : public NiExtraData {
public:
    CDaviGameObjectNiNodeExtraData(int p_value);
    virtual ~CDaviGameObjectNiNodeExtraData();

    int m_value;
};

// FUNCTION: KNIGHTRIDER 0x004b79c0
CDaviGameObjectNiNodeExtraData::CDaviGameObjectNiNodeExtraData(int p_value) : m_value(p_value)
{
}

// The engine's own, so only declared to be called.
class CUnkMarkerNode {
public:
    CUnkMarkerNode(); // 0x00580770
    virtual ~CUnkMarkerNode();

    char m_unk0x04[0x10c];
};

// VTABLE: KNIGHTRIDER 0x00613e34
class NiParticleSystemNode : public CUnkMarkerNode {
public:
    NiParticleSystemNode(int p_value);
    virtual ~NiParticleSystemNode();

    int m_value;
};

// FUNCTION: KNIGHTRIDER 0x004e3290
NiParticleSystemNode::NiParticleSystemNode(int p_value) : m_value(p_value)
{
}

// VTABLE: KNIGHTRIDER 0x006166ec
class CScore : public CDaviRC {
public:
    CScore();

    DaviString m_unk0x08; // 0x08
    int m_unk0x0c;
};

// FUNCTION: KNIGHTRIDER 0x00531670
CScore::CScore() : m_unk0x08("player"), m_unk0x0c(0)
{
}

struct CUnkBodyState {
    char m_unk0x00[0x2e];
    unsigned short m_unk0x2e;
};

struct CUnkBodyHolder {
    char m_unk0x00[0xe8];
    CUnkBodyState* m_state; // 0xe8
};

struct CUnkResetTarget {
    char m_unk0x00[0x38];
    bool m_unk0x38;
};

class CUnkResetUser {
public:
    void Unk0x00501310(bool p_unk);

    char m_unk0x00[0x6c];
    CUnkResetTarget* m_target; // 0x6c
    char m_unk0x70[0xc4 - 0x70];
    CUnkBodyHolder* m_body; // 0xc4
};

// FUNCTION: KNIGHTRIDER 0x00501310
void CUnkResetUser::Unk0x00501310(bool p_unk)
{
    m_body->m_state->m_unk0x2e = 0xffff;
    m_target->m_unk0x38 = true;
    if (p_unk) {
        reinterpret_cast<CUnk0x004e5240Copy*>(m_target)->Unk0x00500510();
    }
}

struct CUnkChunkDescription {
    bool m_unk0x00;
    bool m_unk0x01;
};

// STUB: KNIGHTRIDER 0x004ad780
class CUnkChunkViz {
public:
    CUnkChunkViz(bool p_unk);
    virtual ~CUnkChunkViz();

    char m_unk0x04[0xc0 - 0x04];
};

// VTABLE: KNIGHTRIDER 0x00612aa0
class CDaviRaceChunkVizMgr : public CDaviGameLevelVizMgr {
public:
    CDaviRaceChunkVizMgr(const CUnkChunkDescription* p_description);
    virtual ~CDaviRaceChunkVizMgr()
    {
        delete m_unk0x14;
        m_unk0x14 = 0;
    }

    char m_unk0x0c[8];
    CUnkChunkViz* m_unk0x14;
    bool m_unk0x18;
    DaviString m_unk0x1c;
};

// FUNCTION: KNIGHTRIDER 0x004b04c0
CDaviRaceChunkVizMgr::CDaviRaceChunkVizMgr(const CUnkChunkDescription* p_description)
    : CDaviGameLevelVizMgr("CRaceChunkVizMgr", p_description->m_unk0x01), m_unk0x18(true), m_unk0x1c("")
{
    m_unk0x14 = new CUnkChunkViz(p_description->m_unk0x00);
}

// SYNTHETIC: KNIGHTRIDER 0x004b0540
// CDaviRaceChunkVizMgr::`scalar deleting destructor'
