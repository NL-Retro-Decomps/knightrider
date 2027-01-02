// Lookups by name, a mark that is moved over a list, and a few checks. CVehicleUpdateState and
// CVehicleParticleSystemAdapter are the game's names (from its RTTI) and are not declared here; the names below are
// ours.

#include <string.h>

#include "davi_rc_ptr.h"
#include "davi_rc.h"
#include "davi_array.h"
#include "davi_string.h"

#pragma auto_inline(off)

class CUnk0x00502af0 { // twin_copies.cpp
public:
    CUnk0x00502af0();

    char m_unk0x00[9];
    bool m_both; // 0x09
    char m_unk0x0a[0x1c - 0x0a];
};

extern CUnk0x00502af0* g_unk0x0065bcc8;

inline CUnk0x00502af0* Unk0x0065bcc8Settings()
{
    if (!g_unk0x0065bcc8) {
        g_unk0x0065bcc8 = new CUnk0x00502af0;
    }
    return g_unk0x0065bcc8;
}

class CUnkPaired {
public:
    bool Unk0x00511b10();
    bool Unk0x00511b70();
    int Unk0x00511f70();

    char m_unk0x00[0x10];
    void* m_first;  // 0x10
    void* m_second; // 0x14
    void* m_third;  // 0x18
};

struct CUnkShapeCounts {
    char m_unk0x00[8];
    unsigned short m_count; // 0x08
};

struct CUnkCountedShape {
    char m_unk0x00[0xe8];
    CUnkShapeCounts* m_counts; // 0xe8
};

// FUNCTION: KNIGHTRIDER 0x00511b70
bool CUnkPaired::Unk0x00511b70()
{
    int first = static_cast<CUnkCountedShape*>(m_first)->m_counts->m_count;
    int third = static_cast<CUnkCountedShape*>(m_third)->m_counts->m_count;
    if (Unk0x0065bcc8Settings()->m_both && first != static_cast<CUnkCountedShape*>(m_second)->m_counts->m_count) {
        return false;
    }
    return first == third ? true : false;
}

// FUNCTION: KNIGHTRIDER 0x00511b10
bool CUnkPaired::Unk0x00511b10()
{
    if (!m_first) {
        return false;
    }
    if (Unk0x0065bcc8Settings()->m_both && !m_second) {
        return false;
    }
    return m_third ? true : false;
}

// FUNCTION: KNIGHTRIDER 0x00511f70
int CUnkPaired::Unk0x00511f70()
{
    if (Unk0x00511b10() && Unk0x00511b70()) {
        return 1;
    }
    return 0;
}

class CUnkSwitched {
public:
    void Unk0x0050a800(bool p_on); // leaf_methods_elements.cpp

    char m_unk0x00[0x10];
    int m_kind; // 0x10
};

class CUnkSwitchedList {
public:
    void Unk0x00514a50(int p_kind, bool p_on);

    CUnkSwitched** m_items; // 0x00
    int m_count;            // 0x04
};

// FUNCTION: KNIGHTRIDER 0x00514a50
void CUnkSwitchedList::Unk0x00514a50(int p_kind, bool p_on)
{
    for (int i = 0; i < m_count; i++) {
        if (p_kind == m_items[i]->m_kind) {
            m_items[i]->Unk0x0050a800(p_on);
        }
    }
}

struct CUnkNamedEntry {
    char m_unk0x00[0x18];
    DaviString m_name; // 0x18

    bool Is(const DaviString& p_name) const { return m_name.CompareNoCase(p_name) == 0; }
};

class CUnkNamedEntries {
public:
    int Unk0x00515cd0(const DaviString& p_name);

    CUnkNamedEntry** m_items; // 0x00
    int m_count;              // 0x04
};

// FUNCTION: KNIGHTRIDER 0x00515cd0
int CUnkNamedEntries::Unk0x00515cd0(const DaviString& p_name)
{
    for (int i = 0; i < m_count; i++) {
        if (m_items[i]->Is(p_name)) {
            return i;
        }
    }
    return -1;
}

class CUnkKeptObject {
public:
    virtual ~CUnkKeptObject();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkKeptHandle {
    void operator=(CUnkKeptObject* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }

    CUnkKeptObject* m_object;
};

struct CUnkNodeKind {
    const char* m_name;
    const CUnkNodeKind* m_base;
};

// A node of the engine's tree, as far as the walk shows it.
class CUnkWalkedNode {
public:
    virtual void V00();
    virtual const CUnkNodeKind* GetType() const; // vtable+0x04

    bool IsKindOf(const void* p_type) const
    {
        for (const CUnkNodeKind* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }

    int m_refs; // 0x04
    char m_unk0x08[0xe4 - 0x08];
    CUnkWalkedNode** m_children; // 0xe4: of a group
    int m_unk0xe8;
    unsigned int m_count; // 0xec
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp

static inline CUnkWalkedNode* CastGroup(CUnkWalkedNode* p_node)
{
    return p_node ? (p_node->IsKindOf(&g_unk0x0065cdb0) ? p_node : 0) : 0;
}

class CUnk0x004820c0 {
public:
    int Unk0x004820c0(); // trivial_methods.cpp: the name
};

class CUnkFreedItem {
public:
    virtual ~CUnkFreedItem();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// The row of davi_array.h, but its room is worked out in place here and Reserve is called.
template <>
class DaviArray<CDaviRCPtr<CUnkFreedItem> > {
public:
    void Reserve(int p_capacity); // 0x00490420, leaf_methods_three.cpp

    __forceinline int NextCapacity(int p_needed) const
    {
        int extra = m_count > 1 ? m_count : 1;
        int capacity = m_count + extra;
        if (capacity > 0x1fffffff) {
            capacity = 0x1fffffff;
        }
        return capacity;
    }
    void Add(const CDaviRCPtr<CUnkFreedItem>& p_item)
    {
        if (m_count + 1 > m_capacity) {
            Reserve(NextCapacity(m_count + 1));
        }
        new (m_items + m_count) CDaviRCPtr<CUnkFreedItem>(p_item);
        m_count++;
    }

    CDaviRCPtr<CUnkFreedItem>* m_items; // 0x00
    int m_count;                        // 0x04
    int m_capacity;                     // 0x08
};

// An entry of the keeper: a row of the objects with its name.
struct CUnkEntryRow {
    char m_unk0x00[8];
    DaviArray<CDaviRCPtr<CUnkFreedItem> > m_objects; // 0x08
};

class CUnkKeeper {
public:
    void Unk0x00515d70(CUnkKeptObject* p_object);
    void Unk0x00515e70(CUnkKeptObject* p_object);

    char m_unk0x00[0x0c];
    bool m_changed; // 0x0c
    char m_unk0x0d[0x14 - 0x0d];
    CUnkKeptHandle m_object; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x00515d70
void CUnkKeeper::Unk0x00515d70(CUnkKeptObject* p_object)
{
    DaviString name(reinterpret_cast<const char*>(reinterpret_cast<CUnk0x004820c0*>(p_object)->Unk0x004820c0()));
    int index = reinterpret_cast<CUnkNamedEntries*>(this)->Unk0x00515cd0(name);
    if (index >= 0) {
        CDaviRCPtr<CUnkFreedItem> kept(reinterpret_cast<CUnkFreedItem*>(p_object));
        reinterpret_cast<DaviArray<CUnkEntryRow*>*>(this)->operator[](index)->m_objects.Add(kept);
    }
    CUnkWalkedNode* node = reinterpret_cast<CUnkWalkedNode*>(p_object);
    for (unsigned int i = 0; i < node->m_count; i++) {
        CUnkWalkedNode* group = CastGroup(node->m_children[i]);
        if (group) {
            Unk0x00515d70(reinterpret_cast<CUnkKeptObject*>(group));
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x00515e70
void CUnkKeeper::Unk0x00515e70(CUnkKeptObject* p_object)
{
    Unk0x00515d70(p_object);
    m_object = p_object;
    m_changed = true;
}

class CUnk0x00515680 {
public:
    void Unk0x00515680(int p_value);
};

class CUnk0x00515640 {
public:
    void Unk0x00515640(int p_value);
};

class CUnkLimitUser {
public:
    void Unk0x005154d0(int p_value);
    void Unk0x005155e0(int p_value);
    void Unk0x00515610(int p_value);
};

class CUnkUpdated {
public:
    void Unk0x005156d0(int p_value);
};

// FUNCTION: KNIGHTRIDER 0x005156d0
void CUnkUpdated::Unk0x005156d0(int p_value)
{
    reinterpret_cast<CUnk0x00515680*>(this)->Unk0x00515680(p_value);
    reinterpret_cast<CUnk0x00515640*>(this)->Unk0x00515640(p_value);
    reinterpret_cast<CUnkLimitUser*>(this)->Unk0x005154d0(p_value);
    reinterpret_cast<CUnkLimitUser*>(this)->Unk0x005155e0(p_value);
    reinterpret_cast<CUnkLimitUser*>(this)->Unk0x00515610(p_value);
}

class CUnkShapeList {
public:
    void Unk0x00515c70(int p_index); // leaf_methods_five.cpp
};

class CUnkShapeLists {
public:
    void Unk0x00515d20(int p_index, CUnkKeptObject* p_object);

    CUnkShapeList** m_items; // 0x00
    int m_count;             // 0x04
    char m_unk0x08[4];
    bool m_changed; // 0x0c
    char m_unk0x0d[3];
    int m_current; // 0x10
};

// FUNCTION: KNIGHTRIDER 0x00515d20
void CUnkShapeLists::Unk0x00515d20(int p_index, CUnkKeptObject* p_object)
{
    if (!m_changed) {
        reinterpret_cast<CUnkKeeper*>(this)->Unk0x00515e70(p_object);
    }
    if (m_current != p_index) {
        m_current = p_index;
        for (int i = 0; i < m_count; i++) {
            m_items[i]->Unk0x00515c70(m_current);
        }
    }
}

struct CUnkShapeSource {
    char m_unk0x00[0x94];
    bool m_has; // 0x94
    char m_unk0x95[3];
    CUnkKeptObject* m_object; // 0x98

    CUnkKeptObject* Object() const { return m_has ? m_object : 0; }
};

class CUnkShapeShower {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void Unk0x0c(int p_index);

    void Unk0x00516050(int p_index);

    char m_unk0x04[4];
    int m_lists[6]; // 0x08
    int m_shown;    // 0x20
    char m_unk0x24[0x34 - 0x24];
    CUnkShapeSource* m_source; // 0x34
};

// FUNCTION: KNIGHTRIDER 0x00516050
void CUnkShapeShower::Unk0x00516050(int p_index)
{
    if (p_index != m_shown) {
        m_shown = p_index;
        reinterpret_cast<CUnkShapeLists*>(m_lists)->Unk0x00515d20(p_index, m_source->Object());
        Unk0x0c(p_index);
    }
}

class CUnkRttiType {
public:
    const char* m_name;         // 0x00
    const CUnkRttiType* m_base; // 0x04
};

class CUnkRttiObject {
public:
    virtual void v00();
    virtual const CUnkRttiType* GetType() const; // vtable+0x04

    bool IsKindOf(const CUnkRttiType* p_type) const
    {
        for (const CUnkRttiType* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }
};

extern int g_unk0x0065cdb0; // name_links.cpp: the type records
extern int g_unk0x0065cea8;

extern int g_unk0x0065c958;

class CUnkKindObject;
CUnkKindObject* Unk0x0048e5a0(CUnkKindObject* p_object, const char* p_name, int p_exact); // leaf_methods_three.cpp

int CompareText(const char* p_a, const char* p_b, int p_exact);

struct CUnkRttiBranch {
    char m_unk0x00[0xe4];
    CUnkKindObject** m_children; // 0xe4
    int m_unk0xe8;
    unsigned int m_count; // 0xec
};

inline CUnkRttiObject* AsKind(CUnkRttiObject* p_object, const void* p_type)
{
    return p_object ? (p_object->IsKindOf(static_cast<const CUnkRttiType*>(p_type)) ? p_object : 0) : 0;
}

// Looks for a name in a node and in what is below it.
// FUNCTION: KNIGHTRIDER 0x0048e630
CUnkRttiObject* Unk0x0048e630(int p_unk0, int p_unk1, int p_unk2)
{
    CUnkRttiObject* object = AsKind(reinterpret_cast<CUnkRttiObject*>(p_unk0), &g_unk0x0065c958);
    const char* name = reinterpret_cast<const char*>(p_unk1);
    if (object) {
        if (!CompareText(reinterpret_cast<const char*>(reinterpret_cast<CUnk0x004820c0*>(object)->Unk0x004820c0()),
                name, p_unk2)) {
            return object;
        }
        CUnkRttiBranch* branch = reinterpret_cast<CUnkRttiBranch*>(AsKind(object, &g_unk0x0065cdb0));
        if (branch) {
            for (unsigned int i = 0; i < branch->m_count; i++) {
                CUnkKindObject* child = branch->m_children[i];
                CUnkKindObject* found = Unk0x0048e5a0(child, name, p_unk2);
                if (found) {
                    return reinterpret_cast<CUnkRttiObject*>(found);
                }
            }
        }
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x00516e60
CUnkRttiObject* Unk0x00516e60(int p_unk0, int p_unk1)
{
    CUnkRttiObject* object = Unk0x0048e630(p_unk0, p_unk1, 0);
    return object ? (object->IsKindOf(reinterpret_cast<const CUnkRttiType*>(&g_unk0x0065cdb0)) ? object : 0) : 0;
}

// FUNCTION: KNIGHTRIDER 0x00516eb0
CUnkRttiObject* Unk0x00516eb0(int p_unk0, int p_unk1)
{
    CUnkRttiObject* object = Unk0x0048e630(p_unk0, p_unk1, 0);
    return object ? (object->IsKindOf(reinterpret_cast<const CUnkRttiType*>(&g_unk0x0065cea8)) ? object : 0) : 0;
}
