// Two counted pointers that are static members of one class: set to 0 before main and released when the program ends,
// each behind its own bit of a guard byte. The names are ours.

#include "davi_rc_ptr.h"

// A counted object that does not mark its count when it deletes itself, unlike CDaviRC.
class CUnkCounted0x00675770 {
public:
    virtual ~CUnkCounted0x00675770();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkStatics0x00675770 {
public:
    static CDaviRCPtr<CUnkCounted0x00675770> s_unk0x00675770;
    static CDaviRCPtr<CUnkCounted0x00675770> s_unk0x00675768;
};

// GLOBAL: KNIGHTRIDER 0x00675770
// CUnkStatics0x00675770::s_unk0x00675770
CDaviRCPtr<CUnkCounted0x00675770> CUnkStatics0x00675770::s_unk0x00675770;

// GLOBAL: KNIGHTRIDER 0x00675768
// CUnkStatics0x00675770::s_unk0x00675768
CDaviRCPtr<CUnkCounted0x00675770> CUnkStatics0x00675770::s_unk0x00675768;

// The guard byte that the destructors test. The compiler gives it this name.
// GLOBAL: KNIGHTRIDER 0x0067576c
// $S5
