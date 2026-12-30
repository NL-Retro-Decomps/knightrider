// Loading a scene file and finding the part of it that has a name. All names are ours.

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

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp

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

CDaviRCPtr<CUnkFreedItem> Unk0x00488fd0(const DaviString& p_path); // group_loads.cpp

// GLOBAL: KNIGHTRIDER 0x0065c958
int g_unk0x0065c958; // the type of the objects that have a name

class CUnk0x004820c0 {
public:
    int Unk0x004820c0(); // trivial_methods.cpp: the name
};

int CompareText(const char* p_a, const char* p_b, int p_exact);                           // text_util.cpp
CUnkKindObject* Unk0x0048e5a0(CUnkKindObject* p_object, const char* p_name, int p_exact); // leaf_methods_three.cpp

class CUnkNamedBranch : public CUnkFreedItem {
public:
    char m_unk0x08[0xe4 - 0x08];
    CUnkKindObject** m_children; // 0xe4
    int m_unk0xe8;
    unsigned int m_size; // 0xec
};

struct CUnkWalked;

class CUnkWalker {
public:
    bool Unk0x0043abd0(const CUnkWalked* p_sought); // tiny_calls.cpp: is it of the kind
};

static inline const char* NameOf(CUnkKindObject* p_object)
{
    return reinterpret_cast<const char*>(reinterpret_cast<CUnk0x004820c0*>(p_object)->Unk0x004820c0());
}

// The first step of 0x0048e5a0, put in place.
static __forceinline CUnkKindObject* FindNamed(CUnkKindObject* p_object, const char* p_name, int p_exact)
{
    if (p_object) {
        if (!CompareText(NameOf(p_object), p_name, p_exact)) {
            return p_object;
        }
        CUnkNamedBranch* branch = static_cast<CUnkNamedBranch*>(
            reinterpret_cast<CUnkWalker*>(p_object)->Unk0x0043abd0(
                reinterpret_cast<const CUnkWalked*>(&g_unk0x0065cdb0))
                ? p_object
                : 0);
        if (branch) {
            for (unsigned int i = 0; i < branch->m_size; i++) {
                CUnkKindObject* found = Unk0x0048e5a0(branch->m_children[i], p_name, p_exact);
                if (found) {
                    return found;
                }
            }
        }
    }
    return 0;
}

static inline CDaviRCPtr<CUnkFreedItem> LoadNamed(const DaviString& p_path, const DaviString& p_name)
{
    CDaviRCPtr<CUnkFreedItem> loaded = Unk0x00488fd0(p_path);
    CUnkKindObject* found;
    if (loaded.Get()) {
        const char* text = p_name.Text();
        found = FindNamed(CastKind(&g_unk0x0065c958, loaded.Get()), text, 0);
    }
    else {
        found = 0;
    }
    return static_cast<CUnkFreedItem*>(found);
}

// FUNCTION: KNIGHTRIDER 0x00488e90
CDaviRCPtr<CUnkFreedItem> Unk0x00488e90(const DaviString& p_path, DaviString p_name)
{
    const CDaviRCPtr<CUnkFreedItem>& found = LoadNamed(p_path, p_name);
    return found;
}
