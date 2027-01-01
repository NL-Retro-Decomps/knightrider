// The end of the state in which a level makes its objects. CDaviGameLevelStateCreateObjects, CDaviGameState and CDaviRC
// are the game's names (from its RTTI); the other names are ours.

#include "davi_string.h"

// The rows are emptied by calls: the row of davi_array.h, here without the bodies.
template <class T>
class DaviArray {
public:
    void Clear(bool p_free);
};

// Destroying a pointer does nothing.
template <class T>
inline void DestroyItems(T* p_from, T* p_end)
{
    for (; p_from != p_end; p_from++) {
        p_from->~T();
    }
}

class CFixedProperty;
template <class T>
class CDaviRCPtr;

// The counted pointer whose release is a call (0x0043b940).
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr();

    void* m_object; // 0x00
};

class CDaviObjectVirtual {
public:
    virtual ~CDaviObjectVirtual();
};

class CDaviRC : public CDaviObjectVirtual {
public:
    void Release(); // 0x00401c40
    __forceinline void Drop()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

// Two kinds of counted pointers: one puts the release in place, the other calls it.
struct CUnkDropped {
    ~CUnkDropped()
    {
        if (m_object) {
            m_object->Drop();
        }
    }

    CDaviRC* m_object; // 0x00
};

struct CUnkReleased {
    ~CUnkReleased()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CDaviRC* m_object; // 0x00
};

void Unk0x0043ba00(DaviString* p_first, DaviString* p_last); // tiny_calls.cpp: ends texts

struct CUnkTexts {
    ~CUnkTexts()
    {
        Unk0x0043ba00(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    DaviString* m_items; // 0x00
    int m_count;         // 0x04
    int m_capacity;      // 0x08
};

// A row of texts that is emptied by a call.
struct CUnkLabels {
    ~CUnkLabels() { reinterpret_cast<DaviArray<DaviString>*>(this)->Clear(true); }

    int m_unk0x00[3];
};

struct CUnkItemAndLink {
    void Unk0x004b64f0(); // leaf_methods_three.cpp: its destructor
    ~CUnkItemAndLink() { Unk0x004b64f0(); }

    int m_unk0x00[3];
};

struct IniEntry;

struct CUnkMakers {
    ~CUnkMakers()
    {
        DestroyItems(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }
    void Empty() { reinterpret_cast<DaviArray<IniEntry*>*>(this)->Clear(false); }

    int Count() const { return m_count; }
    CUnkItemAndLink*& operator[](int p_index) { return m_items[p_index]; }

    CUnkItemAndLink** m_items; // 0x00
    int m_count;               // 0x04
    int m_capacity;            // 0x08
};

class CDaviGameState : public CDaviRC {
public:
    virtual ~CDaviGameState() {}

    CDaviRCPtr<CFixedProperty> m_next; // 0x08
    CUnkReleased m_held;               // 0x0c
    int m_unk0x10[2];
    CUnkLabels m_labels; // 0x18
    int m_unk0x24;
};

// The table is annotated in game_state_constructors.cpp.
class CDaviGameLevelStateCreateObjects : public CDaviGameState {
public:
    CDaviGameLevelStateCreateObjects(int p_unused);
    virtual ~CDaviGameLevelStateCreateObjects()
    {
        for (int i = 0; i < m_makers.Count(); i++) {
            delete m_makers[i];
        }
        m_makers.Empty();
    }

    CUnkDropped m_level; // 0x28
    CUnkMakers m_makers; // 0x2c
    CUnkDropped m_file;  // 0x38
    int m_unk0x3c[4];
    CUnkTexts m_first;  // 0x4c
    CUnkTexts m_second; // 0x58
};

// Only so that the compiler writes the deleting destructor here: the game's own constructor is in
// game_state_constructors.cpp.
CDaviGameLevelStateCreateObjects::CDaviGameLevelStateCreateObjects(int p_unused)
{
}

// SYNTHETIC: KNIGHTRIDER 0x004b60d0
// CDaviGameLevelStateCreateObjects::`scalar deleting destructor'
