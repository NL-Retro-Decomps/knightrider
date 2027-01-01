// Finding the objects that a trigger tells about a hit. CDaviGameObjectTrigger, CFixedProperty and the other names with
// Davi are the game's (from its RTTI and its templates); the other names are ours.

#include "davi_rc_ptr.h"
#include "davi_string.h"

inline void* operator new(unsigned int, void* p_where)
{
    return p_where;
}

DaviString Unk0x0048e3d0(void* p_unk, const char* p_section, const char* p_key, const char* p_default); // scene_node_texts.cpp
void Unk0x0043ba00(DaviString* p_first, DaviString* p_last); // tiny_calls.cpp: destroys texts
void Unk0x004a88a0(const DaviString* p_first, const DaviString* p_last, DaviString* p_to); // tiny_calls2.cpp: assigns

// The row of davi_array.h, here without the bodies: the linker keeps the functions of ini_file.cpp and
// row_growth_and_walks.cpp.
template <class T>
class DaviArray {
public:
    void Reserve(int p_capacity);
    int NextCapacity(int p_needed) const;
};

struct IniSection;
struct CUnkAttachedPtr;
class CFixedProperty;
class CDaviGameState;

// The linker kept one copy of equal functions: this release (0x0043b940) and the copy below (0x004b4340).
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr();

    void* m_object;
};

template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

    CDaviGameState* m_object;
};

class CLeaf0x00401c60 {
public:
    int Unk0x00401c60(); // leaf_getters_100d.cpp: the number of uses
};

class CDaviObjectRefProp;

// An object, and the property by which others know it: as in ref_prop_on_demand.cpp.
class CDaviObjectWithRefProp {
public:
    virtual void Delete(int p_flags); // vtable+0x00: the deleting destructor

    void Unk0x004da6b0(); // ref_prop_on_demand.cpp: makes the property when there is none
    CDaviObjectRefProp* Prop()
    {
        Unk0x004da6b0();
        return m_prop;
    }

    CDaviObjectRefProp* m_prop; // 0x04
};

class CDaviObjectRefProp {
public:
    virtual ~CDaviObjectRefProp();

    int m_refs;                       // 0x04
    CDaviObjectWithRefProp* m_object; // 0x08
};

// A counted pointer to the property by which others know an object.
struct CUnkTargetRef {
    CUnkTargetRef(CDaviObjectRefProp* p_prop)
    {
        m_prop.m_object = p_prop;
        if (p_prop) {
            p_prop->m_refs++;
        }
    }
    CDaviObjectRefProp* Prop() const { return static_cast<CDaviObjectRefProp*>(m_prop.m_object); }

    CDaviRCPtr<CFixedProperty> m_prop;
};

// These have the object deleted when they go and only one other reference to it is left, as the pointers of
// dedicated_object_end.cpp do. LIKELY one class in the game: the original counts the references in place for the first
// pointer of 0x0052bad0 and through the function for the second.
struct CUnkTargetRefA : public CUnkTargetRef {
    CUnkTargetRefA(CDaviObjectRefProp* p_prop) : CUnkTargetRef(p_prop) {}
    ~CUnkTargetRefA()
    {
        CDaviObjectRefProp* prop = Prop();
        if (prop && prop->m_object && prop->m_object->m_prop && prop->m_object->m_prop->m_refs - 1 == 1) {
            prop->m_object->Delete(1);
        }
    }
};

struct CUnkTargetRefB : public CUnkTargetRef {
    CUnkTargetRefB(CDaviObjectRefProp* p_prop) : CUnkTargetRef(p_prop) {}
    ~CUnkTargetRefB()
    {
        CDaviObjectRefProp* prop = Prop();
        if (prop) {
            CDaviObjectWithRefProp* object = prop->m_object;
            if (object && reinterpret_cast<CLeaf0x00401c60*>(object)->Unk0x00401c60() == 1) {
                object->Delete(1);
            }
        }
    }
};

struct CUnkTargetRow {
    void Add(const CUnkTargetRef& p_item)
    {
        int needed = m_count + 1;
        if (needed > m_capacity) {
            int capacity = reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(needed);
            reinterpret_cast<DaviArray<CUnkAttachedPtr>*>(this)->Reserve(capacity);
        }
        new (m_items + m_count) CDaviRCPtr<CDaviGameState>(reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_item));
        m_count++;
    }

    void** m_items; // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

class CUnk0x004820c0 {
public:
    int Unk0x004820c0(); // trivial_methods.cpp: the name of a node
};

class CUnkTargetNode {
public:
    const char* Name() { return reinterpret_cast<const char*>(reinterpret_cast<CUnk0x004820c0*>(this)->Unk0x004820c0()); }
};

class CDaviGameObject : public CDaviObjectWithRefProp {
public:
    char m_unk0x08[0x98 - 0x08];
    CUnkTargetNode* m_node; // 0x98
};

struct CUnkTargetProxy {
    char m_unk0x00[0x08];
    CDaviGameObject* m_object; // 0x08
};

struct CUnkTargetPtr {
    CDaviGameObject* Object() const { return m_proxy->m_object; }
    CDaviGameObject* Get() const { return !m_proxy ? 0 : Object(); }

    CUnkTargetProxy* m_proxy;
};

struct CUnkTargetLevel {
    char m_unk0x00[0x08];
    CUnkTargetPtr* m_objects; // 0x08
    int m_count;              // 0x0c
};

struct CUnkTargetNames {
    DaviString& operator[](int p_index) { return m_items[p_index]; }
    void Remove(int p_index, int p_count)
    {
        Unk0x004a88a0(m_items + p_index + p_count, m_items + m_count, m_items + p_index);
        Unk0x0043ba00(m_items + m_count - p_count, m_items + m_count);
        m_count -= p_count;
    }

    DaviString* m_items; // 0x00
    int m_count;         // 0x04
    int m_capacity;      // 0x08
};

inline int CompareText(const DaviString& p_left, const char* p_right)
{
    return strcmpi(p_left.Text(), p_right);
}

class CDaviGameObjectTrigger {
public:
    void Unk0x0052bad0();

    char m_unk0x00[0x34];
    CUnkTargetLevel* m_level; // 0x34
    char m_unk0x38[0xe8 - 0x38];
    CUnkTargetNames m_names; // 0xe8
    char m_unk0xf4[0xfc - 0xf4];
    CUnkTargetRow m_targets; // 0xfc
};

// Looks the names up among the objects of the level. An object goes by the "TargetName" in the text of its node, or
// else by the name of the node. The last loop is LIKELY meant to empty the row of names, but its counter goes up while
// the number of names goes down: it stops halfway. That is how the original is.
// The forms of the last steps were found by trying variants.
// FUNCTION: KNIGHTRIDER 0x0052bad0
void CDaviGameObjectTrigger::Unk0x0052bad0()
{
    for (int i = 0; i < m_names.m_count; i++) {
        int count = m_level->m_count;
        for (int j = 0; j < count; j++) {
            CDaviGameObject* object = m_level->m_objects[j].Get();
            if (object && object->m_node && object->m_node->Name()) {
                DaviString target = Unk0x0048e3d0(object->m_node, "General", "TargetName", "NoName");
                if (strcmpi(target.Text(), "NoName")) {
                    if (!CompareText(target, m_names[i].Text())) {
                        m_targets.Add(CUnkTargetRefA(object->Prop()));
                    }
                }
                else if (!CompareText(m_names[i], object->m_node->Name())) {
                    m_targets.Add(CUnkTargetRefB(object->Prop()));
                }
            }
        }
    }
    for (int k = 0; k < m_names.m_count; k++) {
        m_names.Remove(0, 1);
    }
}
