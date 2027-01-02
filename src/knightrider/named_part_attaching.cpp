// A named part is loaded from a scene file and hung under a parent. All names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#include <string.h>

struct CUnkRtti {
    const char* m_name; // 0x00
    CUnkRtti* m_base;   // 0x04
};

// Counted like a CDaviRC, but the release leaves the count alone before the delete.
class CUnkKindObject {
public:
    virtual ~CUnkKindObject();
    virtual const CUnkRtti* GetKind() const; // 0x04
    virtual void v08(), v0c(), v10(), v14(), v18(), v1c(), v20(), v24(), v28(), v2c(), v30(), v34(), v38(), v3c();
    virtual void v40(), v44(), v48(), v4c(), v50(), v54(), v58(), v5c(), v60(), v64(), v68(), v6c(), v70(), v74();
    virtual void v78(), v7c(), v80(), v84(), v88(), v8c(), v90(), v94(), v98();
    virtual void Attach(CUnkKindObject* p_child, int p_unk); // 0x9c

    void AddRef() { m_refs++; }
    __forceinline void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkWalked;

class CUnkWalker {
public:
    bool Unk0x0043abd0(const CUnkWalked* p_sought); // tiny_calls.cpp: is it of the kind
};

class CUnkSceneNode {
public:
    void Unk0x0056af70(float p_time, bool p_unk); // phantom_follow.cpp
};

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b1f0(); // leaf_methods_three.cpp
    void Unk0x0056b5b0(); // leaf_methods_three.cpp
};

#pragma auto_inline(off)

// A reader of scene files, of the engine.
class CUnkStream {
public:
    CUnkStream();
    ~CUnkStream();
    bool Unk0x0059a450(const char* p_path);

    char m_unk0x00[0x54];
    CUnkKindObject** m_objects; // 0x54
    char m_unk0x58[0x98 - 0x58];
};

extern int g_unk0x0065c958; // the type of the objects that have a name, of named_part_loading.cpp
extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp
extern int g_unk0x0065d05c; // of group_loads.cpp
extern bool g_unk0x0065d0c8;

CUnkKindObject* Unk0x0048e5a0(CUnkKindObject* p_object, const char* p_name, int p_exact); // leaf_methods_three.cpp

static inline bool IsKindIn(const CUnkKindObject* p_object, const void* p_kind)
{
    for (const CUnkRtti* kind = p_object->GetKind(); kind; kind = kind->m_base) {
        if (kind == p_kind) {
            return true;
        }
    }
    return false;
}

static inline CUnkKindObject* CastKind(const void* p_kind, CUnkKindObject* p_object)
{
    return p_object ? (IsKindIn(p_object, p_kind) ? p_object : 0) : 0;
}

static inline CUnkKindObject* CastNamed(CUnkKindObject* p_object)
{
    return p_object ? (reinterpret_cast<CUnkWalker*>(p_object)->Unk0x0043abd0(
                           reinterpret_cast<const CUnkWalked*>(&g_unk0x0065c958))
                           ? p_object
                           : 0)
                    : 0;
}

static inline CUnkKindObject* FindNamed(CUnkKindObject* p_object, const DaviString& p_name)
{
    const char* name = p_name.Text();
    return Unk0x0048e5a0(CastNamed(p_object), name, 0);
}

// FUNCTION: KNIGHTRIDER 0x0048e130
bool Unk0x0048e130(const DaviString& p_path, CDaviRCPtr<CUnkKindObject> p_parent, const DaviString& p_name,
                   CDaviRCPtr<CUnkKindObject>& p_part)
{
    CUnkStream stream;
    g_unk0x0065d05c = 0;
    g_unk0x0065d0c8 = false;
    if (!stream.Unk0x0059a450(p_path.Text())) {
        return false;
    }
    CUnkKindObject* found = FindNamed(stream.m_objects[0], p_name);
    if (!found) {
        return false;
    }
    p_part = CastKind(&g_unk0x0065cdb0, found);
    if (p_parent.Get()) {
        p_parent->Attach(p_part.Get(), 0);
    }
    reinterpret_cast<CUnkSceneNodeTimer*>(p_part.Get())->Unk0x0056b5b0();
    reinterpret_cast<CUnkSceneNodeTimer*>(p_part.Get())->Unk0x0056b1f0();
    reinterpret_cast<CUnkSceneNode*>(p_part.Get())->Unk0x0056af70(0.0f, true);
    return true;
}

// The row of loaded files grows through the calls that the linker kept under other item types
// (ini_file.cpp).
struct IniSection;
struct IniEntry;

template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const;
};

template <>
class DaviArray<IniEntry*> {
public:
    void Reserve(int p_capacity);
};

class CUnkLoadedFile : public CUnkStream {
public:
    const DaviString& Path() const { return m_path; }

    DaviString m_path; // 0x98
};

class CUnkFileList {
public:
    void Add(CUnkLoadedFile* p_file)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<IniEntry*>*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count) CUnkLoadedFile*(p_file);
        m_count++;
    }

    CUnkLoadedFile** m_items; // 0x00
    int m_count;              // 0x04
    int m_capacity;           // 0x08
};

class CUnkFileCache {
public:
    CDaviRCPtr<CUnkKindObject> Unk0x00489140(const DaviString& p_path, DaviString p_name);

    CUnkLoadedFile* Find(const DaviString& p_path) const
    {
        for (int i = 0; i < m_files.m_count; i++) {
            if (strcmpi(m_files.m_items[i]->Path().Text(), p_path.Text()) == 0) {
                return m_files.m_items[i];
            }
        }
        return 0;
    }

    char m_unk0x00[8];
    CUnkFileList m_files; // 0x08
};

// Gives the named part of a scene file, which is read only once.
// FUNCTION: KNIGHTRIDER 0x00489140
CDaviRCPtr<CUnkKindObject> CUnkFileCache::Unk0x00489140(const DaviString& p_path, DaviString p_name)
{
    CUnkLoadedFile* file = Find(p_path);
    if (!file) {
        file = new CUnkLoadedFile;
        file->m_path = p_path;
        m_files.Add(file);
        g_unk0x0065d05c = 0;
        g_unk0x0065d0c8 = false;
        if (!file->Unk0x0059a450(p_path.Text())) {
            return CDaviRCPtr<CUnkKindObject>();
        }
    }
    const char* name = p_name.Text();
    CDaviRCPtr<CUnkKindObject> part(
        Unk0x0048e5a0(CastKind(&g_unk0x0065c958, file->m_objects[0]), name, 0));
    return part;
}

class CUnkSceneRoot;

class CUnkCarrier : public CDaviRC {
public:
    void Unk0x0048a150(CUnkSceneRoot* p_scene); // leaf_methods_three.cpp

    CUnkKindObject* m_node; // 0x08
};

// Loads a scene file and hangs its root node in the carrier.
// FUNCTION: KNIGHTRIDER 0x004a5180
bool Unk0x004a5180(const DaviString& p_path, CDaviRCPtr<CUnkCarrier> p_carrier, DaviString& p_error)
{
    CUnkStream stream;
    g_unk0x0065d05c = 0;
    g_unk0x0065d0c8 = false;
    if (!stream.Unk0x0059a450(p_path.Text())) {
        p_error = DaviString::Format("Cannot load file %s (error %d, [%s])", p_path.Text(), g_unk0x0065d05c,
                                     &g_unk0x0065d0c8);
    }
    else if (stream.m_objects[0] && IsKindIn(stream.m_objects[0], &g_unk0x0065cdb0)) {
        CUnkKindObject* object = stream.m_objects[0];
        CUnkKindObject* node =
            object ? (reinterpret_cast<CUnkWalker*>(object)->Unk0x0043abd0(
                          reinterpret_cast<const CUnkWalked*>(&g_unk0x0065cdb0))
                          ? object
                          : 0)
                   : 0;
        if (!p_carrier->m_node) {
            p_carrier->Unk0x0048a150(reinterpret_cast<CUnkSceneRoot*>(node));
        }
        else {
            p_carrier->m_node->Attach(node, 0);
        }
        reinterpret_cast<CUnkSceneNode*>(p_carrier->m_node)->Unk0x0056af70(0.0f, true);
        reinterpret_cast<CUnkSceneNodeTimer*>(p_carrier->m_node)->Unk0x0056b1f0();
        reinterpret_cast<CUnkSceneNodeTimer*>(p_carrier->m_node)->Unk0x0056b5b0();
        return true;
    }
    else {
        p_error = DaviString::Format("Cannot load file %s; object[0] is not a NiNode", p_path.Text());
    }
    return false;
}

// The reader is the engine's; only its names are needed here.
// STUB: KNIGHTRIDER 0x00599640
CUnkStream::CUnkStream()
{
}

// STUB: KNIGHTRIDER 0x0059a450
bool CUnkStream::Unk0x0059a450(const char* p_path)
{
    return false;
}

class CUnk0x00412db0 {
public:
    void* Unk0x00412db0(); // trivial_methods.cpp
};

class CUnkPickedCarCounted {
public:
    bool Unk0x0049f090(void* p_path);
};

// FUNCTION: KNIGHTRIDER 0x0049f090
bool CUnkPickedCarCounted::Unk0x0049f090(void* p_path)
{
    DaviString error;
    return Unk0x004a5180(*static_cast<const DaviString*>(p_path),
        *static_cast<CDaviRCPtr<CUnkCarrier>*>(reinterpret_cast<CUnk0x00412db0*>(this)->Unk0x00412db0()), error);
}
