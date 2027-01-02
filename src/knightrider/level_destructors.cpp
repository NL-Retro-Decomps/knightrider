// Destructors of the spawner and of the race level. The class names are the game's (from its RTTI);
// members are ours.

#include "davi_array.h"
#include "davi_string.h"

#pragma auto_inline(off)

// Only declared, so that the release of a counted object stays a call.
class CDaviRC {
public:
    virtual ~CDaviRC();
    void Release();
    void Drop()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }
    void DeleteThis()
    {
        m_refs = -1;
        delete this;
    }

    int m_refs; // 0x04
};

// The same count, released in place.
// A counted object, as far as it is let go of here.
class CUnkCounted {
public:
    virtual ~CUnkCounted();

    void Drop()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkCountedPtr {
    ~CUnkCountedPtr()
    {
        if (m_object) {
            m_object->Drop();
        }
    }

    CUnkCounted* m_object;
};

class CUnkAttached {
public:
    virtual ~CUnkAttached();

    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
    struct CUnkHolder* m_holder; // 0x08
};

struct CUnkHolderCount {
    char m_unk0x00[4];
    int m_refs; // 0x04
};

struct CUnkHolder {
    virtual void Unk0x00(int p_count);
    CUnkHolderCount* m_unk0x04; // 0x04
};

// The same as in row_growth_and_walks.cpp.
struct CUnkAttachedPtr {
    void Empty()
    {
        CDaviRC* object = reinterpret_cast<CDaviRC*>(m_object);
        if (object) {
            object->Release();
        }
        m_object = 0;
    }
    ~CUnkAttachedPtr()
    {
        if (m_object) {
            CUnkHolder* holder = m_object->m_holder;
            if (holder) {
                if (holder->m_unk0x04) {
                    if (holder->m_unk0x04->m_refs - 1 == 1) {
                        holder->Unk0x00(holder->m_unk0x04->m_refs - 1);
                    }
                }
            }
        }
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkAttached* m_object; // 0x00
};

// A reference to a user of an object, which deletes that object when only it and one other still use it.
struct CUnkSpawnRef {
    void Empty()
    {
        if (m_object) {
            reinterpret_cast<CDaviRC*>(m_object)->Release();
        }
        m_object = 0;
    }
    ~CUnkSpawnRef()
    {
        CUnkAttached* object = m_object;
        if (object) {
            CUnkHolder* holder = object->m_holder;
            if (holder && holder->m_unk0x04 && holder->m_unk0x04->m_refs - 1 == 1) {
                holder->Unk0x00(1);
            }
        }
        if (m_object) {
            reinterpret_cast<CDaviRC*>(m_object)->Release();
        }
    }

    CUnkAttached* m_object; // 0x00
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();

    char m_unk0x04[0xd0 - 4];
};

template <class T>
inline void DropAll(DaviArray<T>& p_row)
{
    p_row.Clear(false);
}

class CGOSpawner : public CDaviGameObject {
public:
    virtual ~CGOSpawner();

    DaviString m_unk0xd0;
    CUnkSpawnRef m_unk0xd4;
    DaviArray<CUnkAttachedPtr> m_unk0xd8;
};

// FUNCTION: KNIGHTRIDER 0x00425fc0
CGOSpawner::~CGOSpawner()
{
    m_unk0xd4.Empty();
    for (int i = 0; i < m_unk0xd8.Count(); i++) {
        m_unk0xd8[i].Empty();
    }
    DropAll(m_unk0xd8);
}

// SYNTHETIC: KNIGHTRIDER 0x00425fa0
// CGOSpawner::`scalar deleting destructor'

class CDaviGameLevel {
public:
    virtual ~CDaviGameLevel();

    char m_unk0x04[0x60 - 4];
    struct CUnkLevelPart {
        void Empty()
        {
            if (m_object) {
                m_object->Drop();
            }
            m_object = 0;
        }

        CDaviRC* m_object; // 0x00
    } m_unk0x60;
    char m_unk0x64[0x80 - 0x64];
};

static inline void EmptyRow(DaviArray<CUnkAttachedPtr>& p_row)
{
    p_row.Clear(true);
}

// VTABLE: KNIGHTRIDER 0x00613f80
class CRaceGameLevel : public CDaviGameLevel {
public:
    virtual ~CRaceGameLevel();

    DaviArray<CUnkAttachedPtr> m_unk0x80;
    DaviArray<CUnkAttachedPtr> m_unk0x8c;
    DaviArray<CUnkAttachedPtr> m_unk0x98;
    void* m_unk0xa4;
    char m_unk0xa8[4];
    CUnkCountedPtr m_unk0xac;
    CUnkCountedPtr m_unk0xb0;
};

// FUNCTION: KNIGHTRIDER 0x004e7c90
CRaceGameLevel::~CRaceGameLevel()
{
    EmptyRow(m_unk0x80);
    EmptyRow(m_unk0x8c);
    if (m_unk0xa4) {
        operator delete(m_unk0xa4);
    }
}

// SYNTHETIC: KNIGHTRIDER 0x004e7c70
// CRaceGameLevel::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x006123b8
class CDaviMenuMouseLevel : public CDaviGameLevel {
public:
    CDaviMenuMouseLevel(int p_unused);
    virtual ~CDaviMenuMouseLevel();

    CUnkSpawnRef m_unk0x80; // 0x80
};

inline CDaviMenuMouseLevel::~CDaviMenuMouseLevel()
{
    m_unk0x60.Empty();
    m_unk0x80.Empty();
}

// Only so that the compiler writes the table here: the game's own constructor is in menu_mouse_level.cpp.
CDaviMenuMouseLevel::CDaviMenuMouseLevel(int p_unused)
{
}

// SYNTHETIC: KNIGHTRIDER 0x004a0ea0
// CDaviMenuMouseLevel::`scalar deleting destructor'

// At this depth the end of an item in a template (davi_array.h) stays a call of the deleting destructor. The compiler
// makes the templates at the end of the file, so that is where the depth counts.
#pragma inline_depth(3)
