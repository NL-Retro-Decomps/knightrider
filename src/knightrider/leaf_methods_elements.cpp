// Small methods and a constructor of a horn, an overlay text, a vehicle and others. The class names that are not the
// game's RTTI names, and all member names, are ours.

#include "davi_string.h"

class CDaviSoundProperty {
public:
    CDaviSoundProperty();
    virtual ~CDaviSoundProperty();

    char m_unk0x04[0x10];
};

class CAudibleVehicleHorn : public CDaviSoundProperty {
public:
    CAudibleVehicleHorn();
    virtual ~CAudibleVehicleHorn();

    int m_sound; // 0x14
    bool m_on;   // 0x18
};

// FUNCTION: KNIGHTRIDER 0x004fed60
CAudibleVehicleHorn::CAudibleVehicleHorn() : m_sound(-1), m_on(false)
{
}

class CUnk0x00552a30 {
public:
    void Unk0x00552a30(int p_unk);
};

class DaviMenuTextPart {
public:
    void Unk0x004a4190(void* p_unk);
};

class CDGOOverlayElementAnimableText {
public:
    void Unk0x00552800(int p_unk);

    char m_unk0x00[0xe8];
    char m_text; // 0xe8
};

// FUNCTION: KNIGHTRIDER 0x00552800
void CDGOOverlayElementAnimableText::Unk0x00552800(int p_unk)
{
    reinterpret_cast<CUnk0x00552a30*>(this)->Unk0x00552a30(p_unk);
    reinterpret_cast<DaviMenuTextPart*>(&m_text)->Unk0x004a4190(reinterpret_cast<void*>(p_unk));
}

class CUnk0x0050a630 {
public:
    void Unk0x0050a630(int p_unk);
};

class CUnk0x00509940 {
public:
    void Unk0x00509940();
};

class CPlayerVehicle {
public:
    void Unk0x00509950(int p_unk);

    char m_unk0x00[0x316];
    bool m_unk0x316; // 0x316
};

// FUNCTION: KNIGHTRIDER 0x00509950
void CPlayerVehicle::Unk0x00509950(int p_unk)
{
    reinterpret_cast<CUnk0x0050a630*>(this)->Unk0x0050a630(p_unk);
    if (m_unk0x316) {
        reinterpret_cast<CUnk0x00509940*>(this)->Unk0x00509940();
    }
}

class CUnkSwitched {
public:
    virtual void V0();
    virtual void Unk0x04();
    virtual void Unk0x08();

    void Unk0x0050a800(bool p_on);

    char m_unk0x04[8];
    bool m_on; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x0050a800
void CUnkSwitched::Unk0x0050a800(bool p_on)
{
    if (p_on != m_on) {
        m_on = p_on;
        if (p_on) {
            Unk0x04();
        }
        else {
            Unk0x08();
        }
    }
}

class CLeaf0x00485c40 {
public:
    int Unk0x00485c40();

    int m_unk0x00[2];
    int* m_unk0x08;
};

// GLOBAL: KNIGHTRIDER 0x00659448
int g_unk0x00659448;
// GLOBAL: KNIGHTRIDER 0x00659444
int* g_unk0x00659444;

struct CUnkRowHolder {
    char m_unk0x00[0x0c];
    CLeaf0x00485c40 m_row; // 0x0c
};

struct CUnkOwnerData {
    char m_unk0x00[0x60];
    CUnkRowHolder* m_unk0x60;
};

struct CUnkOwner {
    char m_unk0x00[0x0c];
    CUnkOwnerData* m_data; // 0x0c
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0041de40
void Unk0x0041de40(CUnkOwner* p_owner)
{
    CLeaf0x00485c40* row = &p_owner->m_data->m_unk0x60->m_row;
    int* found = reinterpret_cast<int*>(row->Unk0x00485c40());
    g_unk0x00659448 = reinterpret_cast<int>(found);
    g_unk0x00659444 = reinterpret_cast<int*>(found[2]);
}
#pragma auto_inline(on)

class CLeaf0x004cc090 {
public:
    int Unk0x004cc090();
};

class CLeaf0x004cc0a0 {
public:
    int Unk0x004cc0a0();
};

// FUNCTION: KNIGHTRIDER 0x0051e140
int Unk0x0051e140(void* p_object, int p_value)
{
    int first = reinterpret_cast<CLeaf0x004cc090*>(p_object)->Unk0x004cc090();
    int second = reinterpret_cast<CLeaf0x004cc0a0*>(p_object)->Unk0x004cc0a0();
    return p_value == first ? second : first;
}

// FUNCTION: KNIGHTRIDER 0x004ebfd0
DaviString Unk0x004ebfd0(int p_value)
{
    return DaviString::Format("BoltMaterial%d", p_value);
}

class CUnk0x0050d500Body {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual bool Unk0x78();
};

struct CUnk0x0050d500Controls {
    int m_unk0x00[2];
    CUnk0x0050d500Body* m_body; // 0x08
};

class CUnk0x0050d500 {
public:
    bool Unk0x0050d500(void* p_unused);

    char m_unk0x00[0xdc];
    CUnk0x0050d500Controls* m_controls; // 0xdc
};

// FUNCTION: KNIGHTRIDER 0x0050d500
bool CUnk0x0050d500::Unk0x0050d500(void* p_unused)
{
    if (m_controls) {
        return m_controls->m_body->Unk0x78();
    }
    return false;
}

struct RaceMenuResult;

class CUnk0x00547230 {
public:
    void Unk0x0053e670(RaceMenuResult* p_result);
};

class CFormOptionsBase {
public:
    void Unk0x0054bd80(int* p_result);
};

// FUNCTION: KNIGHTRIDER 0x0054bd80
void CFormOptionsBase::Unk0x0054bd80(int* p_result)
{
    reinterpret_cast<CUnk0x00547230*>(this)->Unk0x0053e670(reinterpret_cast<RaceMenuResult*>(p_result));
    if (*p_result == 1) {
        *p_result = 2;
    }
}

// Lists of listeners that are told something after the cursor of the owner is read again.
class CUnkListener {
public:
    virtual void V00();
    virtual void V04(CUnkOwner* p_owner);
    virtual void V08(CUnkOwner* p_owner);
    virtual void V0c(CUnkOwner* p_owner);
    virtual void V10(CUnkOwner* p_owner, int p_unk);
};

struct CUnkListenerEntry {
    CUnkListener* m_listener;
    int m_unk0x04;
};

class CUnkListeners {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08(CUnkOwner* p_owner);

    void Unk0x0041de80(CUnkOwner* p_owner);
    void Unk0x0041df00(CUnkOwner* p_owner);
    void Unk0x0041df40(CUnkOwner* p_owner, int p_unk);

    char m_unk0x04[0x0c - 4];
    CUnkListenerEntry* m_first; // 0x0c
    int m_firstCount;           // 0x10
    char m_unk0x14[0x24 - 0x14];
    CUnkListenerEntry* m_second; // 0x24
    int m_secondCount;           // 0x28
};

// FUNCTION: KNIGHTRIDER 0x0041de80
void CUnkListeners::Unk0x0041de80(CUnkOwner* p_owner)
{
    Unk0x0041de40(p_owner);
    for (int i = 0; i < m_firstCount; i++) {
        m_first[i].m_listener->V04(p_owner);
    }
    V08(p_owner);
}

// FUNCTION: KNIGHTRIDER 0x0041df00
void CUnkListeners::Unk0x0041df00(CUnkOwner* p_owner)
{
    Unk0x0041de40(p_owner);
    for (int i = 0; i < m_firstCount; i++) {
        m_first[i].m_listener->V0c(p_owner);
    }
}

// FUNCTION: KNIGHTRIDER 0x0041df40
void CUnkListeners::Unk0x0041df40(CUnkOwner* p_owner, int p_unk)
{
    Unk0x0041de40(p_owner);
    for (int i = 0; i < m_secondCount; i++) {
        m_second[i].m_listener->V10(p_owner, p_unk);
    }
}
