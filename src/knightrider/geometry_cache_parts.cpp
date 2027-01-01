// Gives a named part of a scene file and remembers it, so that the next one is a copy. The class is CDaviNiGeometryCache
// in the program's RTTI (table 0x00610db4); all names here are ours. geometry_cache_end.cpp has its destructor, under
// the name CUnkObject0x00488e60. CUnkPartCache and CUnkFileCache are both this one object: 0x004892c0 calls 0x00489140
// with its own this. The files that are kept are in a row at 0x08.

#include "davi_array.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#include <string.h>

class CDaviGameState;

// The linker folded the equal copy constructors of counted pointers into one (0x004b4340).
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

    CDaviGameState* m_object;
};

// A node of a scene.
class CUnkOwnCounted {
public:
    virtual ~CUnkOwnCounted();
    virtual void v04(), v08(), v0c(), v10(), v14(), v18(), v1c(), v20(), v24(), v28(), v2c(), v30(), v34(), v38();
    virtual void v3c(), v40(), v44(), v48(), v4c(), v50(), v54(), v58(), v5c();
    virtual void Update(float p_time, int p_unk); // 0x60
    virtual void v64(), v68(), v6c(), v70(), v74(), v78(), v7c(), v80(), v84(), v88(), v8c(), v90(), v94(), v98();
    virtual void Attach(CUnkOwnCounted* p_child, int p_unk); // 0x9c

    void AddRef() { m_refCount++; }
    // The release, as in node_iterators.cpp.
    void Unk0x00403d90()
    {
        if (--m_refCount == 0) {
            delete this;
        }
    }

    int m_refCount; // 0x04
};

class NiNode;
class CUnkGraphicalNode;

template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // 0x00490050
    CDaviRCPtr(const CDaviRCPtr<NiNode>& p_other) : m_object(p_other.m_object) {}
    ~CDaviRCPtr()
    {
        if (m_object) {
            m_object->Unk0x00403d90();
        }
    }

    CUnkOwnCounted* Get() const { return m_object; }
    CUnkOwnCounted* operator->() const { return m_object; }

    CUnkOwnCounted* m_object;
};

struct CUnkPart {
    CUnkPart() : m_object(0) {}
    CUnkPart(CUnkOwnCounted* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkPart()
    {
        if (m_object) {
            m_object->Unk0x00403d90();
        }
    }
    void operator=(const CUnkPart& p_other)
    {
        if (p_other.m_object) {
            p_other.m_object->AddRef();
        }
        if (m_object) {
            m_object->Unk0x00403d90();
        }
        m_object = p_other.m_object;
    }

    CUnkOwnCounted* Get() const { return m_object; }
    CUnkOwnCounted* operator->() const { return m_object; }

    CUnkOwnCounted* m_object;
};

// The classes that the functions have in the files that hold them. All their pointers are CUnkPart here.
class CUnkKindObject;
class CUnkFreedItem;
struct CUnkShapePointer;
struct CUnkWalked;

typedef CDaviRCPtr<CDaviGameState> CUnkPassedPart;

bool Unk0x0048e130(const DaviString& p_path, CDaviRCPtr<CUnkKindObject> p_parent, const DaviString& p_name,
    CDaviRCPtr<CUnkKindObject>& p_part); // named_part_attaching.cpp
typedef bool (*CUnkPartLoad)(const DaviString& p_path, CUnkPassedPart p_parent, const DaviString& p_name,
    CDaviRCPtr<CUnkGraphicalNode>& p_part);

int Unk0x00489d50(CUnkShapePointer p_node, int p_kind, bool p_unk); // scene_effect_changing.cpp
typedef int (*CUnkPartChange)(CUnkPassedPart p_part, int p_kind, bool p_unk);

CDaviRCPtr<CUnkFreedItem> Unk0x00488e90(const DaviString& p_path, DaviString p_name); // named_part_loading.cpp
typedef CUnkPart (*CUnkPartRead)(const DaviString& p_path, DaviString p_name);

class CUnkFileCache {
public:
    CDaviRCPtr<CUnkKindObject> Unk0x00489140(const DaviString& p_path, DaviString p_name); // named_part_attaching.cpp
};
typedef CUnkPart (CUnkFileCache::*CUnkPartFind)(const DaviString& p_path, DaviString p_name);

class CUnkGroupOwner {
public:
    CDaviRCPtr<CUnkFreedItem> Unk0x00488c30(); // group_loads.cpp: makes a copy
};

// The place for the copy that 0x00488c30 makes. The original reads it from there and not through the returned address, so
// the function is called here as one that fills it.
struct CUnkMadePart {
    CUnkMadePart() {}
    ~CUnkMadePart()
    {
        if (m_object) {
            m_object->Unk0x00403d90();
        }
    }

    CUnkOwnCounted* m_object;
};
typedef void (CUnkGroupOwner::*CUnkPartCopyTo)(CUnkMadePart* p_made);

class CUnkWalker {
public:
    bool Unk0x0043abd0(const CUnkWalked* p_sought); // tiny_calls.cpp: is it of the kind
};

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b1f0(); // leaf_methods_three.cpp
    void Unk0x0056b5b0(); // leaf_methods_three.cpp
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp

// The pointer of a record: its constructor and its destructor are calls.
class CUnkHullPartPtr {
public:
    __forceinline CUnkHullPartPtr() : m_pointer(0) {}
    ~CUnkHullPartPtr(); // 0x00490a00

    CUnkPart& Part() { return reinterpret_cast<CUnkPart&>(*this); }

    CDaviRCPtr<NiNode> m_pointer;
};

struct CUnkCacheRecord {
    DaviString m_path;      // 0x00
    DaviString m_name;      // 0x04
    DaviString m_look;      // 0x08
    CUnkHullPartPtr m_part; // 0x0c
};

struct CUnkThreeNames;

class CUnkThreeNamesRows {
public:
    void Unk0x00490070(const CUnkThreeNames& p_item); // record_copies.cpp

    CUnkCacheRecord* m_items; // 0x00
    int m_count;              // 0x04
    int m_capacity;           // 0x08
};

class CUnkPartCache {
public:
    bool Unk0x004892c0(const DaviString& p_path, CDaviRCPtr<NiNode> p_parent, const DaviString& p_name,
        CDaviRCPtr<CUnkGraphicalNode>& p_part, DaviString p_look, bool p_unk);

    char m_unk0x00[0x14];
    bool m_keepFiles;             // 0x14: the files that were read are kept too
    bool m_off;                   // 0x15
    CUnkThreeNamesRows m_records; // 0x18
};

static inline CUnkOwnCounted* CastGroup(CUnkOwnCounted* p_object)
{
    return p_object ? (reinterpret_cast<CUnkWalker*>(p_object)->Unk0x0043abd0(
                           reinterpret_cast<const CUnkWalked*>(&g_unk0x0065cdb0))
                           ? p_object
                           : 0)
                    : 0;
}

// Puts a copy of the named part in p_part and attaches it to the parent. With m_off the part is read from the file every
// time. Gives false when the file has no such group.
// Quirks of the original: p_unk asks for the change by 0x00489d50 but is not compared in the search, so the change is
// made only when the part is first read, and later callers get a copy of that part whatever they pass. With m_off the
// change is asked for even when the loading failed.
// Does not match yet: at the early return without a group the original calls 0x00403d90 for the loaded part and for the
// parent, here both releases are put in place. Which releases the compiler puts in place depends on how many small
// functions are used before them; the use of Get() and -> was found by trying forms.
// FUNCTION: KNIGHTRIDER 0x004892c0
bool CUnkPartCache::Unk0x004892c0(const DaviString& p_path, CDaviRCPtr<NiNode> p_parent, const DaviString& p_name,
    CDaviRCPtr<CUnkGraphicalNode>& p_part, DaviString p_look, bool p_unk)
{
    if (m_off) {
        bool made = reinterpret_cast<CUnkPartLoad>(Unk0x0048e130)(
            p_path, reinterpret_cast<const CUnkPassedPart&>(p_parent), p_name, p_part);
        if (p_unk) {
            reinterpret_cast<CUnkPartChange>(Unk0x00489d50)(reinterpret_cast<const CUnkPassedPart&>(p_part), 6, true);
        }
        return made;
    }
    CUnkPart loaded;
    int index = -1;
    for (int i = 0; i < m_records.m_count; i++) {
        if (m_records.m_items[i].m_path.CompareNoCase(p_path) == 0
            && m_records.m_items[i].m_name.CompareNoCase(p_name) == 0
            && m_records.m_items[i].m_look.CompareNoCase(p_look) == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        if (m_keepFiles) {
            loaded = (reinterpret_cast<CUnkFileCache*>(this)->*reinterpret_cast<CUnkPartFind>(
                          &CUnkFileCache::Unk0x00489140))(p_path, p_name);
        }
        else {
            loaded = reinterpret_cast<CUnkPartRead>(Unk0x00488e90)(p_path, p_name);
        }
        CUnkPart group(CastGroup(loaded.Get()));
        if (!group.Get()) {
            return false;
        }
        if (p_unk) {
            reinterpret_cast<CUnkPartChange>(Unk0x00489d50)(reinterpret_cast<const CUnkPassedPart&>(group), 6, true);
        }
        CUnkCacheRecord record;
        record.m_name = p_name;
        record.m_path = p_path;
        record.m_part.Part() = group;
        record.m_look = p_look;
        m_records.Unk0x00490070(reinterpret_cast<const CUnkThreeNames&>(record));
        index = m_records.m_count - 1;
    }
    CUnkPart& part = reinterpret_cast<CUnkPart&>(p_part);
    {
        CUnkMadePart made;
        (reinterpret_cast<CUnkGroupOwner*>(&m_records.m_items[index])
                ->*reinterpret_cast<CUnkPartCopyTo>(&CUnkGroupOwner::Unk0x00488c30))(&made);
        part = reinterpret_cast<const CUnkPart&>(made);
    }
    if (p_parent.Get()) {
        p_parent->Attach(part.Get(), 0);
    }
    reinterpret_cast<CUnkSceneNodeTimer*>(part.Get())->Unk0x0056b5b0();
    reinterpret_cast<CUnkSceneNodeTimer*>(part.Get())->Unk0x0056b1f0();
    part->Update(0.0f, 1);
    return true;
}
