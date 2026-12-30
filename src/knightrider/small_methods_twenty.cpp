// Small functions picked from the build report: truly unwritten, 16 to 200 bytes,
// at most two calls, every direct callee already matched. Class, function and member names
// are ours, marked guessed where the program does not give them.

#include "davi_array.h"
#include "davi_string.h"

#include <string.h>

extern const float g_unk0x0060e420; // 1.0
extern const float g_unk0x0060f514;
extern const float g_unk0x00614928;
extern const float g_unk0x0061492c;

float Unk0x004cbad0(float p_value, float p_low, float p_high);

// name guessed
class CRaceSoundManager {
public:
    void Unk0x004e7fe0();

    int m_unk0x04; // 0x04
    int m_unk0x08; // 0x08
    char m_unk0x0c[0x10];
    int m_unk0x1c; // 0x1c
    int m_unk0x20; // 0x20
};

// FUNCTION: KNIGHTRIDER 0x004e7fe0
void CRaceSoundManager::Unk0x004e7fe0()
{
    int first = m_unk0x04;
    m_unk0x08 = 0;
    int second = m_unk0x1c;
    m_unk0x20 = 0;
}

// name guessed: a pair returned in registers, an int in ecx and a float on the FPU stack.
struct CUnkIntFloat {
    CUnkIntFloat(int p_first, float p_second) : m_unk0x00(p_first), m_unk0x04(p_second) {}

    int m_unk0x00;
    float m_unk0x04;
};

// name guessed
class CFormMissionInfo {
public:
    CUnkIntFloat Unk0x005465d0();

    char m_unk0x00[0x28c];
    int m_unk0x28c; // 0x28c
};

// FUNCTION: KNIGHTRIDER 0x005465d0
CUnkIntFloat CFormMissionInfo::Unk0x005465d0()
{
    return CUnkIntFloat(m_unk0x28c, g_unk0x0060f514);
}

// name guessed
struct CUnkBrakingData {
    char m_unk0x00[0x14];
    float m_unk0x14;    // 0x14
    char m_unk0x18[0x30];
    float m_unk0x48[4]; // 0x48
};

// name guessed
class CDefaultBrakingStrategy {
public:
    void Unk0x005028d0(float p_unk);

    char m_unk0x00[0x08];
    CUnkBrakingData* m_data; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x005028d0
void CDefaultBrakingStrategy::Unk0x005028d0(float p_unk)
{
    float value = m_data->m_unk0x14;
    if (value < 0.0f) {
        value = 0.0f;
    }
    else if (value > g_unk0x0060e420) {
        value = g_unk0x0060e420;
    }
    char* out = (char*)m_data + 0x48;
    for (int i = 0; i < 4; i++, out += 4) {
        *reinterpret_cast<float*>(out) = Unk0x004cbad0(value, g_unk0x00614928, g_unk0x0061492c);
    }
}

// name guessed
class CLeaf0x005499e0 {
public:
    void Unk0x005499e0();
};

// The class name CMCMessageGameState is the game's (from its RTTI).
class CMCMessageGameState {
public:
    void Unk0x005327b0();
    void Unk0x00540420();

    char m_unk0x00[0x6c];
    CLeaf0x005499e0* m_unk0x6c; // 0x6c
};

// FUNCTION: KNIGHTRIDER 0x00540420
void CMCMessageGameState::Unk0x00540420()
{
    Unk0x005327b0();
    m_unk0x6c->Unk0x005499e0();
}

// name guessed
class CUnkLaunchPad {
public:
    bool Unk0x004f13f0();
};

// name guessed
struct CUnkLaunchPadData {
    char m_unk0x00[0x70];
    float m_unk0x70; // 0x70
    float m_unk0x74; // 0x74
};

// name guessed
class CEffectParticleLaunchPadParticle {
public:
    bool Unk0x004f1fb0();

    char m_unk0x00[0x88];
    CUnkLaunchPadData* m_pad; // 0x88
};

// FUNCTION: KNIGHTRIDER 0x004f1fb0
bool CEffectParticleLaunchPadParticle::Unk0x004f1fb0()
{
    if (m_pad->m_unk0x70 < m_pad->m_unk0x74) {
        return reinterpret_cast<CUnkLaunchPad*>(this)->Unk0x004f13f0();
    }
    return true;
}

// name guessed
class CDaviNiPolygon {
public:
    void Unk0x00602f30(unsigned short p_value, void* p_source, void* p_extra);

    int m_unk0x04;
    int m_unk0x08; // 0x08
    unsigned short m_unk0x0c; // 0x0c
    char m_unk0x0e[0x02];
};

// name guessed
struct CUnkPoolEntry12;
CUnkPoolEntry12* Unk0x00602d50(int p_count); // leaf_methods_one.cpp

// FUNCTION: KNIGHTRIDER 0x00602f30
void CDaviNiPolygon::Unk0x00602f30(unsigned short p_value, void* p_source, void* p_extra)
{
    m_unk0x0c = p_value;
    m_unk0x08 = reinterpret_cast<int>(Unk0x00602d50(p_value));
    memcpy((char*)this + 0x10, p_source, m_unk0x0c * 3 * sizeof(int));
    memcpy((char*)this + 0x10 + m_unk0x0c * 3 * sizeof(int), p_extra, sizeof(int) * 4);
}

// name guessed
struct CUnkStatics0x00492500 {
    static DaviString s_unk0x0065a910;
};

// name guessed
struct CUnkStatics0x0049c090 {
    static DaviString s_unk0x0065a914;
};

// name guessed
struct CUnkStatics0x00491270 {
    static DaviString s_unk0x0065aa98;
    static DaviString s_unk0x0065aa14;
    static DaviString s_unk0x0065a920;
    static DaviString s_unk0x0065a940;
};

// name guessed
class CDaviMenuControlButton {
public:
    DaviString* Unk0x004929c0(DaviString* p_out, int p_index);

    char m_unk0x00[0x3f8];
    char m_unk0x3f8; // flags, indexed by p_index
};

// FUNCTION: KNIGHTRIDER 0x004929c0
DaviString* CDaviMenuControlButton::Unk0x004929c0(DaviString* p_out, int p_index)
{
    if (((char*)this + 0x3f8)[p_index]) {
        return new (p_out) DaviString(CUnkStatics0x00492500::s_unk0x0065a910);
    }
    if (((char*)this + 0x248)[p_index]) {
        return new (p_out) DaviString(CUnkStatics0x00491270::s_unk0x0065aa98);
    }
    if (((char*)this + 0x174)[p_index]) {
        if (((char*)this + 0x114)[p_index]) {
            return new (p_out) DaviString(CUnkStatics0x00491270::s_unk0x0065aa14);
        }
        return new (p_out) DaviString(CUnkStatics0x00491270::s_unk0x0065a920);
    }
    return new (p_out) DaviString(CUnkStatics0x00491270::s_unk0x0065a940);
}

// name guessed
class CDaviMenuControlProgressItem {
public:
    DaviString* Unk0x0049c9b0(DaviString* p_out, int p_index);

    char m_unk0x00[0x248];
    char m_unk0x248; // flags, indexed by p_index
};

// FUNCTION: KNIGHTRIDER 0x0049c9b0
DaviString* CDaviMenuControlProgressItem::Unk0x0049c9b0(DaviString* p_out, int p_index)
{
    if (((char*)this + 0x114)[p_index] && ((char*)this + 0x248)[p_index]) {
        return new (p_out) DaviString(CUnkStatics0x0049c090::s_unk0x0065a914);
    }
    if (((char*)this + 0x174)[p_index]) {
        if (((char*)this + 0x114)[p_index]) {
            return new (p_out) DaviString(CUnkStatics0x00491270::s_unk0x0065aa14);
        }
        return new (p_out) DaviString(CUnkStatics0x00491270::s_unk0x0065a920);
    }
    return new (p_out) DaviString(CUnkStatics0x00491270::s_unk0x0065a940);
}

// name guessed
struct CUnkDedicatedTarget {
    char m_unk0x00[0x08];
    void* m_unk0x08; // 0x08
};

// The pointer read in two steps, as the tests of the original need.
struct CUnkDedicatedRef {
    CUnkDedicatedTarget* m_proxy;

    void* Object() const { return m_proxy->m_unk0x08; }
    void* Get() const { return !m_proxy ? 0 : Object(); }
};

class CUnkAskingVehicle {
public:
    bool Unk0x004b9d20(); // level_node_and_log_methods.cpp
};

// name guessed
class CAppGameObjectDedicated {
public:
    bool Unk0x00529e80();

    char m_unk0x00[0x44];
    void* m_unk0x44; // 0x44
    char m_unk0x48[0xac];
    CUnkDedicatedRef m_unk0xf4; // 0xf4
    CUnkDedicatedRef m_unk0xf8; // 0xf8
    CUnkDedicatedRef m_unk0xfc; // 0xfc
    CUnkDedicatedRef m_unk0x100; // 0x100
    char m_unk0x104[0x11e - 0x104];
    bool m_unk0x11e; // 0x11e
    char m_unk0x11f[0x15];
    void* m_unk0x134; // 0x134
};

// FUNCTION: KNIGHTRIDER 0x00529e80
bool CAppGameObjectDedicated::Unk0x00529e80()
{
    if (m_unk0x11e && m_unk0x134) {
        return true;
    }
    if (m_unk0xf4.Get() && *reinterpret_cast<bool*>((char*)m_unk0x44 + 0xd)) {
        return true;
    }
    if (m_unk0xf8.Get() && *reinterpret_cast<bool*>((char*)m_unk0x44 + 0xd)) {
        return true;
    }
    if (m_unk0xfc.Get()) {
        return true;
    }
    if (m_unk0x100.Get()
        && (*reinterpret_cast<bool*>((char*)m_unk0x100.Object() + 0xd2)
            || *reinterpret_cast<bool*>((char*)m_unk0x44 + 0xd))) {
        return true;
    }
    return reinterpret_cast<CUnkAskingVehicle*>(this)->Unk0x004b9d20();
}
