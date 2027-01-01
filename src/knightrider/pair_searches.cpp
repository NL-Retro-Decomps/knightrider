// The search of three sorted rows whose items the compare function takes by value. The names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_sorted_array.h"
#include "davi_string.h"

struct CUnkNumberedName {
    int m_number;      // 0x00
    DaviString m_name; // 0x04
};

// Counted like a CDaviRC, but its count is not marked before it goes (leaf_constructors_engine.cpp).
class CUnkPlainCounted {
public:
    virtual ~CUnkPlainCounted();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// The destructor (0x0043d240) and the assignment (0x0043ba90) show that the second pointer is of the other kind.
struct CUnkNumberedPair {
    int m_number;                          // 0x00
    CDaviRCPtr<CDaviRC> m_first;           // 0x04
    CDaviRCPtr<CUnkPlainCounted> m_second; // 0x08
};

struct CUnkFlaggedName {
    DaviString m_name; // 0x00
    char m_flag;       // 0x04
};

template class DaviSortedArray<CUnkNumberedName, DaviString>;
template class DaviSortedArray<CUnkNumberedPair, DaviString>;
template class DaviSortedArray<CUnkFlaggedName, DaviString>;

// Does not match yet.
// TEMPLATE: KNIGHTRIDER 0x0043be20
// DaviSortedArray<CUnkNumberedName,DaviString>::Search

// Does not match yet.
// TEMPLATE: KNIGHTRIDER 0x0043bfb0
// DaviSortedArray<CUnkNumberedPair,DaviString>::Search

// Does not match yet.
// TEMPLATE: KNIGHTRIDER 0x0053a730
// DaviSortedArray<CUnkFlaggedName,DaviString>::Search

// SYNTHETIC: KNIGHTRIDER 0x0043b970
// CUnkNumberedName::CUnkNumberedName

// SYNTHETIC: KNIGHTRIDER 0x0043c3a0
// CUnkNumberedPair::CUnkNumberedPair

// SYNTHETIC: KNIGHTRIDER 0x0053a7f0
// CUnkFlaggedName::CUnkFlaggedName

// TEMPLATE: KNIGHTRIDER 0x0053a810
// DaviArray<CUnkNumberedName>::operator[]

// TEMPLATE: KNIGHTRIDER 0x0043c410
// DaviArray<CUnkNumberedPair>::operator[]

struct CUnkNamedFlag { // name guessed
    CUnkNamedFlag& Unk0x0053aa70(const CUnkNamedFlag& p_other);

    DaviString m_name; // 0x00
    char m_flag;       // 0x04
};

// FUNCTION: KNIGHTRIDER 0x0053aa70
CUnkNamedFlag& CUnkNamedFlag::Unk0x0053aa70(const CUnkNamedFlag& p_other)
{
    m_name = p_other.m_name;
    m_flag = p_other.m_flag;
    return *this;
}

// SYNTHETIC: KNIGHTRIDER 0x0043cab0
// CUnkNumberedName::`scalar deleting destructor'

class CUnkFlaggedNames {
public:
    bool Unk0x0053a3c0(const DaviString& p_name);

    int m_unk0x00;
    DaviSortedArray<CUnkFlaggedName, DaviString> m_names; // 0x04
};

// FUNCTION: KNIGHTRIDER 0x0053a3c0
bool CUnkFlaggedNames::Unk0x0053a3c0(const DaviString& p_name)
{
    return m_names.IndexOf(p_name) >= 0;
}
