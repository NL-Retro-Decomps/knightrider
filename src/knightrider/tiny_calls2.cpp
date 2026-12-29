// Small functions that pass on to other functions, second batch. All names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#include <stddef.h>

struct IniSection;

class CUnk0x004b80d0 {
public:
    void Unk0x004b80d0(IniSection* p_section, void* p_unk);
};

class CUnkFormSound {
public:
    void Unk0x004d3680(int p_unk);
};

class CUnk0x004c7610 {
public:
    void Unk0x004c7610(int p_unk1, int p_unk2);
};

class CUnk0x004c62a0 {
public:
    int Unk0x004c62a0();
};

class CUnk0x004c6270 {
public:
    void Unk0x004c6270();
};

class CDaviInputManager {
public:
    int Unk0x004c7160(unsigned short p_unk1, unsigned short p_unk2);
    bool Unk0x004c71a0(unsigned short p_unk1, unsigned short p_unk2);
    bool Unk0x004c71c0(unsigned short p_unk1, unsigned short p_unk2);
};

struct CUnkSoundBank;
CUnkSoundBank* Unk0x004d6cc0();

class CUnk0x004d7400 {
public:
    void Unk0x004d7400(int p_unk);
};

class CUnkSwitchable {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual void Unk0x5c();
    virtual void Unk0x60();
    virtual void Unk0x64();
    virtual void Unk0x68();
    virtual void Unk0x6c();
    virtual void Unk0x70();
    virtual void Unk0x74();
    virtual void Unk0x78();
    virtual void Unk0x7c();
    virtual void Unk0x80();
    virtual void Unk0x84();
    virtual void Unk0x88();
    virtual void Unk0x8c();
    virtual void Unk0x90();
    virtual void Unk0x94(int p_on);
    virtual void Unk0x98(bool p_on);

    void Unk0x00492d10(bool p_keep);
    bool Unk0x0049b820(int p_a, int p_b, int p_c);

    char m_unk0x04[0x3fa - 0x04];
    bool m_on; // 0x3fa
};

// FUNCTION: KNIGHTRIDER 0x00492d10
void CUnkSwitchable::Unk0x00492d10(bool p_keep)
{
    if (!p_keep && m_on) {
        Unk0x98(false);
    }
}

// FUNCTION: KNIGHTRIDER 0x0049b820
bool CUnkSwitchable::Unk0x0049b820(int p_a, int p_b, int p_c)
{
    Unk0x98(!m_on);
    Unk0x94(1);
    return false;
}

class CUnkNames494 {
public:
    DaviString Unk0x00496930(int p_index) const;

    char m_unk0x00[0x494];
    DaviString m_names[1]; // 0x494
};

// FUNCTION: KNIGHTRIDER 0x00496930
DaviString CUnkNames494::Unk0x00496930(int p_index) const
{
    return m_names[p_index];
}

class CUnkNames428 {
public:
    DaviString Unk0x004992a0(int p_index) const;

    char m_unk0x00[0x428];
    DaviString m_names[1]; // 0x428
};

// FUNCTION: KNIGHTRIDER 0x004992a0
DaviString CUnkNames428::Unk0x004992a0(int p_index) const
{
    return m_names[p_index];
}

class CUnkNames2c {
public:
    DaviString Unk0x004a7c90(int p_index) const;

    char m_unk0x00[0x2c];
    DaviString m_names[1]; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x004a7c90
DaviString CUnkNames2c::Unk0x004a7c90(int p_index) const
{
    return m_names[p_index];
}

class CUnkRenamed {
public:
    void Unk0x004a5110(const DaviString& p_name);

    char m_unk0x00[0x48];
    DaviString m_name; // 0x48
    char m_unk0x4c[0x51 - 0x4c];
    bool m_changed; // 0x51
};

// FUNCTION: KNIGHTRIDER 0x004a5110
void CUnkRenamed::Unk0x004a5110(const DaviString& p_name)
{
    if (m_name != p_name) {
        m_name = p_name;
        m_changed = true;
    }
}

// FUNCTION: KNIGHTRIDER 0x004a88a0
void Unk0x004a88a0(const DaviString* p_first, const DaviString* p_last, DaviString* p_to)
{
    for (; p_first != p_last; ++p_first, ++p_to) {
        *p_to = *p_first;
    }
}

class CUnkAsked {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual bool Unk0x14(char p_value);

    void Unk0x004a8960(char p_value);

    char m_unk0x04[0x2c - 0x04];
    char m_before; // 0x2c
    char m_now;    // 0x2d
};

// FUNCTION: KNIGHTRIDER 0x004a8960
void CUnkAsked::Unk0x004a8960(char p_value)
{
    if (Unk0x14(p_value)) {
        m_before = m_now;
        m_now = p_value;
    }
}

class CUnkNumberedName {
public:
    DaviString Unk0x004a9970() const;

    char m_unk0x00[0x18];
    int m_number; // 0x18
};

// FUNCTION: KNIGHTRIDER 0x004a9970
DaviString CUnkNumberedName::Unk0x004a9970() const
{
    return DaviString::Format("BatchMgr%d", m_number);
}

struct CUnkFlagWord16 {
    char m_unk0x00[0x14];
    unsigned char m_flags; // 0x14
    bool m_set;            // 0x15
};

class CUnkCountedWord {
public:
    virtual void Destroy(int p_free);

    int m_refCount; // 0x04
    char m_unk0x08[0x14 - 0x08];
    unsigned char m_flags; // 0x14
};

// Drops the count without the mark that CDaviRC leaves.
struct CUnkWordRef {
    ~CUnkWordRef()
    {
        if (m_object && --m_object->m_refCount == 0) {
            m_object->Destroy(1);
        }
    }

    CUnkCountedWord* m_object;
};

// FUNCTION: KNIGHTRIDER 0x004b07e0
void __stdcall Unk0x004b07e0(CUnkWordRef p_object, const CUnkFlagWord16* p_source)
{
    if (p_source->m_set) {
        p_object.m_object->m_flags |= 1;
    }
}

// VTABLE: KNIGHTRIDER 0x0060e860
// class CUnkMade0x004b0e60

class CUnkMade0x004b0e60 : public CDaviRC {
public:
    CUnkMade0x004b0e60() : m_id(-1), m_on(false) {}

    int m_id;  // 0x08
    bool m_on; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x004b0e60
CUnkMade0x004b0e60* Unk0x004b0e60()
{
    return new CUnkMade0x004b0e60;
}

struct CUnkSource {
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Read(void* p_to, int p_size);
};

struct CUnkTwelve {
    int m_a[3];
};

// FUNCTION: KNIGHTRIDER 0x004b3ff0
void Unk0x004b3ff0(CUnkSource* p_source, CUnkTwelve* p_to, int p_count)
{
    p_source->Read(p_to, p_count * sizeof(CUnkTwelve));
}

// FUNCTION: KNIGHTRIDER 0x004b40d0
void Unk0x004b40d0(CUnkSource* p_source, int* p_to, int p_count)
{
    p_source->Read(p_to, p_count * sizeof(int));
}

// FUNCTION: KNIGHTRIDER 0x004b40f0
void Unk0x004b40f0(CUnkSource* p_source, short* p_to, int p_count)
{
    p_source->Read(p_to, p_count * sizeof(short));
}

// FUNCTION: KNIGHTRIDER 0x004b4110
void Unk0x004b4110(CUnkSource* p_source, char* p_to, int p_count)
{
    p_source->Read(p_to, p_count);
}

struct CUnkPiece {
    char m_unk0x00[0x3c];
    int m_kind; // 0x3c
    char m_unk0x40[0x98 - 0x40];
    void* m_owner; // 0x98
};

struct CUnkPieceFull {
    char m_unk0x00[0x38];
    int m_state; // 0x38
    int m_kind;  // 0x3c
    char m_unk0x40[0x98 - 0x40];
    void* m_owner; // 0x98
};

class CUnkPieceSink {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24(void* p_piece);
    virtual void Unk0x28(void* p_piece);
    virtual void Unk0x2c(void* p_piece);

    void Unk0x004b6d90(CUnkPiece* p_piece);
    void Unk0x004b6db0(CUnkPieceFull* p_piece);
};

// FUNCTION: KNIGHTRIDER 0x004b6d90
void CUnkPieceSink::Unk0x004b6d90(CUnkPiece* p_piece)
{
    if (p_piece->m_owner && p_piece->m_kind == 1) {
        Unk0x24(p_piece);
    }
}

// FUNCTION: KNIGHTRIDER 0x004b6db0
void CUnkPieceSink::Unk0x004b6db0(CUnkPieceFull* p_piece)
{
    if (p_piece->m_owner && p_piece->m_kind) {
        Unk0x2c(p_piece);
    }
    p_piece->m_state = 0;
}

struct CUnkPlace {
    char m_unk0x00[0x64];
    CUnkPieceSink* m_sink; // 0x64
};

class CUnkPlacedPiece {
public:
    void Unk0x004b77f0();

    char m_unk0x00[0x34];
    CUnkPlace* m_place;    // 0x34
    CUnkPieceSink* m_sink; // 0x38
    int m_kind;            // 0x3c
    char m_unk0x40[0x98 - 0x40];
    void* m_owner; // 0x98
};

// FUNCTION: KNIGHTRIDER 0x004b77f0
void CUnkPlacedPiece::Unk0x004b77f0()
{
    if (m_place) {
        CUnkPieceSink* sink = m_place->m_sink;
        if (sink) {
            m_sink = sink;
            if (m_owner && m_kind) {
                sink->Unk0x28(this);
            }
        }
    }
}

class CUnkReadThenDone {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();

    void Unk0x004b8340(IniSection* p_section, void* p_unk);

    int m_unk0x04;
    CUnk0x004b80d0* m_settings; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x004b8340
void CUnkReadThenDone::Unk0x004b8340(IniSection* p_section, void* p_unk)
{
    m_settings->Unk0x004b80d0(p_section, p_unk);
    Unk0x0c();
}

class CUnkStartable {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
};

class CUnkCloner {
public:
    virtual void Unk0x00();
    virtual CUnkStartable* Unk0x04(int p_kind);

    CUnkStartable* Unk0x004b84d0();

    int m_unk0x04;
    int m_kind; // 0x08
};

// Does not match yet: an effective match only.
// FUNCTION: KNIGHTRIDER 0x004b84d0
CUnkStartable* CUnkCloner::Unk0x004b84d0()
{
    CUnkStartable* made = Unk0x04(m_kind);
    made->Unk0x0c();
    return made;
}

class CUnkAttached;

class CUnkAttachTarget {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18(CUnkAttached* p_attached, int p_kind);
};

class CUnkAttached {
public:
    void Unk0x004b9710(CUnkAttachTarget* p_target, int p_kind);
};

// FUNCTION: KNIGHTRIDER 0x004b9710
void CUnkAttached::Unk0x004b9710(CUnkAttachTarget* p_target, int p_kind)
{
    p_target->Unk0x18(this, p_kind);
}

struct CUnkLampPart {
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08(bool p_on);

    bool m_on; // 0x04
};

struct CUnkLampPair {
    CUnkLampPart* m_part;
    int m_unk0x04[2];
};

class CUnkLamps {
public:
    void Unk0x004ba890(bool p_on);

    char m_unk0x00[0x36];
    bool m_on; // 0x36
    char m_unk0x37[0x3c - 0x37];
    CUnkLampPair m_lamps[2]; // 0x3c
};

// FUNCTION: KNIGHTRIDER 0x004ba890
void CUnkLamps::Unk0x004ba890(bool p_on)
{
    m_on = p_on;
    for (int i = 0; i < 2; i++) {
        CUnkLampPart* part = m_lamps[i].m_part;
        if (part) {
            part->m_on = p_on;
            part->Unk0x08(p_on);
        }
    }
}

struct CUnkListener {
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20(void* p_event);
    virtual void Unk0x24(void* p_event);
    virtual void Unk0x28(void* p_event);
};

struct CUnkListening {
    char m_unk0x00[0x30];
    CUnkListener* m_listener; // 0x30
};

// FUNCTION: KNIGHTRIDER 0x004bbec0
int Unk0x004bbec0(void* p_event, const CUnkListening* p_listening)
{
    if (p_listening->m_listener) {
        p_listening->m_listener->Unk0x20(p_event);
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x004bbee0
int Unk0x004bbee0(void* p_event, const CUnkListening* p_listening)
{
    int unheard = 1;
    if (p_listening->m_listener) {
        p_listening->m_listener->Unk0x24(p_event);
        unheard = 0;
    }
    return unheard;
}

// FUNCTION: KNIGHTRIDER 0x004bbf00
int Unk0x004bbf00(void* p_event, const CUnkListening* p_listening)
{
    int unheard = 1;
    if (p_listening->m_listener) {
        p_listening->m_listener->Unk0x28(p_event);
        unheard = 0;
    }
    return unheard;
}

struct CUnkVoice {
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30(int p_value);
    virtual void Unk0x34();
    virtual void Unk0x38(int p_a, int p_b);
    virtual void Unk0x3c(int p_value);
};

struct CUnkVoiceBank {
    char m_unk0x00[0x1c];
    CUnkVoice** m_voices; // 0x1c
    char m_unk0x20[0x38 - 0x20];
    bool m_open; // 0x38

    CUnkVoice* Voice(int p_index) const { return m_voices[p_index]; }
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4;

inline CUnkVoiceBank* Unk0x0065b5f4Voices()
{
    return reinterpret_cast<CUnkVoiceBank*>(g_unk0x0065b5f4);
}

class CUnkVoiceUser {
public:
    void Unk0x004c0430(int p_unused);
    void Unk0x004c0460(int p_value);
    void Unk0x004c0490(int p_value);
    void Unk0x004c04c0(int p_a, int p_b);

    char m_unk0x00[0x08];
    bool m_loaded; // 0x08
    bool m_unk0x09;
    bool m_playing; // 0x0a
    bool m_beeping; // 0x0b
    int m_unk0x0c;
    int m_voice; // 0x10
};

// Does not match yet: the order in which the bank and the voice are loaded.
// FUNCTION: KNIGHTRIDER 0x004c0430
void CUnkVoiceUser::Unk0x004c0430(int p_unused)
{
    if (m_loaded && m_beeping) {
        reinterpret_cast<CUnkFormSound*>(Unk0x0065b5f4Voices()->Voice(m_voice))->Unk0x004d3680(1);
    }
}

// Does not match yet: the order in which the bank and the voice are loaded.
// FUNCTION: KNIGHTRIDER 0x004c0460
void CUnkVoiceUser::Unk0x004c0460(int p_value)
{
    if (m_loaded && m_playing) {
        Unk0x0065b5f4Voices()->Voice(m_voice)->Unk0x30(p_value);
    }
}

// Does not match yet: the order in which the bank and the voice are loaded.
// FUNCTION: KNIGHTRIDER 0x004c0490
void CUnkVoiceUser::Unk0x004c0490(int p_value)
{
    if (m_loaded && m_playing) {
        Unk0x0065b5f4Voices()->Voice(m_voice)->Unk0x3c(p_value);
    }
}

// Does not match yet: the order in which the bank and the voice are loaded.
// FUNCTION: KNIGHTRIDER 0x004c04c0
void CUnkVoiceUser::Unk0x004c04c0(int p_a, int p_b)
{
    if (m_loaded && m_playing) {
        Unk0x0065b5f4Voices()->Voice(m_voice)->Unk0x38(p_a, p_b);
    }
}

class CUnkVoiceHandle {
public:
    void Unk0x004d5ae0(int p_value);

    char m_unk0x00[0x18];
    int m_voice; // 0x18
};

// Does not match yet: the order in which the bank and the voice are loaded.
// FUNCTION: KNIGHTRIDER 0x004d5ae0
void CUnkVoiceHandle::Unk0x004d5ae0(int p_value)
{
    Unk0x0065b5f4Voices()->Voice(m_voice)->Unk0x30(p_value);
}

class CUnkTitled {
public:
    void Unk0x004c0830(DaviString p_title, int p_value);

    char m_unk0x00[0x4c];
    DaviString m_title; // 0x4c
    int m_unk0x50;
    int m_value; // 0x54
};

// FUNCTION: KNIGHTRIDER 0x004c0830
void CUnkTitled::Unk0x004c0830(DaviString p_title, int p_value)
{
    m_title = p_title;
    m_value = p_value;
}

class CUnkPairList {
public:
    void Unk0x004c6920(int p_a, int p_b);

    char m_unk0x00[0x1c];
    CUnk0x004c7610** m_items; // 0x1c
    int m_count;              // 0x20
};

// FUNCTION: KNIGHTRIDER 0x004c6920
void CUnkPairList::Unk0x004c6920(int p_a, int p_b)
{
    int count = m_count;
    for (int i = 0; i < count; i++) {
        m_items[i]->Unk0x004c7610(p_a, p_b);
    }
}

// FUNCTION: KNIGHTRIDER 0x004c71a0
bool CDaviInputManager::Unk0x004c71a0(unsigned short p_unk1, unsigned short p_unk2)
{
    return Unk0x004c7160(p_unk1, p_unk2) != -1;
}

struct CUnkAxis {
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual bool Unk0x10();
};

struct CUnkAxes {
    char m_unk0x00[0x10];
    CUnkAxis** m_axes; // 0x10
};

// FUNCTION: KNIGHTRIDER 0x004c71c0
bool CDaviInputManager::Unk0x004c71c0(unsigned short p_unk1, unsigned short p_unk2)
{
    int index = Unk0x004c7160(p_unk1, p_unk2);
    if (index == -1) {
        return false;
    }
    return reinterpret_cast<CUnkAxes*>(this)->m_axes[index]->Unk0x10();
}

// VTABLE: KNIGHTRIDER 0x006134a0
// class CUnkNamed0x004c77f0

class CUnkNamed0x004c77f0 : public CDaviRC {
public:
    CUnkNamed0x004c77f0();

    DaviString m_name; // 0x08
    int m_id;          // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x004c77f0
CUnkNamed0x004c77f0::CUnkNamed0x004c77f0() : m_name(""), m_id(-1)
{
}

struct CUnkComThing {
    virtual void __stdcall Unk0x00();
    virtual void __stdcall Unk0x04();
    virtual void __stdcall Unk0x08();
    virtual void __stdcall Unk0x0c();
    virtual void __stdcall Unk0x10();
    virtual void __stdcall Unk0x14();
    virtual void __stdcall Unk0x18();
    virtual void __stdcall Unk0x1c();
    virtual void __stdcall Unk0x20();
};

class CUnkComUser {
public:
    void Unk0x004c7ea0();

    char m_unk0x00[0x48];
    bool m_unused[4]; // 0x48
};

// FUNCTION: KNIGHTRIDER 0x004c7ea0
void CUnkComUser::Unk0x004c7ea0()
{
    if (*reinterpret_cast<int*>(m_unused)) {
        reinterpret_cast<CUnkComThing*>(reinterpret_cast<CUnk0x004c62a0*>(this)->Unk0x004c62a0())->Unk0x20();
    }
    reinterpret_cast<CUnk0x004c6270*>(this)->Unk0x004c6270();
}

class CUnkWorld {
public:
    CUnkWorld();

    DaviString m_name; // 0x00
    bool m_on;         // 0x04
    float m_far;       // 0x08
    int m_unk0x0c;
    int m_unk0x10;
    float m_gravity; // 0x14
    bool m_unk0x18;  // 0x18
};

// Does not match yet: an effective match only.
// FUNCTION: KNIGHTRIDER 0x004cb8b0
CUnkWorld::CUnkWorld() : m_name("<not read from INI>")
{
    m_far = 60.0f;
    m_on = true;
    m_unk0x0c = 0;
    m_unk0x10 = 0;
    m_gravity = -9.81f;
    m_unk0x18 = true;
}

typedef void (*CUnkHandler)(int p_index, void* p_owner);

class CUnkHandlers {
public:
    void Unk0x004cc750(int p_index);

    int m_unk0x00;
    CUnkHandler m_handlers[1]; // 0x04
};

// FUNCTION: KNIGHTRIDER 0x004cc750
void CUnkHandlers::Unk0x004cc750(int p_index)
{
    if (m_handlers[p_index]) {
        m_handlers[p_index](p_index, this);
    }
}

struct CUnkDevice {
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30(int p_value, int p_on);
    virtual float Unk0x34(int p_value);
};

class CUnkDeviceUser {
public:
    void Unk0x004cddd0(int p_value);
    void Unk0x004cddf0(int p_value);
    void Unk0x004cde10();

    char m_unk0x00[0xc4];
    CUnkDevice* m_device; // 0xc4
    char m_unk0xc8[0x120 - 0xc8];
    float m_level; // 0x120
};

// FUNCTION: KNIGHTRIDER 0x004cddd0
void CUnkDeviceUser::Unk0x004cddd0(int p_value)
{
    m_device->Unk0x30(p_value, 1);
}

// FUNCTION: KNIGHTRIDER 0x004cddf0
void CUnkDeviceUser::Unk0x004cddf0(int p_value)
{
    m_device->Unk0x30(p_value, 0);
}

// FUNCTION: KNIGHTRIDER 0x004cde10
void CUnkDeviceUser::Unk0x004cde10()
{
    m_level = m_device->Unk0x34(1);
}

class CUnkSpoken {
public:
    void Unk0x004d2fa0(int p_value);

    char m_unk0x00[0x38];
    bool m_on; // 0x38
};

// FUNCTION: KNIGHTRIDER 0x004d2fa0
void CUnkSpoken::Unk0x004d2fa0(int p_value)
{
    if (m_on) {
        reinterpret_cast<CUnk0x004d7400*>(Unk0x004d6cc0())->Unk0x004d7400(p_value);
    }
}

class CUnkPair0x004d35a0 {
public:
    virtual int Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08(int p_value);

    void Unk0x004d35a0();
};

// FUNCTION: KNIGHTRIDER 0x004d35a0
void CUnkPair0x004d35a0::Unk0x004d35a0()
{
    if (Unk0x0065b5f4Voices()->m_open) {
        Unk0x08(Unk0x00());
    }
}
