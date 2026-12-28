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

// FUNCTION: KNIGHTRIDER 0x004cab40
__declspec(dllexport) void* __fastcall Unk0x004cab40(void* p_this, int unused_edx, int p_stack_arg)
{
    (void)unused_edx;
    (void)p_stack_arg;
    return *(void**)((char*)p_this + 8);
}

// FUNCTION: KNIGHTRIDER 0x004e2a30
void* __cdecl Unk0x004e2a30()
{
    return (void*)0x65d0b0;
}

// FUNCTION: KNIGHTRIDER 0x004ff870
void* __cdecl Unk0x004ff870()
{
    return (void*)0x65caa8;
}

// FUNCTION: KNIGHTRIDER 0x00520900
__declspec(dllexport) void* __fastcall Unk0x00520900(void* p_this, int unused_edx, int s1, int s2)
{
    (void)unused_edx;
    (void)s1;
    (void)s2;
    return *(void**)((char*)p_this + 0x5c);
}

// FUNCTION: KNIGHTRIDER 0x00523a50
int __cdecl Unk0x00523a50()
{
    return 0x7fffffff;
}

// FUNCTION: KNIGHTRIDER 0x0052ee70
void* __fastcall Unk0x0052ee70(void* p_this)
{
    return *(void**)((char*)(*(void**)p_this) + 8);
}

// FUNCTION: KNIGHTRIDER 0x004862f0
float __fastcall Unk0x004862f0(void* p_this)
{
    return *(float*)((char*)p_this + 0xc) - *(float*)((char*)p_this + 4);
}

// FUNCTION: KNIGHTRIDER 0x004ca620
void __fastcall Unk0x004ca620(void* p_this)
{
    *(void**)((char*)p_this + 8) = *(void**)((char*)p_this + 0x18);
}

// FUNCTION: KNIGHTRIDER 0x004177b0
int __stdcall Unk0x004177b0(int p_arg)
{
    return 2;
}

// FUNCTION: KNIGHTRIDER 0x004e2030
void __fastcall Unk0x004e2030(void* p_this)
{
    *(void**)p_this = (void*)0x613c3c;
}

// FUNCTION: KNIGHTRIDER 0x0050a050
void __fastcall Unk0x0050a050(void* p_this)
{
    *(void**)p_this = (void*)0x60e610;
}


// FUNCTION: KNIGHTRIDER 0x00533700
bool __fastcall Unk0x00533700(void* p_this)
{
    bool old = *(bool*)((char*)p_this + 0x28);
    *(bool*)((char*)p_this + 0x28) = false;
    return old;
}

// FUNCTION: KNIGHTRIDER 0x00485c40
void* __fastcall Unk0x00485c40(void* p_this)
{
    return (*(void***)((char*)p_this + 8))[*(int*)p_this];
}

// FUNCTION: KNIGHTRIDER 0x004397d0
void __fastcall Unk0x004397d0(void* p_this)
{
    *(bool*)((char*)p_this + 5) = true;
    *(bool*)((char*)p_this + 0x35) = true;
}

// FUNCTION: KNIGHTRIDER 0x004d18f0
void __fastcall Unk0x004d18f0(void* p_this)
{
    *(bool*)((char*)p_this + 0x10) = false;
    *(bool*)((char*)p_this + 0x11) = false;
}

// FUNCTION: KNIGHTRIDER 0x004cbb00
void* __fastcall Unk0x004cbb00(void* p_this)
{
    *(void**)p_this = (void*)0x6135cc;
    return p_this;
}

// FUNCTION: KNIGHTRIDER 0x004d3460
void* __fastcall Unk0x004d3460(void* p_this)
{
    *(int*)p_this = -1;
    return p_this;
}

// FUNCTION: KNIGHTRIDER 0x004c9a90
void __fastcall Unk0x004c9a90(void* p_this)
{
    *(float*)((char*)p_this + 4) = *(float*)((char*)p_this + 8) * *(float*)p_this;
}

// FUNCTION: KNIGHTRIDER 0x004c9aa0
void __fastcall Unk0x004c9aa0(void* p_this)
{
    *(float*)((char*)p_this + 0x10) = *(float*)((char*)p_this + 0xc) * *(float*)p_this;
}

// FUNCTION: KNIGHTRIDER 0x004e2000
void* __fastcall Unk0x004e2000(void* p_this)
{
    *(void**)p_this = (void*)0x613c3c;
    return p_this;
}

// FUNCTION: KNIGHTRIDER 0x004f5e80
void __fastcall Unk0x004f5e80(void* p_this)
{
    *(int*)((char*)p_this + 0xc) = 0;
    *(int*)((char*)p_this + 0x10) = 0;
}

// FUNCTION: KNIGHTRIDER 0x005ff3d0
void* __fastcall Unk0x005ff3d0(void* p_this)
{
    return **(void***)((char*)p_this + 0xf0);
}

// FUNCTION: KNIGHTRIDER 0x00415af0
void __fastcall Unk0x00415af0(void* p_this)
{
    *(char*)(*(int*)((char*)p_this + 0x2c) + 0x48) = *(char*)((char*)p_this + 0x7c);
}

// FUNCTION: KNIGHTRIDER 0x004bfba0
bool __fastcall Unk0x004bfba0(void* p_this)
{
    *(int*)((char*)p_this + 8) = 0;
    return true;
}

// FUNCTION: KNIGHTRIDER 0x004bfbc0
bool __fastcall Unk0x004bfbc0(void* p_this)
{
    *(int*)((char*)p_this + 8) = 0;
    return false;
}

// FUNCTION: KNIGHTRIDER 0x004cc740
__declspec(dllexport) void __fastcall Unk0x004cc740(void* p_this, int unused_edx, int p_arg)
{
    (void)unused_edx;
    (void)p_arg;
    *(int*)((char*)p_this + 4) = 0;
}

// FUNCTION: KNIGHTRIDER 0x004f1840
void* __fastcall Unk0x004f1840(void* p_this)
{
    return (void*)((char*)*(void**)((char*)p_this + 0x88) + 0x60);
}

// FUNCTION: KNIGHTRIDER 0x00419ea0
void __stdcall Unk0x00419ea0(void* p_arg)
{
    *(char*)((char*)p_arg + 0xd) = 1;
}

// FUNCTION: KNIGHTRIDER 0x0040ada0
void __fastcall Unk0x0040ada0(void* p_this)
{
    if (*(int*)((char*)p_this + 0x24))
        *(bool*)((char*)p_this + 0x51) = true;
}

// FUNCTION: KNIGHTRIDER 0x0040adb0
void __fastcall Unk0x0040adb0(void* p_this)
{
    if (*(int*)((char*)p_this + 0x24))
        *(bool*)((char*)p_this + 0x51) = false;
}

// FUNCTION: KNIGHTRIDER 0x004a6a80
__declspec(dllexport) void* __fastcall Unk0x004a6a80(void* p_this, int unused_edx, int p_index)
{
    (void)unused_edx;
    return (void*)((char*)*(void**)p_this + p_index * 4);
}

// FUNCTION: KNIGHTRIDER 0x004a8580
void* __fastcall Unk0x004a8580(void* p_this)
{
    void* p = *(void**)p_this;
    if (!p)
        return 0;
    return *(void**)((char*)p + 8);
}

// FUNCTION: KNIGHTRIDER 0x004d7090
__declspec(dllexport) void* __fastcall Unk0x004d7090(void* p_this, int unused_edx, int p_index)
{
    (void)unused_edx;
    return (void*)((char*)p_this + p_index * 4 + 0x20);
}

// FUNCTION: KNIGHTRIDER 0x004e32b0
int __fastcall Unk0x004e32b0(void* p_this)
{
    return (*(unsigned short*)((char*)p_this + 0x14) >> 8) & 1;
}

// FUNCTION: KNIGHTRIDER 0x004ffb50
void __fastcall Unk0x004ffb50(void* p_this)
{
    *(int*)((char*)p_this + 0x110) = 0;
}

// FUNCTION: KNIGHTRIDER 0x005499e0
void __fastcall Unk0x005499e0(void* p_this)
{
    *(int*)((char*)p_this + 0x2ac) = 0;
}

// FUNCTION: KNIGHTRIDER 0x00401c60
int __fastcall Unk0x00401c60(void* p_this)
{
    void* p = *(void**)((char*)p_this + 4);
    if (!p)
        return 0;
    return *(int*)((char*)p + 4) - 1;
}

// FUNCTION: KNIGHTRIDER 0x0053b580
__declspec(dllexport) void __stdcall Unk0x0053b580(void* p_arg)
{
    *(int*)((char*)p_arg + 0x18) = 2;
}

// FUNCTION: KNIGHTRIDER 0x00540030
__declspec(dllexport) void __fastcall Unk0x00540030(void* p_this, int unused_edx, int p_arg)
{
    (void)unused_edx;
    (void)p_arg;
    *(unsigned char*)((char*)p_this + 0x34) = 1;
    *(int*)((char*)p_this + 0x2c) = 0;
}

// FUNCTION: KNIGHTRIDER 0x00413e40
__declspec(dllexport) void __fastcall Unk0x00413e40(void* p_this, int unused_edx, int p_arg1, int p_arg2)
{
    (void)unused_edx;
    (void)p_arg1;
    (void)p_arg2;
    if (*(unsigned char*)((char*)p_this + 0x44))
        *(unsigned char*)((char*)p_this + 0x45) = 1;
}

// FUNCTION: KNIGHTRIDER 0x00484da0
void __fastcall Unk0x00484da0(void* p_this)
{
    int* pp = (int*)*(int*)((char*)p_this + 0x380);
    *(int*)((char*)p_this + 0x38c) = *pp;
}

// FUNCTION: KNIGHTRIDER 0x0043b0f0
__declspec(dllexport) void* __fastcall Unk0x0043b0f0(void* p_this, int unused_edx, int p_index)
{
    (void)unused_edx;
    return (void*)((char*)*(int*)p_this + p_index * 24);
}

// FUNCTION: KNIGHTRIDER 0x0043c410
__declspec(dllexport) void* __fastcall Unk0x0043c410(void* p_this, int unused_edx, int p_index)
{
    (void)unused_edx;
    return (void*)((char*)*(int*)p_this + p_index * 12);
}

