// Functions that build a string from a name and hand it to a method. The names of the functions and classes
// are ours, and the types of what is returned are not known.

#include "davi_string.h"

class CUnk0x004b5270 {
public:
    void* Unk0x004b5270(const DaviString& p_name);
};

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
