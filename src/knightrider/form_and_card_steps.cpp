// Steps of a few menu forms, two factories of forms and a state machine that works on a block of memory. The class
// names CFormDifficulty, CFormEnterName, CFormMissionCompleted, CFormMissionInfo, CFormOptionsGraphics,
// CFormTwoButtonRequesterType and CFormBackgroundType are the game's (from its RTTI); the other names, all members
// and all functions are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

#pragma auto_inline(off)

class CLeaf0x00533700 {
public:
    unsigned char Unk0x00533700(); // leaf_getters_50.cpp
};

class CUnk0x00533850 {
public:
    void Unk0x00533850();
    void Unk0x005338e0();
    void Unk0x00533a90();
    void Unk0x00533c40();
    void Unk0x00533c80();
    void Unk0x00533e70();
    void Unk0x00533eb0();
    void Unk0x00533fc0();
    void Unk0x00534000();
};

class CUnk0x00532ff0 {
public:
    void Unk0x00533ad0();
};

class CUnk0x005337f0 {
public:
    void Unk0x005337f0();
};

class CUnk0x005337d0 {
public:
    void Unk0x005337d0();
};

class CUnkCardJudge {
public:
    virtual void v00();
    virtual void v01();
    virtual bool Unk0x08(char* p_block);

    int m_unk0x04;
    int m_unk0x08; // 0x08
    int m_unk0x0c; // 0x0c
    int m_unk0x10; // 0x10
};

class CUnkCardDevice {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual char* Unk0x18(void* p_name, int p_unk0, int p_unk1);
    virtual void v07();
    virtual void v08();
    virtual bool Unk0x24();
    virtual void v10();
    virtual bool Unk0x2c();

    int m_unk0x04;
    int m_error; // 0x08
};

class CUnkCardSteps {
public:
    void Unk0x00533040();
    void Unk0x00533150();
    void Unk0x00533180();
    void Unk0x00533270();
    void Unk0x005332a0();
    void Unk0x00533f10();

    bool Flagged() { return reinterpret_cast<CLeaf0x00533700*>(this)->Unk0x00533700() != 0; }
    CUnk0x00533850* Steps() { return reinterpret_cast<CUnk0x00533850*>(this); }

    char m_unk0x00[0x28];
    bool m_done; // 0x28
    char m_unk0x29[3];
    int m_kind;             // 0x2c
    CUnkCardJudge* m_judge; // 0x30
    char* Open(void* p_name, int p_unk0, int p_unk1) { return m_device->Unk0x18(p_name, p_unk0, p_unk1); }
    char* Load(CUnkCardJudge* p_judge)
    {
        return Open(&p_judge->m_unk0x08, p_judge->m_unk0x0c, p_judge->m_unk0x10);
    }

    void* m_table;          // 0x34
    CUnkCardDevice* m_device; // 0x38
    char* m_block;            // 0x3c
};

// FUNCTION: KNIGHTRIDER 0x00533040
void CUnkCardSteps::Unk0x00533040()
{
    switch (m_kind) {
    case 0:
    case 1:
        Unk0x00533f10();
        break;
    case 2:
    case 3:
        reinterpret_cast<CUnk0x005337d0*>(this)->Unk0x005337d0();
        break;
    }
}

// FUNCTION: KNIGHTRIDER 0x00533150
void CUnkCardSteps::Unk0x00533150()
{
    if (!Flagged() && m_device->Unk0x2c()) {
        Steps()->Unk0x005338e0();
        return;
    }
    Steps()->Unk0x00533850();
}

// FUNCTION: KNIGHTRIDER 0x00533180
void CUnkCardSteps::Unk0x00533180()
{
    if (Flagged()) {
        delete m_block;
        m_block = 0;
        Steps()->Unk0x00534000();
    } else if (!m_judge->Unk0x08(m_block)) {
        delete m_block;
        m_block = 0;
        Steps()->Unk0x00534000();
    } else {
        delete m_block;
        m_block = 0;
        Steps()->Unk0x00533fc0();
    }
}

// FUNCTION: KNIGHTRIDER 0x00533270
void CUnkCardSteps::Unk0x00533270()
{
    if (m_device->Unk0x24()) {
        reinterpret_cast<CUnk0x005337f0*>(this)->Unk0x005337f0();
    } else if (!m_kind) {
        reinterpret_cast<CUnk0x00532ff0*>(this)->Unk0x00533ad0();
    } else {
        Steps()->Unk0x00533a90();
    }
}

// FUNCTION: KNIGHTRIDER 0x005332a0
void CUnkCardSteps::Unk0x005332a0()
{
    delete m_block;
    m_block = 0;
    if (Flagged()) {
        Steps()->Unk0x00533eb0();
    } else {
        Steps()->Unk0x00533e70();
    }
}

class CUnkHeld : public CDaviRC {};

class CUnkCallee0x004be8a0 {
public:
    void Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held); // game_state_tree.cpp
};

class CUnkDatabase {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void Unk0x44(int p_unk);
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void Unk0x5c();

    void Unk0x00532480(int p_unk); // flag_calls.cpp
};

// FUNCTION: KNIGHTRIDER 0x00532480
void CUnkDatabase::Unk0x00532480(int p_unk)
{
    Unk0x5c();
    reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(2, 0);
    Unk0x44(p_unk);
}

class CUnk0x004a6b10 {
public:
    int Unk0x004a6b10(); // trivial_methods.cpp
};

// FUNCTION: KNIGHTRIDER 0x00533f10
void CUnkCardSteps::Unk0x00533f10()
{
    m_done = false;
    m_block = Load(m_judge);
    if (!m_block) {
        if (m_device->m_error == -8) {
            if (m_kind == 1) {
                Steps()->Unk0x00533c40();
            } else {
                Steps()->Unk0x00533c80();
            }
        } else {
            Steps()->Unk0x00534000();
        }
    } else {
        static_cast<CUnkDatabase*>(m_table)->Unk0x00532480(0x197);
        reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(
            0x22, reinterpret_cast<CUnkHeld*>(reinterpret_cast<CUnk0x004a6b10*>(&m_table)->Unk0x004a6b10()));
    }
}

class CUnk0x0048d0d0 {
public:
    void Unk0x0048d0d0(int p_unk); // form_sound_texts.cpp
};

class CUnkShownList {
public:
    void Unk0x0053a5a0(int p_unk);
};

// STUB: KNIGHTRIDER 0x0053a5a0
void CUnkShownList::Unk0x0053a5a0(int p_unk)
{
}

struct CUnkDifficultyControls {
    char m_unk0x00[0x1b0];
    char m_first[0x30]; // 0x1b0
    char m_second[4];   // 0x1e0
};

class CFormDifficulty {
public:
    void Unk0x005425c0();

private:
    friend class CFormEnterName;
    bool Unk0x0053e320();

public:

    char m_unk0x00[0x28c];
    int m_choice; // 0x28c
    char m_unk0x290[0x2c4 - 0x290];
    CUnkDifficultyControls* m_controls; // 0x2c4
};

// FUNCTION: KNIGHTRIDER 0x005425c0
void CFormDifficulty::Unk0x005425c0()
{
    switch (m_choice) {
    case 2:
        reinterpret_cast<CUnk0x0048d0d0*>(m_controls->m_first)->Unk0x0048d0d0(0);
        break;
    case 0:
        reinterpret_cast<CUnkShownList*>(m_controls->m_second)->Unk0x0053a5a0(1);
        break;
    }
}

class CFormEnterName {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void Unk0xec(int p_unk);

    bool Unk0x00543150();

    char m_unk0x04[0x28c - 4];
    int m_choice; // 0x28c
};

// FUNCTION: KNIGHTRIDER 0x00543150
bool CFormEnterName::Unk0x00543150()
{
    bool done = false;
    switch (m_choice) {
    case 0:
    case 2:
        Unk0xec(0);
        done = reinterpret_cast<CFormDifficulty*>(this)->Unk0x0053e320();
        break;
    }
    return done;
}

class CUnkFormSlider {
public:
    void Unk0x0053b9f0(float p_value); // method_forwards2.cpp
    bool Unk0x0053ba40(int p_unk);
    void Unk0x0053b9e0();
    bool Unk0x0053ba00(int p_unk);
};

class CFormMissionCompleted {
public:
    void Unk0x005451c0();

    char m_unk0x00[0x28c];
    int m_choice; // 0x28c
    char m_unk0x290[0x2c8 - 0x290];
    CUnkFormSlider* m_music; // 0x2c8
};

// FUNCTION: KNIGHTRIDER 0x005451c0
void CFormMissionCompleted::Unk0x005451c0()
{
    if (m_choice >= 0 && m_choice <= 1) {
        if (!m_music->Unk0x0053ba40(0xf)) {
            m_music->Unk0x0053b9e0();
            m_music->Unk0x0053ba00(0xf);
        }
    }
}

class CUnkFormItem {
public:
    void Unk0x0049bdf0();
};

class CUnkButtonForm {
public:
    CUnkFormItem* Unk0x00545da0(int p_index);
};

class CFormMissionInfo {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual int Unk0x110();

    void Unk0x00546160();
    void Unk0x00546870();
    void Unk0x0053dfb0(float p_delay);

    char m_unk0x04[0x28c - 4];
    int m_choice; // 0x28c
    char m_unk0x290[0x2c8 - 0x290];
    CUnkFormSlider* m_music; // 0x2c8
};

// FUNCTION: KNIGHTRIDER 0x00546160
void CFormMissionInfo::Unk0x00546160()
{
    for (int i = 0; i < Unk0x110(); i++) {
        reinterpret_cast<CUnkButtonForm*>(this)->Unk0x00545da0(i)->Unk0x0049bdf0();
    }
}

class CUnkFade {
public:
    void Unk0x0053bbe0(float p_to, float p_time, float p_duration); // menu_sound_plays.cpp
};

struct CUnkMusicSettings {
    char m_unk0x00[0x174];
    int m_volume; // 0x174
};

struct CUnkFormClock {
    char m_unk0x00[0x54];
    float* m_time; // 0x54

    float Time() const { return *m_time; }
};

// FUNCTION: KNIGHTRIDER 0x0053dfb0
void CFormMissionInfo::Unk0x0053dfb0(float p_delay)
{
    m_music->Unk0x0053b9f0(0.0f);
    CUnkFormClock* clock = *reinterpret_cast<CUnkFormClock**>(reinterpret_cast<char*>(this) + 0x34);
    CUnkMusicSettings* settings = *reinterpret_cast<CUnkMusicSettings**>(reinterpret_cast<char*>(this) + 0x2c4);
    reinterpret_cast<CUnkFade*>(m_music)->Unk0x0053bbe0((float)settings->m_volume, clock->Time(), p_delay);
}

// FUNCTION: KNIGHTRIDER 0x00546870
void CFormMissionInfo::Unk0x00546870()
{
    switch (m_choice) {
    case 0:
    case 2:
        if (!m_music->Unk0x0053ba40(0xe)) {
            m_music->Unk0x0053b9e0();
            m_music->Unk0x0053ba00(0xe);
            Unk0x0053dfb0(2.5f);
        }
        break;
    case 1:
    case 3:
        if (!m_music->Unk0x0053ba40(0xf)) {
            m_music->Unk0x0053b9e0();
            m_music->Unk0x0053ba00(0xf);
            Unk0x0053dfb0(2.5f);
        }
        break;
    }
}

class CFormTwoButtonRequesterType;
class CFormBackgroundType;

class CFormTwoButtonRequester {
public:
    CFormTwoButtonRequester(int p_unk0, int p_unk1, int p_unk2); // form_windows.cpp

    char m_unk0x00[0x2d8];
};

class CFormBackground {
public:
    CFormBackground(int p_unk0, int p_unk1, int p_unk2); // form_windows.cpp

    char m_unk0x00[0x2d0];
};

class CFormTwoButtonRequesterType {
public:
    CFormTwoButtonRequester* Unk0x0053f2a0(int p_unk);

    int Kind() const { return m_unk0x4c; }

    char m_unk0x00[0x4c];
    int m_unk0x4c; // 0x4c
};

// FUNCTION: KNIGHTRIDER 0x0053f2a0
CFormTwoButtonRequester* CFormTwoButtonRequesterType::Unk0x0053f2a0(int p_unk)
{
    return new CFormTwoButtonRequester(p_unk, reinterpret_cast<int>(this), Kind());
}

class CFormBackgroundType {
public:
    CFormBackground* Unk0x00540480(int p_unk);

    int Kind() const { return m_unk0x4c; }

    char m_unk0x00[0x4c];
    int m_unk0x4c; // 0x4c
};

// FUNCTION: KNIGHTRIDER 0x00540480
CFormBackground* CFormBackgroundType::Unk0x00540480(int p_unk)
{
    return new CFormBackground(p_unk, reinterpret_cast<int>(this), Kind());
}

class CUnk0x0054d670 {
public:
    void Select(int p_value); // control_casts.cpp
};

class CUnk0x0054d730 {
public:
    void Select(int p_value);
};

class CUnk0x0054d8b0 {
public:
    void Select(int p_value);
};

class CFormOptionsGraphics {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void Unk0xa8();

    bool Unk0x0054d970();
    bool Unk0x0054d9a0();
    void Unk0x0054ce90();
    void Unk0x0054d7f0();

    char m_unk0x04[0x284 - 4];
    int m_unk0x284; // 0x284
};

// STUB: KNIGHTRIDER 0x0054ce90
void CFormOptionsGraphics::Unk0x0054ce90()
{
}

// STUB: KNIGHTRIDER 0x0054d7f0
void CFormOptionsGraphics::Unk0x0054d7f0()
{
}

// FUNCTION: KNIGHTRIDER 0x0054d970
bool CFormOptionsGraphics::Unk0x0054d970()
{
    m_unk0x284 = 4;
    Unk0x0054ce90();
    Unk0xa8();
    return true;
}

// FUNCTION: KNIGHTRIDER 0x0054d9a0
bool CFormOptionsGraphics::Unk0x0054d9a0()
{
    reinterpret_cast<CUnk0x0054d670*>(this)->Select(1);
    reinterpret_cast<CUnk0x0054d730*>(this)->Select(5);
    Unk0x0054d7f0();
    reinterpret_cast<CUnk0x0054d8b0*>(this)->Select(0);
    return false;
}

class CUnk0x0054a450 {
public:
    void Unk0x0054a460(int p_unk);

    char m_unk0x00[0x2c8];
    CUnkFormSlider* m_music; // 0x2c8
    char m_unk0x2cc[0x2e0 - 0x2cc];
    float m_volumes[5];  // 0x2e0
    float m_from;        // 0x2f4
    float m_unk0x2f8;    // 0x2f8
    float m_unk0x2fc;    // 0x2fc
    bool m_fading;       // 0x300
    char m_unk0x301[3];
    float m_unk0x304;
    int m_page; // 0x308

    float Volume(int p_page) const { return m_volumes[p_page]; }
};

extern const float g_unk0x00613b5c;

// FUNCTION: KNIGHTRIDER 0x0054a460
void CUnk0x0054a450::Unk0x0054a460(int p_unk)
{
    m_page = 1;
    if (!m_music->Unk0x0053ba40(0xd)) {
        m_music->Unk0x0053b9e0();
        m_music->Unk0x0053ba00(0xd);
    }
    m_from = Volume(m_page);
    m_unk0x2f8 = g_unk0x00613b5c;
    m_unk0x2fc = 1.0f;
    m_fading = true;
}
