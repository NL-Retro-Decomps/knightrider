// Copy constructors of small records. The classes are not known; the names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// An empty base class is copied as one byte by this compiler.
struct CUnkCopyNoMembers {};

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

struct CUnkCopyKey {
    int m_key;
};

struct CUnkNamedRecord : public CUnkCopyNoMembers, public CUnkCopyKey {
    CUnkNamedRecord(const CUnkNamedRecord& p_other);

    DaviString m_name;             // 0x04
    CDaviRCPtr<CDaviRC> m_unk0x08; // 0x08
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
