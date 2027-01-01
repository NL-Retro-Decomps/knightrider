// Emptying the application: everything it holds of a level goes. CDaviNiApplication is the game's name (from its RTTI),
// the others are ours.

// the records of the cache are destroyed by their deleting destructor
#pragma inline_depth(3)

#include "ni_application.h"

// ini_file.h has all of it, but that describes the row of the fonts in another way.
class CDaviIniFileSystem {
public:
    static void DestroyDefault(); // ini_file_system.cpp
};

class CUnkEndHolder {
public:
    ~CUnkEndHolder(); // game_object_ends.cpp
};

class CUnkEmptiedObject {
public:
    virtual ~CUnkEmptiedObject();
};

class CUnkPurged {
public:
    virtual ~CUnkPurged();

    int m_refCount; // 0x04
    int m_next;     // 0x08
};

struct CUnkEmptiedCounts {
    CUnkEmptiedCounts(int p_freed, int p_kept) : m_freed(p_freed), m_kept(p_kept) {}

    int m_freed;
    int m_kept;
};

// As in leaf_methods_three.cpp (0x0048b830), put in place here.
class CUnkEmptiedList {
public:
    CUnkEmptiedCounts Purge()
    {
        CUnkEmptiedCounts counts(0, 0);
        for (int i = 0; i < m_items.Count(); i++) {
            CUnkPurged* item = m_items[i];
            item->m_next = 0;
            if (item->m_refCount == 0) {
                counts.m_freed++;
                delete item;
            }
            else {
                counts.m_kept++;
            }
        }
        m_items.Clear(true);
        return counts;
    }

    DaviArray<CUnkPurged*> m_items;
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

// As in geometry_cache_end.cpp.
struct CUnkCacheRecord {
    DaviString m_first;       // 0x00
    DaviString m_second;      // 0x04
    DaviString m_third;       // 0x08
    CUnkShownPointer m_shown; // 0x0c
};

// The step is LIKELY: with it the compiler calls the deleting destructor of a record as the original does.
inline void EndRecord(CUnkCacheRecord* p_record) { p_record->~CUnkCacheRecord(); }

template <>
inline void DestroyItems(CUnkCacheRecord* p_from, CUnkCacheRecord* p_end)
{
    for (; p_from != p_end; p_from++) {
        EndRecord(p_from);
    }
}

class CUnkEmptiedCache : public CDaviRC {
public:
    __forceinline void LetGo()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    char m_unk0x08[0x18 - 0x08];
    DaviArray<CUnkCacheRecord> m_records; // 0x18
};

class CUnkEmptiedCounted : public CDaviRC {
public:
    __forceinline void LetGo()
    {
        if (--m_refs == 0) {
            (this->*(&CDaviRC::DeleteThis))();
        }
    }
};

struct CUnkEmptiedPointer {
    __forceinline void Set(CUnkEmptiedCounted* p_object)
    {
        if (m_object) {
            m_object->LetGo();
        }
        m_object = p_object;
    }

    CUnkEmptiedCounted* m_object;
};

// FUNCTION: KNIGHTRIDER 0x00483a60
void CDaviNiApplication::Unk0x00483a60()
{
    CUnkEmptiedCache*& cache = reinterpret_cast<CUnkEmptiedCache*&>(m_geometry);
    reinterpret_cast<CUnkEmptiedPointer&>(m_first).Set(0);
    delete m_holder;
    CDaviIniFileSystem::DestroyDefault();
    m_unk0x38c = 0;
    for (int i = 0; i < m_objects.Count(); i++) {
        delete m_objects[i];
        m_objects[i] = 0;
    }
    m_objects.Clear(false);
    reinterpret_cast<CUnkEmptiedList&>(m_purge).Purge();
    if (cache) {
        cache->m_records.Clear(false);
        if (cache) {
            cache->LetGo();
        }
        cache = 0;
    }
}
