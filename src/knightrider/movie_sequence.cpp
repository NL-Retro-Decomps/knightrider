// The running of a camera sequence over one frame. CDaviGameObjectType, CMovieCameraTriggerType, CPlayerVehicle
// and CKittVehicle are the game's names (from its RTTI); names with Unk in them and the member names are ours.

#include "davi_rc.h"

class CDaviGameObjectType {
public:
    virtual ~CDaviGameObjectType();
};

class CUnk0x00420450 {
public:
    void Unk0x00420450(void* p_position);
};

class CMovieCameraTriggerType : public CDaviGameObjectType {
public:
    char m_unk0x04[0x54];
    CUnk0x00420450* m_director; // 0x58
    char m_unk0x5c[0x64 - 0x5c];
    bool m_collected; // 0x64
    int m_unk0x68;
    // 0x6c: goes down at the end of every effect, but up only at the start of one with a game speed below 1 (0x00431ee0), so
    // in the original it can become -1.
    int m_slowEffects;
};

class CPlayerVehicle {
public:
    virtual ~CPlayerVehicle();
};

class CKittVehicle : public CPlayerVehicle {
public:
    char m_unk0x04[0x45c - 4];
    bool m_unk0x45c;
};

struct CUnkTriggerNode;

struct CUnkFrame {
    int m_unk0x00;
    float m_time; // 0x04
};

// Matched in other files.
class CMovieCameraTrigger {
public:
    void Unk0x004317f0(CUnkTriggerNode* p_node);
};

class CUnk0x00431ab0 {
public:
    void* Unk0x00431ab0();
};

struct CArg8_3c8;

class CLeaf0x004321e0 {
public:
    float Unk0x004321e0(CArg8_3c8* p_unk);
};

class CUnk0x004d2870 {
public:
    void Unk0x004d29f0(const char* p_name, int p_unk);
};

extern CUnk0x004d2870* g_unk0x0065b5f4;
extern const float g_unk0x0060e420;

// GLOBAL: KNIGHTRIDER 0x00633238
// ??_R0?AVCDaviGameObjectType@@@8

// GLOBAL: KNIGHTRIDER 0x006358d0
// ??_R0?AVCMovieCameraTriggerType@@@8

// CMovieCameraTrigger of movie_camera_trigger.cpp: 0x00432100 is slot 1 of its vtable (0x0060f794).
class CUnkMovieSequence {
public:
    void Unk0x00432100(CUnkFrame* p_frame);
    void Unk0x00432220(CUnkFrame* p_frame);
    void Unk0x004321f0(CUnkFrame* p_frame, float p_rate);

    float Rate(CUnkFrame* p_frame)
    {
        return reinterpret_cast<CLeaf0x004321e0*>(this)->Unk0x004321e0(reinterpret_cast<CArg8_3c8*>(p_frame));
    }

    char m_unk0x00[0x6c];
    CDaviGameObjectType* m_type; // 0x6c
    char m_unk0x70[0xa4 - 0x70];
    bool m_unk0xa4;
    char m_unk0xa5[0xf4 - 0xa5];
    float m_length; // 0xf4
    char m_unk0xf8[4];
    float m_elapsed; // 0xfc
    bool m_running;  // 0x100
    float m_unk0x104;
    bool m_unk0x108;
    float m_unk0x10c;
    char m_unk0x110[0x128 - 0x110];
    CPlayerVehicle* m_vehicle; // 0x128
};

#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x00420450
void CUnk0x00420450::Unk0x00420450(void* p_position)
{
}

class CUnkGauge {
public:
    void Unk0x004de390(float p_value);
};

// FUNCTION: KNIGHTRIDER 0x004321f0
void CUnkMovieSequence::Unk0x004321f0(CUnkFrame* p_frame, float p_rate)
{
    char* scene = reinterpret_cast<char**>(p_frame)[2];
    float rate = *reinterpret_cast<float*>(scene + 0x3c8);
    reinterpret_cast<CUnkGauge*>(scene + 0x3b4)->Unk0x004de390(rate * p_rate);
}

// STUB: KNIGHTRIDER 0x00432100
void CUnkMovieSequence::Unk0x00432100(CUnkFrame* p_frame)
{
    CMovieCameraTriggerType* type = dynamic_cast<CMovieCameraTriggerType*>(m_type);
    if (m_unk0xa4 && !type->m_collected) {
        reinterpret_cast<CMovieCameraTrigger*>(type)->Unk0x004317f0(reinterpret_cast<CUnkTriggerNode*>(p_frame));
        type->m_collected = true;
    }
    if (m_running) {
        if (m_unk0x108) {
            m_unk0x10c = Rate(p_frame);
            Unk0x004321f0(p_frame, m_unk0x104);
            m_unk0x108 = false;
        }
        m_elapsed = p_frame->m_time + m_elapsed;
        CKittVehicle* kitt = dynamic_cast<CKittVehicle*>(m_vehicle);
        if (m_elapsed > m_length || kitt->m_unk0x45c) {
            Unk0x00432220(p_frame);
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x00432220
void CUnkMovieSequence::Unk0x00432220(CUnkFrame* p_frame)
{
    if (m_running) {
        CDaviGameObjectType* ownType = m_type;
        CMovieCameraTriggerType* type = dynamic_cast<CMovieCameraTriggerType*>(ownType);
        CUnk0x00420450* director = type->m_director;
        director->Unk0x00420450(reinterpret_cast<CUnk0x00431ab0*>(type)->Unk0x00431ab0());
        Unk0x004321f0(p_frame, g_unk0x0060e420 / Rate(p_frame));
        m_running = false;
        m_elapsed = 0;
        int effects = type->m_slowEffects - 1;
        if (effects == 0) {
            // STRING: KNIGHTRIDER 0x006359ac
            g_unk0x0065b5f4->Unk0x004d29f0("MUSIC", type->m_unk0x68);
        }
        type->m_slowEffects = effects;
    }
}
