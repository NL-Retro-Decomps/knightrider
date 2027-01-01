// Attaching the objects that a level has made to each other, as their nodes are. CDaviGameLevelStateCreateObjects and
// the Davi names are the game's (from its RTTI and its templates), the others are ours.

#include "level_making_state.h"

inline void* operator new(unsigned int, void* p_where)
{
    return p_where;
}

struct IniSection;
struct CUnkAttachedPtr;

// The rows here grow by calls, so only the declarations of davi_array.h.
template <class T>
class DaviArray {
public:
    void Reserve(int p_capacity);
    int NextCapacity(int p_needed) const;
};

class CDaviGameState;
class NiNode;

// The linker kept one copy constructor for all counted pointers.
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other); // 0x004b4340

    CDaviGameState* m_object;
};

template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // 0x00490050

    NiNode* m_object;
};

class CUnkTarget0x0043b770;
class CDaviGameObject;

template <class T>
class CDaviObjectPtr {
public:
    ~CDaviObjectPtr();
    CDaviObjectPtr<T>& operator=(T* p_object);
};

class CLeaf0x004a8580 {
public:
    int Unk0x004a8580(); // leaf_getters_100d.cpp: the object of a reference
};

class CDaviObjectWithRefProp {
public:
    void Unk0x004da6b0(); // ref_prop_on_demand.cpp
};

class CUnk0x004a6b10 {
public:
    CUnk0x004a6b10(void* p_object) : m_object(p_object) {}
    CUnk0x004a6b10(const CUnk0x004a6b10& p_other); // leaf_getters_100c.cpp

    void* m_object;
};

class CUnkSetMember {
public:
    void Unk0x004b7630(CUnk0x004a6b10 p_next); // kind_and_state_steps.cpp
};

// A reference to an object that is attached. Get and GetByCall give the same: the original has the first in place for the
// old parent (0x004b6a6b) and calls 0x004a8580 for its parts (0x004b6a95). The second is here only for the match.
struct CUnkAttachedRef {
    CUnkMadeObject* Object() const { return m_property->m_object; }
    CUnkMadeObject* Get() const { return !m_property ? 0 : Object(); }
    CUnkMadeObject* GetByCall()
    {
        return reinterpret_cast<CUnkMadeObject*>(reinterpret_cast<CLeaf0x004a8580*>(this)->Unk0x004a8580());
    }
    void Set(CUnkMadeObject* p_object)
    {
        *reinterpret_cast<CDaviObjectPtr<CUnkTarget0x0043b770>*>(this) =
            reinterpret_cast<CUnkTarget0x0043b770*>(p_object);
    }

    CUnkMadeProperty* m_property; // 0x00
};

// The reference that is added to a row. LIKELY a CDaviObjectPtr in the original. It is a class of its own only for the
// match: the linker folded equal functions, and its constructor (0x00490050) and destructor (0x0043b680) are annotated
// under the names of two different templates.
struct CUnkNewRef : public CDaviRCPtr<NiNode> {
    CUnkNewRef(CUnkMadeProperty* p_property) : CDaviRCPtr<NiNode>(reinterpret_cast<NiNode*>(p_property)) {}
    ~CUnkNewRef()
    {
        reinterpret_cast<CDaviObjectPtr<CDaviGameObject>*>(this)->CDaviObjectPtr<CDaviGameObject>::~CDaviObjectPtr();
    }
};

struct CUnkAttachedRefs {
    void Add(const CUnkNewRef& p_item)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<CUnkAttachedPtr>*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count) CDaviRCPtr<CDaviGameState>(reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_item));
        m_count++;
    }

    CUnkAttachedRef* m_items; // 0x00
    int m_count;              // 0x04
    int m_capacity;           // 0x08
};

// LIKELY a CDaviGameObject: part_tree.cpp has the same rows at the same places.
class CUnkMadeObject {
public:
    CUnkMadeProperty* Property()
    {
        reinterpret_cast<CDaviObjectWithRefProp*>(this)->Unk0x004da6b0();
        return m_property;
    }
    void Leave()
    {
        CUnkMadeObject* old = m_parent.Get();
        if (old) {
            for (int i = 0; i < old->m_parts.m_count; i++) {
                CUnkMadeObject* part = old->m_parts.m_items[i].GetByCall();
                if (part == this) {
                    part->m_parent.Set(0);
                    old->m_parts.m_items[i].Set(0);
                    break;
                }
            }
        }
    }
    void Join(CUnkMadeObject* p_parent)
    {
        Leave();
        p_parent->m_parts.Add(CUnkNewRef(Property()));
        m_parent.Set(p_parent);
    }

    int m_unk0x00;
    CUnkMadeProperty* m_property; // 0x04
    char m_unk0x08[0x84 - 0x08];
    CUnkAttachedRefs m_parts; // 0x84
    CUnkAttachedRef m_parent; // 0x90
};

// Every object that was made becomes a part of the object made from the closest node above it that has one, and goes to
// the sets of that object.
// Does not match yet: the object is in ebx and the one above it in ebp, the original has them the other way round.
// FUNCTION: KNIGHTRIDER 0x004b6a00
void CDaviGameLevelStateCreateObjects::Unk0x004b6a00()
{
    for (int i = 0; i < m_makers.m_count; i++) {
        CUnkTextObjectMaker* maker = m_makers.m_items[i];
        if (maker) {
            CUnkMadeObject* object = maker->m_object.Get();
            if (object) {
                for (maker = maker->m_above; maker; maker = maker->m_above) {
                    CUnkMadeObject* above = maker->m_object.Get();
                    if (above) {
                        object->Join(above);
                        reinterpret_cast<CUnkSetMember*>(object)->Unk0x004b7630(above);
                        break;
                    }
                }
            }
        }
    }
}
