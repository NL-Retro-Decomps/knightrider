// Twenty small functions picked from the build report: truly unwritten, 16 to 200 bytes,
// at most two calls, every direct callee already matched. Class, function and member names
// are ours, marked guessed where the program does not give them.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#include <math.h>
#include <string.h>

extern const float g_unk0x0060e3cc; // 0.0
extern const float g_unk0x0060e420; // 1.0
extern const float g_unk0x0060f514;
extern const float g_unk0x00614928;
extern const float g_unk0x0061492c;
// GLOBAL: KNIGHTRIDER 0x0060f71c
const float g_unk0x0060f71c = 0.01f;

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
struct CAidedSteeringTarget {
    char m_unk0x00[0x08];
    float m_unk0x08; // 0x08
    char m_unk0x0c[0x28];
    float m_unk0x34; // 0x34
};

// name guessed
class CAidedSteeringStrategy {
public:
    void Unk0x004fb940(int p_unk);

    char m_unk0x00[0x08];
    CAidedSteeringTarget* m_target; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x004fb940
void CAidedSteeringStrategy::Unk0x004fb940(int p_unk)
{
    CAidedSteeringTarget* target = m_target;
    float value = fabsf(target->m_unk0x08);
    target->m_unk0x34 = Unk0x004cbad0(value, g_unk0x00614928, g_unk0x0061492c);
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
struct CUnkVehicleBody {
    char m_unk0x00[0xc4];
    void* m_body; // 0xc4
};

// name guessed
struct CUnkVehicleState {
    char m_unk0x00[0x08];
    CUnkVehicleBody* m_body; // 0x08
};

// name guessed
class CUnk0x005ff1e0 {
public:
    void Unk0x005ff1e0(int p_unk);
    char m_unk0x00[0x16c];
    bool m_unk0x16c; // 0x16c
};

// name guessed
class CVehicleCoronaAdapter {
public:
    void Unk0x0050c230();
    void Unk0x0050c260();

    char m_unk0x00[0x1c];
    CUnkVehicleState* m_state; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x0050c230
void CVehicleCoronaAdapter::Unk0x0050c230()
{
    reinterpret_cast<CUnk0x005ff1e0*>(m_state->m_body->m_body)->Unk0x005ff1e0(2);
    reinterpret_cast<CUnk0x005ff1e0*>(m_state->m_body->m_body)->m_unk0x16c = true;
}

// FUNCTION: KNIGHTRIDER 0x0050c260
void CVehicleCoronaAdapter::Unk0x0050c260()
{
    reinterpret_cast<CUnk0x005ff1e0*>(m_state->m_body->m_body)->m_unk0x16c = false;
    reinterpret_cast<CUnk0x005ff1e0*>(m_state->m_body->m_body)->Unk0x005ff1e0(0);
}

// name guessed
class CUnkHeld {
public:
    void AddRef() { m_refs++; }
    void Release();

    int m_unk0x00;
    int m_refs; // 0x04
};

// name guessed
class CUnkCallee0x004be8a0 {
public:
    void Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held);
};

// name guessed
class CRaceMenuStateWindow {
public:
    void Unk0x0051d790(int p_unk);

    char m_unk0x00[0x14];
    bool m_unk0x14; // 0x14
    char m_unk0x15[0x17];
    void* m_state; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x0051d790
void CRaceMenuStateWindow::Unk0x0051d790(int p_unk)
{
    if (!*reinterpret_cast<bool*>((char*)m_state + 0x175)) {
        reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(5, 0);
        m_unk0x14 = true;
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
class CUnkFormSound {
public:
    void Unk0x004d3680(int p_value);
};

// name guessed
struct CUnkHornBank {
    char m_unk0x00[0x1c];
    CUnkFormSound** m_sounds; // 0x1c
};

extern CUnkHornBank* g_unk0x0065b5f4;

// name guessed
class CAudibleVehicleEngineOnFire {
public:
    void Unk0x004feb90(int p_value);

    char m_unk0x00[0x14];
    DaviArray<int> m_sounds; // 0x14
    int m_index;             // 0x20
    char m_unk0x24[0x04];
    bool m_active; // 0x28
};

// FUNCTION: KNIGHTRIDER 0x004feb90
void CAudibleVehicleEngineOnFire::Unk0x004feb90(int p_value)
{
    if (m_active && m_index != -1) {
        CUnkFormSound** sounds = g_unk0x0065b5f4->m_sounds;
        sounds[m_sounds[m_index * 3]]->Unk0x004d3680(1);
    }
}

// name guessed
struct CUnkFadeTarget {
    char m_unk0x00[0x18];
    void* m_data; // 0x18
    char m_unk0x1c; // 0x1c
};

// name guessed
class CAppCameraPropertyStaticFadeOut {
public:
    void Unk0x00438f40(int p_unk);

    char m_unk0x00[0x10];
    CUnkFadeTarget* m_target; // 0x10
    float m_value;            // 0x14
};

// FUNCTION: KNIGHTRIDER 0x00438f40
void CAppCameraPropertyStaticFadeOut::Unk0x00438f40(int p_unk)
{
    char* data = (char*)m_target->m_data;
    data += 0xc;
    for (int i = 0; i < 4; i++, data += 0x10) {
        *reinterpret_cast<float*>(data) = m_value < 0.0f ? 0.0f : m_value;
    }
    m_target->m_unk0x1c |= 2;
}

// name guessed
struct CUnkLaunchPad {
    char m_unk0x00[0x70];
    float m_unk0x70; // 0x70
    float m_unk0x74; // 0x74
};

// name guessed
class CUnkPlayer {
public:
    bool Unk0x004b8520() const;
};

// name guessed
class CEffectParticleLaunchPadParticle {
public:
    bool Unk0x004f1fb0();
    bool Unk0x004f13f0();

    char m_unk0x00[0x74];
    float m_unk0x74; // 0x74
    char m_unk0x78[0x04];
    CUnkPlayer* m_unk0x7c; // 0x7c
    char m_unk0x80[0x08];
    CUnkLaunchPad* m_pad; // 0x88
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004f13f0
bool CEffectParticleLaunchPadParticle::Unk0x004f13f0()
{
    float value = m_unk0x74;
    if (value >= g_unk0x0060f71c) {
        return false;
    }
    if (!m_unk0x7c) {
        return true;
    }
    return m_unk0x7c->Unk0x004b8520() ? true : false;
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x004f1fb0
bool CEffectParticleLaunchPadParticle::Unk0x004f1fb0()
{
    if (m_pad->m_unk0x70 < m_pad->m_unk0x74) {
        return Unk0x004f13f0();
    }
    return true;
}

// name guessed
class CVehicleControllerStrategy {
public:
    void Unk0x0050c030(float p_value);

    char m_unk0x00[0x14];
    float m_unk0x14;   // 0x14
    char m_unk0x18[0x30];
    float m_unk0x48[4]; // 0x48
};

// FUNCTION: KNIGHTRIDER 0x0050c030
void CVehicleControllerStrategy::Unk0x0050c030(float p_value)
{
    m_unk0x14 = p_value;
    float value = m_unk0x14;
    float* out = m_unk0x48;
    for (int i = 0; i < 4; i++, out++) {
        *out = Unk0x004cbad0(value, g_unk0x00614928, g_unk0x0061492c);
    }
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
int Unk0x00602d50(unsigned short p_value);

// FUNCTION: KNIGHTRIDER 0x00602f30
void CDaviNiPolygon::Unk0x00602f30(unsigned short p_value, void* p_source, void* p_extra)
{
    m_unk0x0c = p_value;
    m_unk0x08 = Unk0x00602d50(p_value);
    memcpy((char*)this + 0x10, p_source, m_unk0x0c * 3 * sizeof(int));
    memcpy((char*)this + 0x10 + m_unk0x0c * 3 * sizeof(int), p_extra, sizeof(int) * 4);
}

#include "davi_string.h"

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

// name guessed
class CAppGameObjectDedicated {
public:
    bool Unk0x00529e80();
    bool Unk0x004b9d20();

    char m_unk0x00[0x44];
    void* m_unk0x44; // 0x44
    char m_unk0x48[0xac];
    void* m_unk0xf4; // 0xf4
    void* m_unk0xf8; // 0xf8
    void* m_unk0xfc; // 0xfc
    void* m_unk0x100; // 0x100
    char m_unk0x104[0xb4];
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
    CUnkDedicatedTarget* target = reinterpret_cast<CUnkDedicatedTarget*>(m_unk0xf4);
    if (target && target->m_unk0x08 && !*reinterpret_cast<bool*>((char*)m_unk0x44 + 0xd)) {
        return Unk0x004b9d20();
    }
    target = reinterpret_cast<CUnkDedicatedTarget*>(m_unk0xf8);
    if (target && target->m_unk0x08 && !*reinterpret_cast<bool*>((char*)m_unk0x44 + 0xd)) {
        return Unk0x004b9d20();
    }
    target = reinterpret_cast<CUnkDedicatedTarget*>(m_unk0xfc);
    if (target && target->m_unk0x08) {
        return Unk0x004b9d20();
    }
    target = reinterpret_cast<CUnkDedicatedTarget*>(m_unk0x100);
    if (target && target->m_unk0x08 && !*reinterpret_cast<bool*>((char*)target->m_unk0x08 + 0xd2)
        && !*reinterpret_cast<bool*>((char*)m_unk0x44 + 0xd)) {
        return Unk0x004b9d20();
    }
    return true;
}
