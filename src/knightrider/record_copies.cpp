// Copy constructors of small records. The classes are not known; the names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// An empty base class is copied as one byte by this compiler.
struct CUnkCopyNoMembers {};

// Counts its own references: its release does not mark the count.
class CUnkCopyCounted {
public:
    virtual ~CUnkCopyCounted();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkThreeNames : public CUnkCopyNoMembers {
    CUnkThreeNames(const CUnkThreeNames& p_other);

    DaviString m_unk0x00;
    DaviString m_unk0x04;
    DaviString m_unk0x08;
    CDaviRCPtr<CDaviRC> m_unk0x0c;
};

// FUNCTION: KNIGHTRIDER 0x004902b0
CUnkThreeNames::CUnkThreeNames(const CUnkThreeNames& p_other)
    : CUnkCopyNoMembers(p_other), m_unk0x00(p_other.m_unk0x00), m_unk0x04(p_other.m_unk0x04),
      m_unk0x08(p_other.m_unk0x08), m_unk0x0c(p_other.m_unk0x0c)
{
}

// The same record under the name its destructor has in sibling_shapes.cpp.
class CUnkThreeTexts {
public:
    ~CUnkThreeTexts();
};

template <>
inline void DestroyItem(CUnkThreeNames* p_item)
{
    reinterpret_cast<CUnkThreeTexts*>(p_item)->~CUnkThreeTexts();
}

template <>
inline int DaviArray<CUnkThreeNames>::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (extra < m_count ? m_count : extra);
    if (capacity > 0x07ffffff) {
        capacity = 0x07ffffff;
    }
    return capacity;
}

class CUnkThreeNamesRows : public DaviArray<CUnkThreeNames> {
public:
    void Unk0x00490070(const CUnkThreeNames& p_item);
};

// FUNCTION: KNIGHTRIDER 0x00490070
void CUnkThreeNamesRows::Unk0x00490070(const CUnkThreeNames& p_item)
{
    Add(p_item);
}

struct CUnkCopyKey {
    int m_key;
};

struct CUnkNamedRecord : public CUnkCopyNoMembers, public CUnkCopyKey {
    CUnkNamedRecord(const CUnkNamedRecord& p_other);

    DaviString m_name;             // 0x04
    CDaviRCPtr<CUnkCopyCounted> m_unk0x08; // 0x08
    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
};

// FUNCTION: KNIGHTRIDER 0x004101e0
CUnkNamedRecord::CUnkNamedRecord(const CUnkNamedRecord& p_other)
    : CUnkCopyNoMembers(p_other), CUnkCopyKey(p_other), m_name(p_other.m_name), m_unk0x08(p_other.m_unk0x08),
      m_unk0x0c(p_other.m_unk0x0c), m_unk0x10(p_other.m_unk0x10), m_unk0x14(p_other.m_unk0x14)
{
}

// Moves a range of records to memory that holds none yet, and gives the end of the copy.
// FUNCTION: KNIGHTRIDER 0x00518cb0
CUnkNamedRecord* Unk0x00518cb0(CUnkNamedRecord* p_first, CUnkNamedRecord* p_last, CUnkNamedRecord* p_to)
{
    for (; p_first != p_last; p_first++, p_to++) {
        new (p_to) CUnkNamedRecord(*p_first);
        p_first->~CUnkNamedRecord();
    }
    return p_to;
}

struct CUnkCopyTag {};

struct CUnkSevenHandles : public CUnkCopyNoMembers {
    CUnkSevenHandles(const CUnkSevenHandles& p_other);
    ~CUnkSevenHandles();

    CUnkCopyTag m_tag; // 0x00
    int m_unk0x04;
    bool m_unk0x08;
    DaviString m_name;             // 0x0c
    CDaviRCPtr<CUnkCopyCounted> m_unk0x10; // 0x10
    CDaviRCPtr<CUnkCopyCounted> m_unk0x14;
    CDaviRCPtr<CUnkCopyCounted> m_unk0x18;
    CDaviRCPtr<CUnkCopyCounted> m_unk0x1c;
    CDaviRCPtr<CUnkCopyCounted> m_unk0x20;
    CDaviRCPtr<CUnkCopyCounted> m_unk0x24;
    CDaviRCPtr<CUnkCopyCounted> m_unk0x28;
};

// FUNCTION: KNIGHTRIDER 0x005180d0
CUnkSevenHandles::CUnkSevenHandles(const CUnkSevenHandles& p_other)
    : CUnkCopyNoMembers(p_other), m_tag(p_other.m_tag), m_unk0x04(p_other.m_unk0x04), m_unk0x08(p_other.m_unk0x08),
      m_name(p_other.m_name), m_unk0x10(p_other.m_unk0x10), m_unk0x14(p_other.m_unk0x14),
      m_unk0x18(p_other.m_unk0x18), m_unk0x1c(p_other.m_unk0x1c), m_unk0x20(p_other.m_unk0x20),
      m_unk0x24(p_other.m_unk0x24), m_unk0x28(p_other.m_unk0x28)
{
}

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x00518590
CUnkSevenHandles::~CUnkSevenHandles()
{
    m_unk0x10 = 0;
    m_unk0x14 = 0;
    m_unk0x18 = 0;
    m_unk0x28 = 0;
}
#pragma auto_inline(on)
