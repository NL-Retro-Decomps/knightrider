// The destructor of an object that holds a list of the pairs of small_vector_math.cpp. The names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

struct CUnkCountedPair0x004aca90 {
    ~CUnkCountedPair0x004aca90();

    CDaviRCPtr<CDaviRC> m_first;
    CDaviRCPtr<CDaviRC> m_second;
};

// What the first member counts for: it deletes itself where it is released.
struct CUnkPlainObject {
    virtual ~CUnkPlainObject();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// The elements of the arrays are released by a call in the original.
#pragma inline_depth(5)

class CUnkPairOwner {
public:
    ~CUnkPairOwner();

    CDaviRCPtr<CUnkPlainObject> m_unk0x00;
    DaviArray<CDaviRCPtr<CDaviRC> > m_unk0x04;
    char m_unk0x10[0x1c - 0x10];
    DaviArray<CUnkCountedPair0x004aca90> m_pairs; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x004acdb0
CUnkPairOwner::~CUnkPairOwner()
{
}
