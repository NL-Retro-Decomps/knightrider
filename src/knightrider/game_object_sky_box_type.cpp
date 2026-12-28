// The sky box game object type. The class name is the game's (data/classes.tsv);
// the names of all functions and the argument class below are ours.

#include "object_types.h"

// Keeps the call to Unk0x004bd490 out of line: the build inlines the small STUB otherwise.
#pragma auto_inline(off)

// name guessed: the class of the argument of CDaviGameObjectSkyBoxType::VUnk0x08 is not
// known. Only its members at 0x08 and 0x0c are read here.
class CUnkSkyBoxArg {
public:
    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
};

// VTABLE: KNIGHTRIDER 0x00613144
class CDaviGameObjectSkyBoxType : public CDaviGameObjectType {
public:
    virtual void VUnk0x08(void* p_unk); // 0x08

    // name guessed: it may be a function of a base class. Its thiscall passes our this on.
    void* Unk0x004bd490(int p_unk0, int p_unk1);
};

// FUNCTION: KNIGHTRIDER 0x004bd2c0
void CDaviGameObjectSkyBoxType::VUnk0x08(void* p_unk)
{
    CUnkSkyBoxArg* arg = (CUnkSkyBoxArg*)p_unk;
    Unk0x004bd490(arg->m_unk0x0c, arg->m_unk0x08);
}

// STUB: KNIGHTRIDER 0x004bd490
void* CDaviGameObjectSkyBoxType::Unk0x004bd490(int p_unk0, int p_unk1) // name guessed
{
    return 0;
}