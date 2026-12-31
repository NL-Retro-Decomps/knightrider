// The change of a menu property as an item of a list. The class name CDaviPropertyChangeItem is the game's (from its
// RTTI); the member names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// The destructor is in target_settings.cpp.
class CUnkHullPartPtr {
public:
    ~CUnkHullPartPtr();

    void* m_object;
};

// As in davi_array_adds.cpp: an object that counts its references itself.
class CUnkAddItemC {
public:
    virtual ~CUnkAddItemC();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnk0x004820c0 {
public:
    int Unk0x004820c0(); // trivial_methods.cpp
};

int Unk0x0050a850(const DaviString& p_name); // effect_names.cpp

inline int EffectOf(CUnk0x004820c0* p_property)
{
    DaviString name(reinterpret_cast<const char*>(p_property->Unk0x004820c0()));
    return Unk0x0050a850(name);
}

// These are destroyed with a plain call of the destructor.
template <>
inline void DestroyItems(CUnkHullPartPtr* p_from, CUnkHullPartPtr* p_end)
{
    for (; p_from != p_end; p_from++) {
        p_from->~CUnkHullPartPtr();
    }
}

// VTABLE: KNIGHTRIDER 0x00614d88
class CDaviPropertyChangeItem : public CDaviRC {
public:
    CDaviPropertyChangeItem(CUnk0x004820c0* p_property, void* p_unk, bool p_unk0x48);
    void Unk0x00501e10(CUnk0x004820c0* p_property, void* p_unk);

    int m_unk0x08;
    float m_time; // 0x0c
    DaviArray<CUnkHullPartPtr> m_unk0x10;           // 0x10
    DaviArray<CDaviRCPtr<CUnkAddItemC> > m_unk0x1c; // 0x1c
    DaviArray<CDaviRCPtr<CUnkAddItemC> > m_unk0x28; // 0x28
    CDaviRCPtr<CUnkAddItemC> m_unk0x34;             // 0x34
    bool m_unk0x38;
    bool m_unk0x39;
    char m_unk0x3a[0x48 - 0x3a];
    bool m_unk0x48;
    int m_effect; // 0x4c
};

// SYNTHETIC: KNIGHTRIDER 0x00501c40
// CDaviPropertyChangeItem::`scalar deleting destructor'

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x00501e10
void CDaviPropertyChangeItem::Unk0x00501e10(CUnk0x004820c0* p_property, void* p_unk)
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x00501bb0
CDaviPropertyChangeItem::CDaviPropertyChangeItem(CUnk0x004820c0* p_property, void* p_unk, bool p_unk0x48)
    : m_unk0x08(0), m_time(0.2f), m_unk0x38(false), m_unk0x39(false), m_unk0x48(p_unk0x48),
      m_effect(EffectOf(p_property))
{
    Unk0x00501e10(p_property, p_unk);
}

// At this depth the end of an item in a template (davi_array.h) stays a call of the deleting destructor. The compiler
// makes the templates at the end of the file, so that is where the depth counts.
#pragma inline_depth(4)
