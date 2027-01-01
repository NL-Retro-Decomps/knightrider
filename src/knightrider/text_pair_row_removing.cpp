// Taking entries out of a row whose entries hold two counted pointers and a switch. LIKELY the row has one entry for
// each character of a text that is shown: the only caller, 0x00488630, takes entries out of the row at 0x5c of its
// object, from the end down to the length of the new text (0x004886c6). All names are ours.

#include "davi_array.h"
#include "davi_rc_ptr.h"

// An object that counts its holders; its release does not mark the count.
class CUnkPairedObject {
public:
    virtual ~CUnkPairedObject();

    void AddRef() { m_refs++; }
    // Put in place by force: the compiler would call the second one.
    __forceinline void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// STRONGLY SUPPORTED: the entry whose copy constructor is 0x00490280, since 0x00487ae0 adds to the same row with that
// (0x00487d78). counted_pair_copies.cpp describes it with an empty base and with pointers to CDaviRC; here the release
// of the pointers has to leave the count alone before the delete.
struct CUnkCountedPairAndFlag {
    CUnkCountedPairAndFlag(const CUnkCountedPairAndFlag& p_other); // counted_pair_copies.cpp

    CDaviRCPtr<CUnkPairedObject> m_first;  // 0x00
    CDaviRCPtr<CUnkPairedObject> m_second; // 0x04
    bool m_unk0x08;                        // 0x08
};

// TEMPLATE: KNIGHTRIDER 0x0048fe90
// DaviArray<CUnkCountedPairAndFlag>::Remove
template class DaviArray<CUnkCountedPairAndFlag>;
