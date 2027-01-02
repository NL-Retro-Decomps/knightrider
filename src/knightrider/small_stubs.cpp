// Small stub functions. All names are ours unless noted.

#pragma auto_inline(off)

void __cdecl Unk0x00408210();
void __cdecl Unk0x00408230();

// FUNCTION: KNIGHTRIDER 0x00408200
void __cdecl Unk0x00408200()
{
    Unk0x00408210();
}

// FUNCTION: KNIGHTRIDER 0x00408220
void __cdecl Unk0x00408220()
{
    Unk0x00408230();
}

// FUNCTION: KNIGHTRIDER 0x004d1890
int Unk0x004d1890()
{
    return -1;
}

// FUNCTION: KNIGHTRIDER 0x004a5cb0
void* __fastcall Unk0x004a5cb0(void* p_this)
{
    return p_this;
}

// FUNCTION: KNIGHTRIDER 0x00605ac0
void __fastcall Unk0x00605ac0(void* p_this)
{
    ++*(int*)p_this;
}

class CUnk0x0051e0a0;
extern CUnk0x0051e0a0 g_unk0x0065a908;

// FUNCTION: KNIGHTRIDER 0x00419400
void* __cdecl Unk0x00419400()
{
    return &g_unk0x0065a908;
}

// Set to 0 by the physics library (0x00441840). LIKELY its empty list: two numbers and a pointer.
struct CUnkEmptyList {
    short m_unk0x00;
    short m_unk0x02;
    void* m_unk0x04;
};

// GLOBAL: KNIGHTRIDER 0x00659658
CUnkEmptyList g_unk0x00659658;

// FUNCTION: KNIGHTRIDER 0x00428890
void* __cdecl Unk0x00428890()
{
    return &g_unk0x00659658;
}

extern int g_unk0x0065caa8; // kind_and_state_steps.cpp
extern int g_unk0x0065d0b0;

// FUNCTION: KNIGHTRIDER 0x004e2a30
void* __cdecl Unk0x004e2a30()
{
    return &g_unk0x0065d0b0;
}

// FUNCTION: KNIGHTRIDER 0x004ff870
void* __cdecl Unk0x004ff870()
{
    return &g_unk0x0065caa8;
}

