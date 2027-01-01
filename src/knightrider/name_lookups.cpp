// Functions that build a string from a name and hand it to a method. The names of the functions and classes
// are ours, except CPhysicalWorldManager, and the types of what is returned are not known.

#include "davi_sorted_array.h"
#include "davi_string.h"

class CUnkNamedItem;

class CUnk0x004b5270 {
public:
    void* Unk0x004b5270(const DaviString& p_name);

    char m_unk0x00[0x18];
    DaviSortedArray<CUnkNamedItem*, DaviString> m_items; // 0x18
};

// The game's name (from its RTTI); physical_world_shapes.cpp says why this function is one of that class.
class CPhysicalWorldManager {
public:
    virtual ~CPhysicalWorldManager();

    void* Unk0x004d09e0(const DaviString& p_name);

    char m_unk0x04[0x48 - 0x04];
    DaviSortedArray<CUnkNamedItem*, DaviString> m_items; // 0x48
};

class CUnk0x004d0f80 {
public:
    void* Unk0x004d0f80(const DaviString& p_name);

    char m_unk0x00[0x60];
    DaviSortedArray<CUnkNamedItem*, DaviString> m_items; // 0x60
};

class CUnk0x004e8470 {
public:
    void* Unk0x004e8470(const DaviString& p_name);

    char m_unk0x00[0x04];
    DaviSortedArray<CUnkNamedItem*, DaviString> m_items; // 0x04
};

// The item with this name, or none.
#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004b5270
void* CUnk0x004b5270::Unk0x004b5270(const DaviString& p_name)
{
    int index = m_items.IndexOf(p_name);
    if (index < 0) {
        return 0;
    }
    return m_items[index];
}
// FUNCTION: KNIGHTRIDER 0x004d09e0
void* CPhysicalWorldManager::Unk0x004d09e0(const DaviString& p_name)
{
    int index = m_items.IndexOf(p_name);
    if (index < 0) {
        return 0;
    }
    return m_items[index];
}

// FUNCTION: KNIGHTRIDER 0x004d0f80
void* CUnk0x004d0f80::Unk0x004d0f80(const DaviString& p_name)
{
    int index = m_items.IndexOf(p_name);
    if (index < 0) {
        return 0;
    }
    return m_items[index];
}

// FUNCTION: KNIGHTRIDER 0x004e8470
void* CUnk0x004e8470::Unk0x004e8470(const DaviString& p_name)
{
    int index = m_items.IndexOf(p_name);
    if (index != -1) {
        return m_items[index];
    }
    return 0;
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0043c100
void* Unk0x0043c100(CUnk0x004b5270* p_unk)
{
    DaviString name("MovieCameraTrigger");
    return p_unk->Unk0x004b5270(name);
}

// FUNCTION: KNIGHTRIDER 0x0043c130
void* Unk0x0043c130(CUnk0x004b5270* p_unk)
{
    DaviString name("IntroCameraAnimation");
    return p_unk->Unk0x004b5270(name);
}

// FUNCTION: KNIGHTRIDER 0x0043c160
void* Unk0x0043c160(CUnk0x004b5270* p_unk)
{
    DaviString name("CKittVehicle");
    return p_unk->Unk0x004b5270(name);
}

// FUNCTION: KNIGHTRIDER 0x0043c190
void* Unk0x0043c190(CUnk0x004b5270* p_unk)
{
    DaviString name("CGeneralVehicle");
    return p_unk->Unk0x004b5270(name);
}

// FUNCTION: KNIGHTRIDER 0x0043c1c0
void* Unk0x0043c1c0(CUnk0x004b5270* p_unk)
{
    DaviString name("CBattleVehicle");
    return p_unk->Unk0x004b5270(name);
}

// FUNCTION: KNIGHTRIDER 0x0043c1f0
void* Unk0x0043c1f0(CUnk0x004b5270* p_unk)
{
    DaviString name("CRecordedVehicle");
    return p_unk->Unk0x004b5270(name);
}
