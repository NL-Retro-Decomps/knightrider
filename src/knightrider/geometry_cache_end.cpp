// The destructor of the geometry cache (CDaviNiGeometryCache in the program's RTTI). The class name CDaviObjectVirtual is
// the game's; the other names are ours.

// the rows of the second list are destroyed by their deleting destructor
#pragma inline_depth(3)

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_string.h"

// The engine's reader of scene files, as in named_part_attaching.cpp. It must have this name: otherwise the call of its
// destructor (0x005997f0, at 0x00488d1f) does not pair. CONFIRMED that the cache holds such readers: 0x00489140 makes them
// and puts them in the row at 0x08.
class CUnkStream {
public:
    ~CUnkStream();

    char m_unk0x00[0x98];
};

// What the cache holds: a reader and the path of its file. named_part_attaching.cpp calls it CUnkLoadedFile.
class CUnkCached : public CUnkStream {
public:
    DaviString m_name; // 0x98
};

// Counted, and it does not mark its count when it goes.
class CUnkShown {
public:
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    virtual ~CUnkShown();

    int m_refs; // 0x04
};

struct CUnkShownPointer {
    ~CUnkShownPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkShown* m_object;
};

struct CUnkCacheRecord {
    DaviString m_first;       // 0x00
    DaviString m_second;      // 0x04
    DaviString m_third;       // 0x08
    CUnkShownPointer m_shown; // 0x0c
};

class CUnkObject0x00488e60 : public CDaviObjectVirtual {
public:
    virtual ~CUnkObject0x00488e60();

    int m_unk0x04;
    DaviArray<CUnkCached*> m_cached; // 0x08
    bool m_unk0x14;
    bool m_unk0x15;
    DaviArray<CUnkCacheRecord> m_records; // 0x18
};

// SYNTHETIC: KNIGHTRIDER 0x004905a0
// CUnkCacheRecord::`scalar deleting destructor'

// SYNTHETIC: KNIGHTRIDER 0x00488da0
// CUnkObject0x00488e60::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x00488cf0
CUnkObject0x00488e60::~CUnkObject0x00488e60()
{
    for (int i = 0; i < m_cached.Count(); i++) {
        delete m_cached[i];
    }
    m_cached.Clear(false);
}
