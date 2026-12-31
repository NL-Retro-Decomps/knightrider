// Small methods that pass work on. All names are ours; the functions they call are stubs.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#pragma auto_inline(off)

class CUnk0x004c6270 {
public:
    void Unk0x004c6270();
    void Unk0x004c6210();
    void Unk0x004c6240();
};

// FUNCTION: KNIGHTRIDER 0x004c6270
void CUnk0x004c6270::Unk0x004c6270()
{
    Unk0x004c6210();
    Unk0x004c6240();
}

class CUnk0x004c6ce0 {
public:
    void Unk0x004c6ce0();
    void Unk0x004c6bb0(); // hundred_byte_methods.cpp
    void Unk0x004c6c40();

    char m_unk0x00[0x1c];
    DaviArray<CDaviRCPtr<CDaviRC> > m_first; // 0x1c
    int m_unk0x28;
    DaviArray<CDaviRCPtr<CDaviRC> > m_second; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x004c6ce0
void CUnk0x004c6ce0::Unk0x004c6ce0()
{
    Unk0x004c6bb0();
    Unk0x004c6c40();
}

class CUnk0x004ee8e0 {
public:
    void Unk0x004ee8e0();
    int Unk0x004ee740();

private:
    char m_unk0x00[8];
    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
};

// FUNCTION: KNIGHTRIDER 0x004ee8e0
void CUnk0x004ee8e0::Unk0x004ee8e0()
{
    Unk0x004ee740();
    m_unk0x0c = 0;
    m_unk0x10 = 0;
    m_unk0x08 = 0;
}

class CUnk0x004f99e0 {
public:
    void Unk0x004f99e0();
    void Unk0x004f98e0(); // row_of_states_reset.cpp

private:
    char m_unk0x00[8];
    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
};

// FUNCTION: KNIGHTRIDER 0x004f99e0
void CUnk0x004f99e0::Unk0x004f99e0()
{
    Unk0x004f98e0();
    m_unk0x0c = 0;
    m_unk0x10 = 0;
    m_unk0x08 = 0;
}

class CUnkTarget0x004bb4f0 {
public:
    int Unk0x004bb4f0();
};

class CUnk0x00510320 {
public:
    int Unk0x00510320();

private:
    char m_unk0x00[0xc4];
    CUnkTarget0x004bb4f0* m_unk0xc4;
};

// FUNCTION: KNIGHTRIDER 0x00510320
int CUnk0x00510320::Unk0x00510320()
{
    return m_unk0xc4->Unk0x004bb4f0();
}

class CUnkTarget0x004bc0c0 {
public:
    int Unk0x004bc0c0();
};

class CUnk0x005216c0 {
public:
    int Unk0x005216c0();

private:
    char m_unk0x00[0xc4];
    CUnkTarget0x004bc0c0* m_unk0xc4;
};

// FUNCTION: KNIGHTRIDER 0x005216c0
int CUnk0x005216c0::Unk0x005216c0()
{
    return m_unk0xc4->Unk0x004bc0c0();
}

class CUnkWheelTarget {
public:
    int Unk0x0044af80();
    int Unk0x00449c90();
};

struct UnkWheelItem {
    char m_unk0x00[0xc];
    CUnkWheelTarget* m_unk0x0c;
};

struct UnkWheelList {
    char m_unk0x00[0xc8];
    UnkWheelItem* m_unk0xc8[1];
};

class CUnk0x004d1c20 {
public:
    int Unk0x004d1c20();

private:
    int m_unk0x00;
    UnkWheelList* m_unk0x04;
    int m_unk0x08;
};

// FUNCTION: KNIGHTRIDER 0x004d1c20
int CUnk0x004d1c20::Unk0x004d1c20()
{
    return m_unk0x04->m_unk0xc8[m_unk0x08]->m_unk0x0c->Unk0x0044af80();
}

class CUnk0x004d1d00 {
public:
    int Unk0x004d1d00();

private:
    int m_unk0x00;
    UnkWheelList* m_unk0x04;
    int m_unk0x08;
};

// FUNCTION: KNIGHTRIDER 0x004d1d00
int CUnk0x004d1d00::Unk0x004d1d00()
{
    return m_unk0x04->m_unk0xc8[m_unk0x08]->m_unk0x0c->Unk0x00449c90();
}

class CUnk0x004e5240 {
public:
    void Unk0x004e5240(int p_unk);
    int Unk0x004e5250();
};

// FUNCTION: KNIGHTRIDER 0x004e5240
void CUnk0x004e5240::Unk0x004e5240(int p_unk)
{
    Unk0x004e5250();
}

class CUnk0x004e99b0 {
public:
    void Unk0x004e99b0(int p_unk);
    void Unk0x004e99a0();
};

// FUNCTION: KNIGHTRIDER 0x004e99b0
void CUnk0x004e99b0::Unk0x004e99b0(int p_unk)
{
    Unk0x004e99a0();
}

class CUnk0x004cbcd0 {
public:
    CUnk0x004cbcd0* Unk0x004cbcd0();
    int Unk0x0045b120();
};

// FUNCTION: KNIGHTRIDER 0x004cbcd0
CUnk0x004cbcd0* CUnk0x004cbcd0::Unk0x004cbcd0()
{
    Unk0x0045b120();
    return this;
}

DaviString Unk0x0048df10(void* p_from); // hundred_byte_methods.cpp

// FUNCTION: KNIGHTRIDER 0x004a3060
void* Unk0x004a3060(void* p_to, void* p_from)
{
    reinterpret_cast<int (*)(void*, void*)>(&Unk0x0048df10)(p_to, p_from);
    return p_to;
}

DaviString Unk0x0048dda0(void* p_node);

// FUNCTION: KNIGHTRIDER 0x004bdf70
DaviString Unk0x004bdf70(void* p_node)
{
    return Unk0x0048dda0(p_node);
}

// A COM object, as far as it is released here.
struct CUnkComObject {
    virtual long __stdcall V00();
    virtual unsigned long __stdcall V04();
    virtual unsigned long __stdcall Release();
};

extern int g_unk0x0065b51c; // a CUnkComObject*; trivial_methods.cpp has it
// GLOBAL: KNIGHTRIDER 0x0065b520
int g_unk0x0065b520;

// FUNCTION: KNIGHTRIDER 0x004c6210
void CUnk0x004c6270::Unk0x004c6210()
{
    if (g_unk0x0065b51c && g_unk0x0065b520 == 1) {
        reinterpret_cast<CUnkComObject*>(g_unk0x0065b51c)->Release();
        g_unk0x0065b51c = 0;
        --g_unk0x0065b520;
    }
}

// FUNCTION: KNIGHTRIDER 0x004c6240
void CUnk0x004c6270::Unk0x004c6240()
{
    if (*reinterpret_cast<CUnkComObject**>(reinterpret_cast<char*>(this) + 0x48)) {
        (*reinterpret_cast<CUnkComObject**>(reinterpret_cast<char*>(this) + 0x48))->Release();
        *reinterpret_cast<CUnkComObject**>(reinterpret_cast<char*>(this) + 0x48) = 0;
    }
    if (*reinterpret_cast<CUnkComObject**>(reinterpret_cast<char*>(this) + 0x4c)) {
        (*reinterpret_cast<CUnkComObject**>(reinterpret_cast<char*>(this) + 0x4c))->Release();
        *reinterpret_cast<CUnkComObject**>(reinterpret_cast<char*>(this) + 0x4c) = 0;
    }
}

// FUNCTION: KNIGHTRIDER 0x004c6c40
void CUnk0x004c6ce0::Unk0x004c6c40()
{
    m_first.Clear(true);
    m_second.Clear(true);
}

// STUB: KNIGHTRIDER 0x004ee740
int CUnk0x004ee8e0::Unk0x004ee740()
{
    return 0x4ee740;
}

// FUNCTION: KNIGHTRIDER 0x004bb4f0
int CUnkTarget0x004bb4f0::Unk0x004bb4f0()
{
    extern int g_unk0x0063b0b4;
    int value = g_unk0x0063b0b4;
    g_unk0x0063b0b4 <<= 1;
    return value;
}

// STUB: KNIGHTRIDER 0x004bc0c0
int CUnkTarget0x004bc0c0::Unk0x004bc0c0()
{
    return 0x4bc0c0;
}

// STUB: KNIGHTRIDER 0x0044af80
int CUnkWheelTarget::Unk0x0044af80()
{
    return 0x44af80;
}

// STUB: KNIGHTRIDER 0x00449c90
int CUnkWheelTarget::Unk0x00449c90()
{
    return 0x449c90;
}

// STUB: KNIGHTRIDER 0x004e5250
int CUnk0x004e5240::Unk0x004e5250()
{
    return 0x4e5250;
}

struct CUnkPiece;

class CUnkPieceSink {
public:
    void Unk0x004b6d90(CUnkPiece* p_piece); // tiny_calls2.cpp
};

// FUNCTION: KNIGHTRIDER 0x004e99a0
void CUnk0x004e99b0::Unk0x004e99a0()
{
    CUnkPieceSink* sink = reinterpret_cast<CUnkPieceSink**>(this)[0x38 / 4];
    if (sink) {
        sink->Unk0x004b6d90(reinterpret_cast<CUnkPiece*>(this));
    }
}

// STUB: KNIGHTRIDER 0x0045b120
int CUnk0x004cbcd0::Unk0x0045b120()
{
    return 0x45b120;
}

// The run-time type of the scene graph's objects, a chain up to the root.
struct CUnkSceneType {
    const char* m_name;          // 0x00
    const CUnkSceneType* m_base; // 0x04
};

class CUnkSceneThing {
public:
    virtual void v00();
    virtual const CUnkSceneType* GetType();
};

class CUnk0x004820c0 {
public:
    int Unk0x004820c0(); // trivial_methods.cpp: the name
};

extern int g_unk0x0065c958; // the type of the objects that have a name, of named_part_loading.cpp

static inline bool IsSceneType(CUnkSceneThing* p_object, const void* p_type)
{
    for (const CUnkSceneType* type = p_object->GetType(); type; type = type->m_base) {
        if (type == p_type) {
            return true;
        }
    }
    return false;
}

static inline CUnkSceneThing* AsSceneType(const void* p_type, CUnkSceneThing* p_object)
{
    return p_object ? (IsSceneType(p_object, p_type) ? p_object : 0) : 0;
}

static inline const char* SceneNameOf(CUnkSceneThing* p_object)
{
    return reinterpret_cast<const char*>(reinterpret_cast<CUnk0x004820c0*>(p_object)->Unk0x004820c0());
}

// FUNCTION: KNIGHTRIDER 0x0048dda0
DaviString Unk0x0048dda0(void* p_node)
{
    DaviString name;
    CUnkSceneThing* named = AsSceneType(&g_unk0x0065c958, static_cast<CUnkSceneThing*>(p_node));
    if (named) {
        if (SceneNameOf(named)) {
            name = SceneNameOf(named);
        }
        else {
            name = DaviString::Format("<no name %p>", p_node);
        }
    }
    else {
        name = DaviString::Format("<not a NiObjectNet %p>", p_node);
    }
    return name;
}
