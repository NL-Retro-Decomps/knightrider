// Loading an object that has to be a group of the scene graph. All names are ours.

#include "davi_rc_ptr.h"
#include "davi_string.h"

struct CUnkRtti {
    const char* m_name; // 0x00
    CUnkRtti* m_base;   // 0x04
};

// Counted like a CDaviRC, but the release leaves the count alone before the delete.
class CUnkKindObject {
public:
    virtual ~CUnkKindObject();
    virtual const CUnkRtti* GetKind() const; // 0x04

    void AddRef() { m_refs++; }
    __forceinline void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkFreedItem : public CUnkKindObject {};

class CUnkLoadSource {
public:
    CUnkFreedItem* Unk0x0058be40(); // leaf_methods_three.cpp
};

// The holder whose destructor is in target_settings.cpp.
class CUnkHullPartPtr {
public:
    CUnkHullPartPtr(CUnkFreedItem* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkHullPartPtr();

    CUnkFreedItem* m_object;
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp
extern int g_unk0x0065d208; // how the next object is loaded

static inline CDaviRCPtr<CUnkFreedItem> LoadWhole(CUnkLoadSource* p_source)
{
    int before = g_unk0x0065d208;
    g_unk0x0065d208 = 1;
    CUnkHullPartPtr loaded = p_source->Unk0x0058be40();
    g_unk0x0065d208 = before;
    return loaded.m_object;
}

static inline bool IsKindIn(const CUnkKindObject* p_object, const void* p_kind)
{
    for (const CUnkRtti* kind = p_object->GetKind(); kind; kind = kind->m_base) {
        if (kind == p_kind) {
            return true;
        }
    }
    return false;
}

static inline CUnkFreedItem* CastKind(const void* p_kind, CUnkFreedItem* p_object)
{
    return p_object ? (IsKindIn(p_object, p_kind) ? p_object : 0) : 0;
}

// A reader of scene files, of the engine. Its functions are only declared.
class CUnkStream {
public:
    CUnkStream();
    ~CUnkStream();
    bool Unk0x0059a450(const char* p_path);

    char m_unk0x00[0x54];
    CUnkFreedItem** m_objects; // 0x54
    int m_unk0x58;
    unsigned int m_count;      // 0x5c
    char m_unk0x60[0x98 - 0x60];

    CUnkFreedItem* First() const
    {
        CUnkFreedItem* first = 0;
        if (m_count > 0) {
            first = m_objects[0];
        }
        return first;
    }
};

// GLOBAL: KNIGHTRIDER 0x0065d05c
int g_unk0x0065d05c;
// GLOBAL: KNIGHTRIDER 0x0065d0c8
bool g_unk0x0065d0c8;

class CUnkGroupOwner {
public:
    CDaviRCPtr<CUnkFreedItem> Unk0x00488c30();

    char m_unk0x00[0x0c];
    CUnkLoadSource* m_source; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x0048e8b0
CDaviRCPtr<CUnkFreedItem> Unk0x0048e8b0(CUnkLoadSource* p_source)
{
    CDaviRCPtr<CUnkFreedItem> loaded = LoadWhole(p_source);
    CDaviRCPtr<CUnkFreedItem> group = CastKind(&g_unk0x0065cdb0, loaded.Get());
    return group;
}

// FUNCTION: KNIGHTRIDER 0x00488c30
CDaviRCPtr<CUnkFreedItem> CUnkGroupOwner::Unk0x00488c30()
{
    CDaviRCPtr<CUnkFreedItem> loaded = LoadWhole(m_source);
    CDaviRCPtr<CUnkFreedItem> group = CastKind(&g_unk0x0065cdb0, loaded.Get());
    return group;
}

// FUNCTION: KNIGHTRIDER 0x00488fd0
CDaviRCPtr<CUnkFreedItem> Unk0x00488fd0(const DaviString& p_path)
{
    CUnkStream stream;
    g_unk0x0065d05c = 0;
    g_unk0x0065d0c8 = false;
    if (!stream.Unk0x0059a450(p_path.Text())) {
        return 0;
    }
    CDaviRCPtr<CUnkFreedItem> loaded = stream.First();
    return loaded;
}

// FUNCTION: KNIGHTRIDER 0x00489070
CDaviRCPtr<CUnkFreedItem> Unk0x00489070(const DaviString& p_path)
{
    CUnkStream stream;
    g_unk0x0065d05c = 0;
    g_unk0x0065d0c8 = false;
    if (!stream.Unk0x0059a450(p_path.Text())) {
        return 0;
    }
    CDaviRCPtr<CUnkFreedItem> group = stream.m_count > 0 ? CastKind(&g_unk0x0065cdb0, stream.m_objects[0]) : 0;
    return group;
}
