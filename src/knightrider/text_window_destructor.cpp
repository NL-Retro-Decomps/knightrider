// The deleting destructor of a window of texts. CDaviNiFontTextMgr is the game's name (from its RTTI); the others are
// ours.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CFixedProperty : public CDaviRC {};

// The call of the item's destructor lies further in than the compiler puts code in place; these steps stand for
// that.
inline void DestroyDeeper0(CDaviRCPtr<CFixedProperty>* p_from, CDaviRCPtr<CFixedProperty>* p_end)
{
    for (; p_from != p_end; p_from++) {
        p_from->~CDaviRCPtr<CFixedProperty>();
    }
}
inline void DestroyDeeper1(CDaviRCPtr<CFixedProperty>* p_from, CDaviRCPtr<CFixedProperty>* p_end)
{
    DestroyDeeper0(p_from, p_end);
}
inline void DestroyDeeper2(CDaviRCPtr<CFixedProperty>* p_from, CDaviRCPtr<CFixedProperty>* p_end)
{
    DestroyDeeper1(p_from, p_end);
}
inline void DestroyDeeper3(CDaviRCPtr<CFixedProperty>* p_from, CDaviRCPtr<CFixedProperty>* p_end)
{
    DestroyDeeper2(p_from, p_end);
}
template <>
inline void DestroyItems<CDaviRCPtr<CFixedProperty> >(CDaviRCPtr<CFixedProperty>* p_from, CDaviRCPtr<CFixedProperty>* p_end)
{
    DestroyDeeper3(p_from, p_end);
}

#pragma auto_inline(off)

struct CUnkMenuValue;

// Emptying frees the row, so there is nothing else to do; it is a call, only declared here.
template <>
class DaviArray<CUnkMenuValue> {
public:
    ~DaviArray() { Clear(true); }
    void Clear(bool p_free);

    char m_row[0x0c];
};

// A shared object that is released in place, with its count set to -1 first.
class CUnkMarkedHeld {
public:
    virtual ~CUnkMarkedHeld();

    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkMarkedHeldRef {
    ~CUnkMarkedHeldRef()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkMarkedHeld* m_object;
};

class CDaviNiFontTextMgr {
public:
    virtual ~CDaviNiFontTextMgr() {}

    DaviArray<CUnkMenuValue> m_values; // 0x04
    int m_unk0x10;
    CUnkMarkedHeldRef m_font;               // 0x14
};

class CUnkWindowOfTexts : public CDaviObjectVirtual {
public:
    CUnkWindowOfTexts();

    int m_unk0x04;
    CDaviNiFontTextMgr m_manager;                    // 0x08
    char m_unk0x20[0x3c];
    DaviArray<CDaviRCPtr<CFixedProperty> > m_lines;  // 0x5c
    char m_unk0x68[0x24];
    CUnkMarkedHeldRef m_shape;                            // 0x8c
    char m_unk0x90[0x0c];
    DaviArray<int> m_offsets;                        // 0x9c
};

// SYNTHETIC: KNIGHTRIDER 0x0048bb80
// CUnkWindowOfTexts::`scalar deleting destructor'

// Only here so that the compiler writes the table and the deleting destructor.
CUnkWindowOfTexts::CUnkWindowOfTexts()
{
}
