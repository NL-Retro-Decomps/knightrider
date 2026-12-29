// Starting a race again, and making an effect object from a file. The names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CDaviIniFile;
struct CUnkGaugeEvent;
class CUnkHeld : public CDaviRC {};

class CUnkGaugeSaver {
public:
    void Unk0x00415b40(const CUnkGaugeEvent* p_event); // timed_steps_and_sound_calls.cpp
};

class CUnkRacers {
public:
    void Unk0x00415660(); // leaf_methods_eight.cpp
};

class CUnkHornButton {
public:
    void Unk0x00415a40(int p_unk); // timed_steps_and_sound_calls.cpp
};

class CLeaf0x00415af0 {
public:
    void Unk0x00415af0(); // leaf_getters_50.cpp
};

class CDaviObjectNoCopy {
public:
    virtual ~CDaviObjectNoCopy(); // deleting_destructors.cpp
};

class CUnkCallee0x004be8a0 {
public:
    void Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held); // small_methods2.cpp
};

class CDaviGameLevel {
public:
    virtual ~CDaviGameLevel();
};

class CRaceGameLevel : public CDaviGameLevel {
public:
    char m_unk0x04[0xa8 - 4];
    int m_unk0xa8; // 0xa8
};

// GLOBAL: KNIGHTRIDER 0x00632f58
// ??_R0?AVCRaceGameLevel@@@8

// GLOBAL: KNIGHTRIDER 0x00632f38
// ??_R0?AVCDaviGameLevel@@@8

class CUnkRace {
public:
    void Unk0x00415490(const CUnkGaugeEvent* p_event);

    char m_unk0x00[0x2c];
    CDaviGameLevel* m_level; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x00415490
void CUnkRace::Unk0x00415490(const CUnkGaugeEvent* p_event)
{
    reinterpret_cast<CUnkGaugeSaver*>(this)->Unk0x00415b40(p_event);
    reinterpret_cast<CUnkRacers*>(this)->Unk0x00415660();
    reinterpret_cast<CUnkHornButton*>(this)->Unk0x00415a40(reinterpret_cast<int>(p_event));
    reinterpret_cast<CLeaf0x00415af0*>(this)->Unk0x00415af0();
    reinterpret_cast<CDaviObjectNoCopy*>(this)->CDaviObjectNoCopy::~CDaviObjectNoCopy();
    dynamic_cast<CRaceGameLevel*>(m_level)->m_unk0xa8 = 1;
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(0, CDaviRCPtr<CUnkHeld>(0));
}

class CUnk0x004bdeb0 {
public:
    void* Unk0x004bdeb0(int p_unk); // small_methods.cpp
};

class CUnkEffectObject {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16(void* p_state, CDaviIniFile* p_file);
    virtual bool V17();

    void Unk0x004f43f0(void* p_state, CDaviIniFile* p_file, int p_a, int p_unk); // maker_factory_methods.cpp

    char m_unk0x04[0x08 - 0x04];
    bool m_tenth; // 0x08
};

class CAppGameObjectDedicated {
public:
    void Unk0x004b7b40(bool p_value); // small_defaults.cpp
};

void Unk0x004e9570(void* p_state, CDaviIniFile* p_file); // sound_settings.cpp

extern int g_unk0x0065bc38; // counts the objects made

// Every tenth object gets a flag.
// FUNCTION: KNIGHTRIDER 0x004f4de0
CUnkEffectObject* Unk0x004f4de0(
    int p_number, void* p_state, CDaviIniFile* p_file, int p_a, CUnk0x004bdeb0* p_type, int p_unk)
{
    Unk0x004e9570(p_state, p_file);
    CUnkEffectObject* object = reinterpret_cast<CUnkEffectObject*>(p_type->Unk0x004bdeb0(p_number));
    object->Unk0x004f43f0(p_state, p_file, p_a, p_unk);
    object->V16(p_state, p_file);
    reinterpret_cast<CAppGameObjectDedicated*>(object)->Unk0x004b7b40(object->V17());
    object->m_tenth = ++g_unk0x0065bc38 % 10 == 0;
    return object;
}
