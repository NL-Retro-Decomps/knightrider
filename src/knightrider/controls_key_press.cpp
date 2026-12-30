// A key pressed on the controls form. CFormOptionsControls is the game's name (from its RTTI); the names here are
// ours.

#include "form_texts.h"

extern const unsigned short g_unk0x006133fc; // the key that clears a control

bool __stdcall Unk0x00550f80(int p_value); // leaf_methods_two.cpp

struct CUnkKeyData {
    char m_unk0x00[8];
    int m_key; // 0x08
};

struct CUnkKeyRef {
    CUnkKeyData* m_data;

    int Key() const { return m_data->m_key; }
};

class CUnkKeyOwner {
public:
    bool Unk0x00550fb0(short p_type, int p_value) const; // small_fills.cpp
};

class CUnkKeyView {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6c();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7c();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8c();
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9c();
    virtual void Va0();
    virtual void Va4();
    virtual void Va8();
    virtual void Vac();
    virtual void Vb0();
    virtual void Vb4();
    virtual void Vb8();
    virtual void Vbc();
    virtual void Vc0();
    virtual void Vc4();
    virtual void Vc8();
    virtual void Unk0xcc(int p_unk);
};

class CUnk0x004a5db0 {
public:
    bool Unk0x004a5db0(int p_unk0, int p_unk1, int p_unk2, int p_unk3); // trivial_methods.cpp
};

class CUnkControlsForm {
public:
    void Unk0x005508b0(); // form_controls_texts.cpp
    void Unk0x00551070(short p_key, int p_value);
    void Unk0x00551260();
};

class CUnkControlsKeys : public CUnkButtonForm {
public:
    bool Unk0x00550ce0(int p_unk0, int p_unk1, CUnkKeyRef* p_data, int p_unk3);

    int* Settings() const { return *reinterpret_cast<int* const*>(reinterpret_cast<const char*>(this) + 0x34); }
    int& Waiting() { return *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0x884); }
};

// FUNCTION: KNIGHTRIDER 0x00550ce0
bool CUnkControlsKeys::Unk0x00550ce0(int p_unk0, int p_unk1, CUnkKeyRef* p_data, int p_unk3)
{
    if (Waiting() == 1) {
        if (!Unk0x00550f80(p_data->Key())) {
            return true;
        }
        if (!reinterpret_cast<CUnkKeyOwner*>(this)->Unk0x00550fb0(g_unk0x006133fc, p_data->Key())) {
            reinterpret_cast<CUnkKeyView*>(this)->Unk0xcc(0);
            reinterpret_cast<CUnkControlsForm*>(this)->Unk0x00551070(g_unk0x006133fc, p_data->Key());
        }
        else {
            CUnkMessage message;
            message.m_id = 0x1672;
            message.m_unk0x00 = 0x65;
            Unk0x0053e490(message);
        }
        reinterpret_cast<CUnkControlsForm*>(this)->Unk0x005508b0();
        reinterpret_cast<CUnkControlsForm*>(this)->Unk0x00551260();
        int* settings = Settings();
        Waiting() = 0;
        *(reinterpret_cast<bool*>(this) + 0x88c) = true;
        *(reinterpret_cast<bool*>(this) + 0x88d) = true;
        *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + 0x890) = settings[0x4c / 4];
        return true;
    }
    return reinterpret_cast<CUnk0x004a5db0*>(this)->Unk0x004a5db0(p_unk0, p_unk1, reinterpret_cast<int>(p_data), p_unk3);
}
