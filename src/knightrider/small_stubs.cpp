// Small stub functions. All names are ours unless noted.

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

// FUNCTION: KNIGHTRIDER 0x004cbfa0
float __fastcall Unk0x004cbfa0(void** p_this)
{
    return *(float*)*p_this;
}

// FUNCTION: KNIGHTRIDER 0x004d1890
int Unk0x004d1890()
{
    return -1;
}

// FUNCTION: KNIGHTRIDER 0x00403e00
void* Unk0x00403e00()
{
    return (void*)0x65cc70;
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

// FUNCTION: KNIGHTRIDER 0x004e8a00
void __fastcall Unk0x004e8a00(void* p_this)
{
    ++*(int*)((char*)p_this + 0x34);
}

// FUNCTION: KNIGHTRIDER 0x004eed90
void __fastcall Unk0x004eed90(void* p_this)
{
    ++*(int*)((char*)p_this + 0x18);
}

// FUNCTION: KNIGHTRIDER 0x004eeda0
void __fastcall Unk0x004eeda0(void* p_this)
{
    --*(int*)((char*)p_this + 0x18);
}

// FUNCTION: KNIGHTRIDER 0x00530af0
void __fastcall Unk0x00530af0(void* p_this)
{
    ++*(int*)((char*)p_this + 0x30);
}

class CUnk0x0051e0a0;
extern CUnk0x0051e0a0 g_unk0x0065a908;

// FUNCTION: KNIGHTRIDER 0x00419400
void* __cdecl Unk0x00419400()
{
    return &g_unk0x0065a908;
}

// FUNCTION: KNIGHTRIDER 0x00428890
void* __cdecl Unk0x00428890()
{
    return (void*)0x659658;
}

// FUNCTION: KNIGHTRIDER 0x00486300
float __fastcall Unk0x00486300(void* p_this)
{
    return *(float*)((char*)p_this + 8) - *(float*)p_this;
}
