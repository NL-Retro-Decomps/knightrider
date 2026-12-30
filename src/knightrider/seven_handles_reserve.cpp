// The growth of the row of records with seven handles (record_copies.cpp), where the copy is put in place.
// The names are ours.

#include "davi_array.h"
#include "davi_rc.h"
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

struct CUnkCopyTag {};

class CDaviGameState;
template <class T>
class CDaviRCPtr {
public:
    CDaviRCPtr(const CDaviRCPtr<T>& p_other); // at 0x004b4340

    T* m_object;
};

// The first handle is copied in place.
struct CUnkCountedHandle {
    CUnkCountedHandle(const CUnkCountedHandle& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }

    CUnkCopyCounted* m_object;
};

struct CUnkSevenHandles : public CUnkCopyNoMembers {
    __forceinline CUnkSevenHandles(const CUnkSevenHandles& p_other)
        : CUnkCopyNoMembers(p_other), m_tag(p_other.m_tag), m_unk0x04(p_other.m_unk0x04), m_unk0x08(p_other.m_unk0x08),
          m_name(p_other.m_name), m_unk0x10(p_other.m_unk0x10), m_unk0x14(p_other.m_unk0x14),
          m_unk0x18(p_other.m_unk0x18), m_unk0x1c(p_other.m_unk0x1c), m_unk0x20(p_other.m_unk0x20),
          m_unk0x24(p_other.m_unk0x24), m_unk0x28(p_other.m_unk0x28)
    {
    }
    ~CUnkSevenHandles();

    CUnkCopyTag m_tag; // 0x00
    int m_unk0x04;
    bool m_unk0x08;
    DaviString m_name;             // 0x0c
    CUnkCountedHandle m_unk0x10;            // 0x10
    CDaviRCPtr<CDaviGameState> m_unk0x14;
    CDaviRCPtr<CDaviGameState> m_unk0x18;
    CDaviRCPtr<CDaviGameState> m_unk0x1c;
    CDaviRCPtr<CDaviGameState> m_unk0x20;
    CDaviRCPtr<CDaviGameState> m_unk0x24;
    CDaviRCPtr<CDaviGameState> m_unk0x28;
};

// TEMPLATE: KNIGHTRIDER 0x005184a0
// DaviArray<CUnkSevenHandles>::Reserve
template class DaviArray<CUnkSevenHandles>;
