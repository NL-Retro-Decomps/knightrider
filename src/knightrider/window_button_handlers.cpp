// The handlers of the buttons of menu forms. The names are ours. A STUB is not written yet.

#include "button_form.h"

#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x0041b390
void CUnkButtonForm::On0x0041b390()
{
}

// FUNCTION: KNIGHTRIDER 0x0041b4d0
void CUnkButtonForm::On0x0041b4d0(void* p_sender)
{
    if (Pointer(0x308)) {
        reinterpret_cast<CUnkFormSound*>(Pointer(0x308))->Unk0x004d36b0();
        reinterpret_cast<CUnkFormSound*>(Pointer(0x308))->Unk0x004d3680(0);
    }
}

// FUNCTION: KNIGHTRIDER 0x0041b500
void CUnkButtonForm::On0x0041b500(void* p_sender)
{
    CUnkFormSound* sound = reinterpret_cast<CUnkFormSound*>(Pointer(0x304));
    if (sound) {
        sound->Unk0x004d3680(0);
    }
    Int(0x300) = 1;
    Unk0x8c(0);
}

// FUNCTION: KNIGHTRIDER 0x0041b530
void CUnkButtonForm::On0x0041b530(void* p_sender)
{
    CUnkFormSound* sound = reinterpret_cast<CUnkFormSound*>(Pointer(0x304));
    if (sound) {
        sound->Unk0x004d3680(0);
    }
    Int(0x300) = 2;
    Unk0x8c(0);
}

// FUNCTION: KNIGHTRIDER 0x0041b560
void CUnkButtonForm::On0x0041b560(void* p_sender)
{
    Int(0x2fc) = Int(0x300);
}

// STUB: KNIGHTRIDER 0x0041b9c0
void CUnkButtonForm::On0x0041b9c0()
{
}

// STUB: KNIGHTRIDER 0x0041bdd0
void CUnkButtonForm::On0x0041bdd0()
{
}

// STUB: KNIGHTRIDER 0x0041bf00
void CUnkButtonForm::On0x0041bf00()
{
}

// STUB: KNIGHTRIDER 0x00540660
void CUnkButtonForm::On0x00540660()
{
}

// STUB: KNIGHTRIDER 0x00540770
void CUnkButtonForm::On0x00540770()
{
}

// STUB: KNIGHTRIDER 0x00541570
void CUnkButtonForm::On0x00541570()
{
}

// FUNCTION: KNIGHTRIDER 0x00541780
void CUnkButtonForm::On0x00541780(void* p_sender)
{
    Int(0x284) = 2;
}

// FUNCTION: KNIGHTRIDER 0x00542360
void CUnkButtonForm::On0x00542360(void* p_sender)
{
    Unk0xac();
    Int(0x284) = 3;
    if (Unk0x0053e660()) {
        CUnkButtonForm* next = Unk0x0053e660();
        next->Unk0x00540820(1);
    }
}

// FUNCTION: KNIGHTRIDER 0x005423a0
void CUnkButtonForm::On0x005423a0(void* p_sender)
{
    if (Unk0x0053e660()) {
        CUnkButtonForm* next = Unk0x0053e660();
        next->Unk0x00540980(1);
    }
    Unk0x0053e730(0, 0);
    Unk0x0053e730(1, 0);
    Unk0x0053e730(2, 0);
}

// FUNCTION: KNIGHTRIDER 0x005423f0
void CUnkButtonForm::On0x005423f0(void* p_sender)
{
    int value = 0;
    reinterpret_cast<CUnkFormSetting*>(Pointer(0x2c4) + 0xa8)->Unk0x00531740(&value);
    Unk0xb8();
}

// FUNCTION: KNIGHTRIDER 0x00542430
void CUnkButtonForm::On0x00542430(void* p_sender)
{
    int value = 1;
    reinterpret_cast<CUnkFormSetting*>(Pointer(0x2c4) + 0xa8)->Unk0x00531740(&value);
    Unk0xb8();
}

// FUNCTION: KNIGHTRIDER 0x00542470
void CUnkButtonForm::On0x00542470(void* p_sender)
{
    int value = 2;
    reinterpret_cast<CUnkFormSetting*>(Pointer(0x2c4) + 0xa8)->Unk0x00531740(&value);
    Unk0xb8();
}

// STUB: KNIGHTRIDER 0x00544740
void CUnkButtonForm::On0x00544740()
{
}

// FUNCTION: KNIGHTRIDER 0x005447e0
void CUnkButtonForm::On0x005447e0(void* p_sender)
{
    Int(0x284) = 0;
    Unk0x0053e5c0(1);
}

// FUNCTION: KNIGHTRIDER 0x00544800
void CUnkButtonForm::On0x00544800(void* p_sender)
{
    int value = 0;
    reinterpret_cast<CUnkFormSetting*>(Pointer(0x2c4) + 0xa8)->Unk0x00532050(&value);
    Int(0x284) = 5;
    Unk0x8c(0);
}

// FUNCTION: KNIGHTRIDER 0x00544840
void CUnkButtonForm::On0x00544840(void* p_sender)
{
    int value = 1;
    reinterpret_cast<CUnkFormSetting*>(Pointer(0x2c4) + 0xa8)->Unk0x00532050(&value);
    Int(0x284) = 6;
    Unk0x8c(0);
}

// FUNCTION: KNIGHTRIDER 0x00544880
void CUnkButtonForm::On0x00544880(void* p_sender)
{
    int value = 2;
    reinterpret_cast<CUnkFormSetting*>(Pointer(0x2c4) + 0xa8)->Unk0x00532050(&value);
    Int(0x284) = 8;
    Unk0x8c(0);
}

// FUNCTION: KNIGHTRIDER 0x005448c0
void CUnkButtonForm::On0x005448c0(void* p_sender)
{
    int value = 3;
    reinterpret_cast<CUnkFormSetting*>(Pointer(0x2c4) + 0xa8)->Unk0x00532050(&value);
    Int(0x284) = 7;
    Unk0x8c(0);
}

// FUNCTION: KNIGHTRIDER 0x00544ce0
void CUnkButtonForm::On0x00544ce0(void* p_sender)
{
    Unk0x100();
    Unk0xfc();
    if (Unk0x0053e660()) {
        CUnkButtonForm* next = Unk0x0053e660();
        next->Unk0x00540820(2);
    }
}

// FUNCTION: KNIGHTRIDER 0x00544d20
void CUnkButtonForm::On0x00544d20(void* p_sender)
{
    Int(0x284) = 4;
}

// FUNCTION: KNIGHTRIDER 0x00544d30
void CUnkButtonForm::On0x00544d30(void* p_sender)
{
    Unk0x0053e730(0, 0);
    Unk0x0053e730(1, 0);
    Unk0x0053e730(2, 0);
}

// STUB: KNIGHTRIDER 0x00545910
void CUnkButtonForm::On0x00545910()
{
}

// STUB: KNIGHTRIDER 0x00545a80
void CUnkButtonForm::On0x00545a80()
{
}

// STUB: KNIGHTRIDER 0x00545af0
void CUnkButtonForm::On0x00545af0()
{
}

// STUB: KNIGHTRIDER 0x00545b70
void CUnkButtonForm::On0x00545b70()
{
}

// STUB: KNIGHTRIDER 0x00545bf0
void CUnkButtonForm::On0x00545bf0()
{
}

// STUB: KNIGHTRIDER 0x00546f60
void CUnkButtonForm::On0x00546f60()
{
}

// FUNCTION: KNIGHTRIDER 0x00546ff0
void CUnkButtonForm::On0x00546ff0(void* p_sender)
{
    Pointer(0x34)[0x8c] = 1;
    Pointer(0x34)[0x8c] = 0;
    Int(0x284) = 0xc;
}

// STUB: KNIGHTRIDER 0x00547020
void CUnkButtonForm::On0x00547020()
{
}

// FUNCTION: KNIGHTRIDER 0x00547070
void CUnkButtonForm::On0x00547070(void* p_sender)
{
    Int(0x284) = 0x13;
    Unk0x8c(0);
}

// FUNCTION: KNIGHTRIDER 0x00547090
void CUnkButtonForm::On0x00547090(void* p_sender)
{
    Int(0x284) = 0x14;
    Unk0x8c(0);
}

// FUNCTION: KNIGHTRIDER 0x005470b0
void CUnkButtonForm::On0x005470b0(void* p_sender)
{
    Int(0x284) = 0x15;
    Unk0x8c(0);
}

// STUB: KNIGHTRIDER 0x00548280
void CUnkButtonForm::On0x00548280()
{
}

// STUB: KNIGHTRIDER 0x005483b0
void CUnkButtonForm::On0x005483b0()
{
}

// FUNCTION: KNIGHTRIDER 0x00549ab0
void CUnkButtonForm::On0x00549ab0()
{
    Unk0xfc();
}

// FUNCTION: KNIGHTRIDER 0x00549ac0
void CUnkButtonForm::On0x00549ac0()
{
    Unk0xbc();
}

// FUNCTION: KNIGHTRIDER 0x00549ad0
void CUnkButtonForm::On0x00549ad0()
{
    Unk0x100();
}

// FUNCTION: KNIGHTRIDER 0x00549ae0
void CUnkButtonForm::On0x00549ae0()
{
    Unk0x104();
}

// FUNCTION: KNIGHTRIDER 0x00549af0
void CUnkButtonForm::On0x00549af0()
{
    Unk0x108();
}

// FUNCTION: KNIGHTRIDER 0x00549b00
void CUnkButtonForm::On0x00549b00()
{
    Unk0xcc();
}

// FUNCTION: KNIGHTRIDER 0x00549b10
void CUnkButtonForm::On0x00549b10()
{
    Unk0x10c();
}

// FUNCTION: KNIGHTRIDER 0x00549b20
void CUnkButtonForm::On0x00549b20()
{
    Unk0xb8();
}

// STUB: KNIGHTRIDER 0x0054a020
void CUnkButtonForm::On0x0054a020()
{
}

// STUB: KNIGHTRIDER 0x0054a090
void CUnkButtonForm::On0x0054a090()
{
}

// STUB: KNIGHTRIDER 0x0054ae70
void CUnkButtonForm::On0x0054ae70()
{
}

// FUNCTION: KNIGHTRIDER 0x0054af00
void CUnkButtonForm::On0x0054af00(void* p_sender)
{
    CUnkFormSlider* slider = reinterpret_cast<CUnkFormSlider*>(Pointer(0x2c8));
    slider->Unk0x0053baa0(static_cast<float>(Unk0x0054b730()));
    reinterpret_cast<CUnkFormSlider*>(Pointer(0x2c8))->Unk0x0053bbb0();
}

// FUNCTION: KNIGHTRIDER 0x0054af40
void CUnkButtonForm::On0x0054af40(void* p_sender)
{
    CUnkFormSlider* slider = reinterpret_cast<CUnkFormSlider*>(Pointer(0x2c8));
    slider->Unk0x0053baf0(static_cast<float>(Unk0x0054b8d0()));
    reinterpret_cast<CUnkFormSlider*>(Pointer(0x2c8))->Unk0x0053bbb0();
}

// FUNCTION: KNIGHTRIDER 0x0054bda0
void CUnkButtonForm::On0x0054bda0()
{
    Unk0xc8();
}

// STUB: KNIGHTRIDER 0x0054c730
void CUnkButtonForm::On0x0054c730()
{
}

// STUB: KNIGHTRIDER 0x0054c870
void CUnkButtonForm::On0x0054c870()
{
}

// STUB: KNIGHTRIDER 0x0054c8d0
void CUnkButtonForm::On0x0054c8d0()
{
}

#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x0049dc30
CUnkButtonCall::CUnkButtonCall(CUnkButtonForm* p_form, ButtonHandler p_handler)
{
}

// STUB: KNIGHTRIDER 0x0049dd20
void CUnkCallList::Add(CUnkButtonCall* p_call)
{
}

// STUB: KNIGHTRIDER 0x004d3680
void CUnkFormSound::Unk0x004d3680(int p_unk)
{
}

// STUB: KNIGHTRIDER 0x004d36b0
void CUnkFormSound::Unk0x004d36b0()
{
}

// FUNCTION: KNIGHTRIDER 0x00531740
void CUnkFormSetting::Unk0x00531740(const int* p_value)
{
    if (*p_value != *(int*)((char*)this + 0xc)) {
        *(int*)((char*)this + 0xc) = *p_value;
    }
}

// FUNCTION: KNIGHTRIDER 0x00532050
void CUnkFormSetting::Unk0x00532050(const int* p_value)
{
    if (*p_value != *(int*)((char*)this + 0x18)) {
        *(int*)((char*)this + 0x18) = *p_value;
    }
}

// STUB: KNIGHTRIDER 0x0053baa0
void CUnkFormSlider::Unk0x0053baa0(float p_value)
{
}

// STUB: KNIGHTRIDER 0x0053baf0
void CUnkFormSlider::Unk0x0053baf0(float p_value)
{
}

class CUnkCallee0x0053b9a0 {
public:
    void Unk0x0053b9a0(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0053bbb0
void CUnkFormSlider::Unk0x0053bbb0()
{
    reinterpret_cast<CUnkCallee0x0053b9a0*>(this)->Unk0x0053b9a0(9);
}

// STUB: KNIGHTRIDER 0x0053e730
void CUnkButtonForm::Unk0x0053e730(int p_unk1, bool p_unk2)
{
}

// STUB: KNIGHTRIDER 0x00540820
void CUnkButtonForm::Unk0x00540820(int p_unk)
{
}

// STUB: KNIGHTRIDER 0x00540980
void CUnkButtonForm::Unk0x00540980(int p_unk)
{
}

// STUB: KNIGHTRIDER 0x0054b730
int CUnkButtonForm::Unk0x0054b730()
{
    return 0;
}

// STUB: KNIGHTRIDER 0x0054b8d0
int CUnkButtonForm::Unk0x0054b8d0()
{
    return 0;
}

// STUB: KNIGHTRIDER 0x00543b40
void CUnkButtonForm::On0x00543b40()
{
}

// STUB: KNIGHTRIDER 0x00543b70
void CUnkButtonForm::On0x00543b70()
{
}

class CUnk0x0053bba0 {
public:
    void Unk0x0053bba0();
};

// FUNCTION: KNIGHTRIDER 0x00543c80
void CUnkButtonForm::On0x00543c80(void* p_unk)
{
    Unk0xfc();
    reinterpret_cast<CUnk0x0053bba0*>(*(void**)((char*)this + 0x2c8))->Unk0x0053bba0();
}

class CLeaf0x005499e0 {
public:
    void Unk0x005499e0();
};

// FUNCTION: KNIGHTRIDER 0x005499c0
void CUnkButtonForm::On0x005499c0(void* p_unk)
{
    reinterpret_cast<CLeaf0x005499e0*>(this)->Unk0x005499e0();
    *(int*)((char*)this + 0x2ac) = 1;
}
