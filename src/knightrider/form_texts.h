#ifndef FORM_TEXTS_H
#define FORM_TEXTS_H

// What the methods of the forms use. The form names are the game's (from its RTTI); the other classes, the
// functions and the arguments are ours. The text table is made on first use.

#include "davi_language.h"
#include "davi_list.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#include <stddef.h>

extern CUnk0x004ddfc0* g_unk0x0065b624;

static inline CUnk0x004ddfc0* TextTable()
{
    if (!g_unk0x0065b624) {
        g_unk0x0065b624 = new CUnk0x004ddfc0;
    }
    return g_unk0x0065b624;
}

class CUnkControl;
CUnk0x004ddfc0* Unk0x0053e620();

// As in control_casts.cpp: the three readers of a control of the object the form points to.
class CUnk0x0053e9a0 {
public:
    CUnkControl* Unk0x0053e9a0() const;
};

class CUnk0x0053e9e0 {
public:
    CUnkControl* Unk0x0053e9e0() const;
};

class CUnk0x00545180 {
public:
    CUnkControl* Unk0x00545180() const;
};

// What a form hands to the game to show a message.
class CUnkMessage {
public:
    int m_unk0x00;     // 0x00
    int m_unk0x04;
    int m_id;          // 0x08
    DaviString m_unk0x0c;
    DaviString m_text; // 0x10
    int m_unk0x14;
};

class CUnkButtonForm {
public:
    void Unk0x0053e730(int p_unk1, bool p_unk2);
    void Unk0x0053e920(int p_button, const DaviString& p_text);
    void Unk0x0053ebe0(CUnkControl* p_control, DaviString p_text);
    void Unk0x0053e5f0(CUnkControl* p_control, int p_id);
    void On0x0054af80(void* p_sender);
    void Unk0x0053e5c0(char p_unk); // trivial_methods.cpp
    void On0x0054b0b0(void* p_sender);
    void On0x0054c930(void* p_sender);
    void On0x0054ca70(void* p_sender);
    void On0x0054cbc0(void* p_sender);
    void On0x0054ccf0(void* p_sender);
    void On0x00548e90(void* p_sender);
    CUnkButtonForm* Unk0x0053e660();
    void Unk0x00540820(int p_unk);
    CUnkMessage Unk0x0053e390();
    void Unk0x0053e420(CUnkMessage p_message);
    void Unk0x0053e490(CUnkMessage p_message);
    bool Unk0x0053e820(int p_unk);
};

class CUnkViewAt0xf4 {
public:
    virtual void Unk0x00(int p_unk);
    virtual void Unk0x04(int p_unk);
    virtual void Unk0x08(int p_unk);
    virtual void Unk0x0c(int p_unk);
    virtual void Unk0x10(int p_unk);
    virtual void Unk0x14(int p_unk);
    virtual void Unk0x18(int p_unk);
    virtual void Unk0x1c(int p_unk);
    virtual void Unk0x20(int p_unk);
    virtual void Unk0x24(int p_unk);
    virtual void Unk0x28(int p_unk);
    virtual void Unk0x2c(int p_unk);
    virtual void Unk0x30(int p_unk);
    virtual void Unk0x34(int p_unk);
    virtual void Unk0x38(int p_unk);
    virtual void Unk0x3c(int p_unk);
    virtual void Unk0x40(int p_unk);
    virtual void Unk0x44(int p_unk);
    virtual void Unk0x48(int p_unk);
    virtual void Unk0x4c(int p_unk);
    virtual void Unk0x50(int p_unk);
    virtual void Unk0x54(int p_unk);
    virtual void Unk0x58(int p_unk);
    virtual void Unk0x5c(int p_unk);
    virtual void Unk0x60(int p_unk);
    virtual void Unk0x64(int p_unk);
    virtual void Unk0x68(int p_unk);
    virtual void Unk0x6c(int p_unk);
    virtual void Unk0x70(int p_unk);
    virtual void Unk0x74(int p_unk);
    virtual void Unk0x78(int p_unk);
    virtual void Unk0x7c(int p_unk);
    virtual void Unk0x80(int p_unk);
    virtual void Unk0x84(int p_unk);
    virtual void Unk0x88(int p_unk);
    virtual void Unk0x8c(int p_unk);
    virtual void Unk0x90(int p_unk);
    virtual void Unk0x94(int p_unk);
    virtual void Unk0x98(int p_unk);
    virtual void Unk0x9c(int p_unk);
    virtual void Unk0xa0(int p_unk);
    virtual void Unk0xa4(int p_unk);
    virtual void Unk0xa8(int p_unk);
    virtual void Unk0xac(int p_unk);
    virtual void Unk0xb0(int p_unk);
    virtual void Unk0xb4(int p_unk);
    virtual void Unk0xb8(int p_unk);
    virtual void Unk0xbc(int p_unk);
    virtual void Unk0xc0(int p_unk);
    virtual void Unk0xc4(int p_unk);
    virtual void Unk0xc8(int p_unk);
    virtual void Unk0xcc(int p_unk);
    virtual void Unk0xd0(int p_unk);
    virtual void Unk0xd4(int p_unk);
    virtual void Unk0xd8(int p_unk);
    virtual void Unk0xdc(int p_unk);
    virtual void Unk0xe0(int p_unk);
    virtual void Unk0xe4(int p_unk);
    virtual void Unk0xe8(int p_unk);
    virtual void Unk0xec(int p_unk);
    virtual void Unk0xf0(int p_unk);
    virtual void Unk0xf4(int p_unk);
};

// Only for one virtual call of a form.
class CUnkViewAt0xac {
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
    virtual void Unk0x94();
    virtual void Unk0x98();
    virtual void Unk0x9c();
    virtual void Unk0xa0();
    virtual void Unk0xa4();
    virtual void Unk0xa8();
    virtual void Unk0xac();
};

class CUnkButtonFormMembers : public CUnkButtonForm {
public:
    char m_unk0x00[0x2ac];
    void* m_unk0x2ac; // 0x2ac
};

class CFormMissionInfo : public CUnkButtonForm {
public:
    void Unk0x005468f0();
    DaviString Unk0x00546740(int p_index);
    void Unk0x005461a0();
};

class CFormOptions : public CUnkButtonForm {
public:
    void Unk0x00547150();
};

class CFormSelectMission : public CUnkButtonForm {
public:
    class CDaviGameObject* Unk0x00547830(int p_row);
    void Unk0x00547c40();
    void Unk0x00547d60();
    void Unk0x00548680();
};

class CFormSelectPlayer : public CUnkButtonForm {
public:
    void Unk0x00549570();
};

class CFormOptionsSound : public CUnkButtonForm {
public:
    void Unk0x0054bc80();
};

class CFormOptionsControls : public CUnkButtonForm {
public:
    void Unk0x00552200();
};

class CFormHighScore : public CUnkButtonForm {
public:
    void Unk0x00544010();
    void Unk0x00543ca0();
};

class CFormSplash : public CUnkButtonForm {
public:
    void Unk0x0054a1f0();
    void Unk0x0054a2f0();
    bool Unk0x0054a3d0();

    char m_unk0x00[0x284];
    int m_unk0x284; // 0x284
    char m_unk0x288[0x304 - 0x288];
    bool m_unk0x304; // 0x304
    bool m_unk0x305; // 0x305
};

class CFormMissionCompleted : public CUnkButtonForm {
public:
    void Unk0x00544d60();
    void Unk0x00544f30();
};

class CFormEnterName : public CUnkButtonForm {
public:
    void Unk0x00542f80();
    void Unk0x00542af0(int p_unk);
    void On0x00542be0(void* p_sender); // name guessed
    void Unk0x00543180();

    char m_unk0x00[0x284];
    int m_unk0x284; // 0x284
    char m_unk0x288[0x28c - 0x288];
    int m_unk0x28c; // 0x28c
};

// An entry of the list of players.
class CUnkPlayerSlot {
public:
    int Unk0x00530a30();

    char m_unk0x00[0x0c];
    bool m_unk0x0c;    // 0x0c
    DaviString m_name; // 0x10
    int m_unk0x14;     // 0x14
    char m_unk0x18[0x28 - 0x18];
    int m_unk0x28;     // 0x28
    int m_unk0x2c;
    int m_unk0x30;     // 0x30
};

class CUnk0x00530ce0 : public CUnk0x00439c70 {
public:
    CUnkPlayerSlot* Unk0x00530ce0();

    char m_unk0x00[0x14];
    int m_unk0x14;
};

class CFixedPropIntList {
public:
    int Unk0x0043f280(int p_index);
    unsigned int Unk0x00556ea0();
};

// What the game keeps about one mission.
class CUnkMissionData : public CDaviRC {
public:
    char m_unk0x08[0x38 - 0x08];
    CUnk0x00530cd0* m_unk0x38;    // 0x38
    int m_unk0x3c;
    CFixedPropIntList* m_unk0x40; // 0x40
    CFixedPropIntList* m_unk0x44; // 0x44
    CUnk0x00530cd0* m_unk0x48;    // 0x48: its name
    CUnk0x00530cd0* m_unk0x4c;    // 0x4c
    CUnk0x00530cd0* m_unk0x50;    // 0x50
    CUnk0x00530cd0* Name() const { return m_unk0x48; }
    CUnk0x00530cd0* Third() const { return m_unk0x38; }
    CUnk0x00530cd0* Fourth() const { return m_unk0x4c; }
    CUnk0x00530cd0* Second() const { return m_unk0x50; }
};

// Ours. A class of its own below CDaviRCPtr gives the chain of destructors the depth of the original.
class CUnkMissionRef : public CDaviRCPtr<CUnkMissionData> {
};

class CUnk0x0043fc80 {
public:
    CUnkMissionRef Unk0x0043fc80(int p_id);
};

class CUnk0x00532070 {
public:
    int Unk0x00532070();
};

class CUnk0x00531650 {
public:
    bool Unk0x00531650(int p_unk1, int p_unk2);
};

class CUnkChapter {
public:
    int m_unk0x00;
    bool m_unk0x04; // 0x04
    bool m_unk0x05;
};

class CUnkPlayerList {
public:
    char m_unk0x00[0x20];
    CUnk0x0043fc80* m_unk0x20; // 0x20
    char m_unk0x24[0x9c - 0x24];
    int m_unk0x9c; // 0x9c
    int m_unk0xa0; // 0xa0
    char m_unk0xa4[0xa8 - 0xa4];
    CUnk0x00532070 m_unk0xa8; // 0xa8
    char m_unk0xa9[0xb8 - 0xa9];
    int m_unk0xb8; // 0xb8
    char m_unk0xbc[0xcc - 0xbc];
    CUnk0x00531650 m_unk0xcc; // 0xcc
    char m_unk0xcd[0x198 - 0xcd];
    CUnk0x00439c70 m_unk0x198; // 0x198
    char m_unk0x199[0x1b0 - 0x199];
    CUnk0x00530ce0 m_slots; // 0x1b0
    CUnk0x00439c70 m_unk0x1c8; // 0x1c8
    CUnkPlayerSlot* Current() { return m_slots.Unk0x00530ce0(); }
    int Score() { return m_unk0x9c + Current()->m_unk0x14; }
    CUnkMissionData* Mission(int p_id)
    {
        CUnk0x0043fc80* list = m_unk0x20;
        return list->Unk0x0043fc80(p_id).Get();
    }
    int Playing() { return m_unk0xa8.Unk0x00532070(); }
    int Total() const { return m_unk0x9c; }
    bool IsOpen(int p_unk1, int p_unk2) { return m_unk0xcc.Unk0x00531650(p_unk1, p_unk2); }
};

class CUnkPlayerForm : public CUnkButtonForm {
public:
    char m_unk0x00[0x284];
    int m_unk0x284; // 0x284
    char m_unk0x288[0x28c - 0x288];
    int m_unk0x28c; // 0x28c
    char m_unk0x290[0x2c4 - 0x290];
    CUnkPlayerList* m_unk0x2c4; // 0x2c4

    void Unk0x00548f10();
};

class CFormSelectPlayerMessage : public CUnkPlayerForm {
public:
    bool Unk0x00549650();
};

class CFormDebriefMission : public CUnkPlayerForm {
public:
    class CDaviGameObject* Unk0x005410b0(int p_row);
    bool Unk0x0053e340();
    void Unk0x00541c80(); // name guessed
    bool Unk0x00541cf0();
    void Unk0x00541ab0();
    void Unk0x00541790();
    void On0x00541e10(void* p_sender); // name guessed
};

class CUnk0x0051e0a0;
extern CUnk0x0051e0a0 g_unk0x0065aa20;

class CUnk0x00549470 {
public:
    CUnkControl* Unk0x00549470() const;
};

class CUnk0x005494b0 {
public:
    CUnkControl* Unk0x005494b0() const;
};

class CUnk0x00549430 {
public:
    CUnkControl* Unk0x00549430() const;
};

class CUnk0x00548060 {
public:
    CUnkControl* Unk0x00548060() const;
};

class CUnk0x005480e0 {
public:
    CUnkControl* Unk0x005480e0() const;
};

class CUnk0x00548020 {
public:
    CUnkControl* Unk0x00548020() const;
};

class CUnk0x005480a0 {
public:
    CUnkControl* Unk0x005480a0() const;
};

// The control that shows one of the missions.
class CUnk0x0051e0a0 {
public:
    const char* m_unk0x00;
    const CUnk0x0051e0a0* m_parent; // 0x04
};

class CDaviGameObject {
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
    virtual const CUnk0x0051e0a0* GetType() const; // vtable+0x3c

    bool IsKindOf(const CUnk0x0051e0a0* p_type) const;

    char m_unk0x04[0x43c - 4];
    int m_index; // 0x43c
};

static inline CDaviGameObject* CastMissionControl(CDaviGameObject* p_object)
{
    return p_object ? (p_object->IsKindOf(&g_unk0x0065aa20) ? p_object : 0) : 0;
}

#endif
