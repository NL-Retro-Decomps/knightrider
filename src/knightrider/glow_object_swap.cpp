// Taking the glow object of a node over. All names are ours.

#include "davi_rc_ptr.h"

// An object that counts the pointers to it and is deleted without a mark.
class CUnkGlowObject {
public:
    virtual ~CUnkGlowObject();
    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkChildren;

class CUnkNiObject;
CUnkNiObject* Unk0x004c5220(const CUnkChildren* p_node); // leaf_methods_eleven.cpp, as it is declared there
typedef CUnkGlowObject* (*CUnkFindObject)(void*);      // how it is used here

class CUnkKindHolder {
public:
    void Unk0x00502d40(void* p_object); // name_compares.cpp
};

class CUnkRefreshed {
public:
    void Unk0x00502e50(); // driver_states_and_adapters.cpp
};

class CUnkGlowHolder {
public:
    void Unk0x00502dc0(void* p_node);

    char m_unk0x00[0x0c];
    CDaviRCPtr<CUnkGlowObject> m_object; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x00502dc0
void CUnkGlowHolder::Unk0x00502dc0(void* p_node)
{
    reinterpret_cast<CUnkKindHolder*>(this)->Unk0x00502d40(p_node);
    m_object = reinterpret_cast<CUnkFindObject>(&Unk0x004c5220)(p_node);
    reinterpret_cast<CUnkRefreshed*>(this)->Unk0x00502e50();
}
