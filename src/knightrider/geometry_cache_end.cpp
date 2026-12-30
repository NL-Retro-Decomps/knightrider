// The destructor of the geometry cache. The class names CDaviNiGeometryCache and CDaviObjectVirtual are the game's (from
// its RTTI); the other names are ours.

// the rows of the second list are destroyed by their deleting destructor
#pragma inline_depth(3)

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_string.h"

// What the cache holds.
class CUnkCachedBase {
public:
    ~CUnkCachedBase(); // at 0x005997f0

    char m_unk0x00[0x98];
};

class CUnkCached : public CUnkCachedBase {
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

class CDaviNiGeometryCache : public CDaviObjectVirtual {
public:
    virtual ~CDaviNiGeometryCache();

    int m_unk0x04;
    DaviArray<CUnkCached*> m_cached; // 0x08
    bool m_unk0x14;
    bool m_unk0x15;
    DaviArray<CUnkCacheRecord> m_records; // 0x18
};

// SYNTHETIC: KNIGHTRIDER 0x004905a0
// CUnkCacheRecord::`scalar deleting destructor'

// SYNTHETIC: KNIGHTRIDER 0x00488da0
// CDaviNiGeometryCache::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x00488cf0
CDaviNiGeometryCache::~CDaviNiGeometryCache()
{
    for (int i = 0; i < m_cached.Count(); i++) {
        delete m_cached[i];
    }
    m_cached.Clear(false);
}
