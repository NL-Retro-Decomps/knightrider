// Collecting what moves a node and all below it, for an effect that plays the animation. CEffectAnimationController,
// CDaviGameLevelNodeInfo and the names of the templates are the game's, all others are ours.

#include "effect_animation_controller.h"
#include "effect_node_controller.h"

struct IniSection;
class CDaviGameState;

template <class T>
class CDaviRCPtr;

// The linker kept one copy constructor for all counted pointers (0x004b4340).
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

    CDaviGameState* m_object; // 0x00
};

// The row grows with the functions that the linker kept for other rows. The classes are specialized as a whole, so
// that both stay calls.
class CUnkFreedItem;

template <class T>
class DaviArray;

template <>
class DaviArray<CDaviRCPtr<CUnkFreedItem> > {
public:
    void Reserve(int p_capacity); // leaf_methods_three.cpp
};

template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const; // ini_file.cpp
};

inline void* operator new(unsigned int, void* p_where)
{
    return p_where;
}

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: releases
};

// A counted pointer that is released with a call.
struct CUnkHeldController {
    CUnkHeldController(CUnkNodeController* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->m_refs++;
        }
    }
    ~CUnkHeldController()
    {
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
    }

    CUnkNodeController* m_object; // 0x00
};

struct CUnkGrowingControllers : public CUnkEffectControllers {
    void Add(const CUnkHeldController& p_item)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<CDaviRCPtr<CUnkFreedItem> >*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count)
            CDaviRCPtr<CDaviGameState>(reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_item));
        m_count++;
    }
};

class CFixedPropIntList {
public:
    unsigned int Unk0x00556ea0(); // the first controller, whatever the return type says
};

class CUnkParent;
bool Unk0x004e9f20(CUnkParent* p_parent); // child_removal.cpp

class CUnkAnimatedThing {
public:
    virtual ~CUnkAnimatedThing();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    CUnkNodeController* First()
    {
        return reinterpret_cast<CUnkNodeController*>(reinterpret_cast<CFixedPropIntList*>(this)->Unk0x00556ea0());
    }

    int m_refs; // 0x04
};

struct CUnkPropertyLink {
    CDaviRCPtr<CDaviGameState> m_property; // 0x00
    CUnkPropertyLink* m_next;              // 0x04
};

// A counted pointer that is gone again at once.
struct CUnkTakenProperty {
    CUnkTakenProperty(const CDaviRCPtr<CDaviGameState>& p_other) : m_pointer(p_other) {}
    ~CUnkTakenProperty()
    {
        if (Get()) {
            Get()->Release();
        }
    }
    CUnkAnimatedThing* Get() const { return reinterpret_cast<CUnkAnimatedThing*>(m_pointer.m_object); }

    CDaviRCPtr<CDaviGameState> m_pointer; // 0x00
};

struct CUnkNodeType {
    const char* m_name;
    const CUnkNodeType* m_base; // 0x04
};

class CUnkAnimatedNode {
public:
    virtual void Unk0x00();
    virtual const CUnkNodeType* GetType() const; // 0x04

    bool IsKindOf(const void* p_type) const
    {
        for (const CUnkNodeType* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }

    char m_unk0x04[0xbc - 0x04];
    CUnkPropertyLink m_properties; // 0xbc
    char m_unk0xc4[0xe4 - 0xc4];
    CUnkAnimatedNode** m_children; // 0xe4: of a group
    int m_unk0xe8;
    unsigned int m_childCount; // 0xec
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp

static inline CUnkAnimatedNode* CastGroup(CUnkAnimatedNode* p_node)
{
    return p_node ? (p_node->IsKindOf(&g_unk0x0065cdb0) ? p_node : 0) : 0;
}

// The type of a game object: CDaviGameObjectType in object_types.h, whose names this follows.
class CUnkLevelObjectType {
public:
    virtual void VUnk0x00();
    virtual void VUnk0x04();
    virtual void VUnk0x08();
    virtual void VUnk0x0c();
    virtual void VUnk0x10();
    virtual void VUnk0x14();
    virtual void VUnk0x18();
    virtual void VUnk0x1c();
    virtual void VUnk0x20();
    virtual void VUnk0x24();
    virtual void VUnk0x28();
    virtual bool VUnk0x2c(void* p_node);
};

class CDaviGameLevelNodeInfo {
public:
    CDaviGameLevelNodeInfo(int p_unk0, int p_unk1, int p_unk2); // level_node_and_log_methods.cpp
    virtual ~CDaviGameLevelNodeInfo();

    bool m_owns;                 // 0x04
    void* m_file;                // 0x08
    CUnkLevelObjectType* m_type; // 0x0c
    char m_unk0x10[0x1c - 0x10];
};

// Takes the controllers of the node, of its properties and of everything below it. It does not go into a group whose
// game object has a type that says so (0x2c): that of this effect does (0x0053a720), those of the bolt and the trail do
// not (0x004a9830).
// FUNCTION: KNIGHTRIDER 0x004e9cf0
void CEffectAnimationController::Unk0x004e9cf0(void* p_state, int p_level)
{
    CUnkAnimatedNode* node = static_cast<CUnkAnimatedNode*>(p_state);
    if (!node) {
        return;
    }
    Unk0x004e9f20(reinterpret_cast<CUnkParent*>(node));
    CUnkNodeController* controller;
    for (controller = reinterpret_cast<CUnkAnimatedThing*>(node)->First(); controller;
         controller = controller->m_next) {
        static_cast<CUnkGrowingControllers&>(m_controllers).Add(CUnkHeldController(controller));
    }
    for (CUnkPropertyLink* link = &node->m_properties; link; link = link->m_next) {
        CUnkAnimatedThing* property = CUnkTakenProperty(link->m_property).Get();
        if (property) {
            Unk0x004e9f20(reinterpret_cast<CUnkParent*>(property));
            for (controller = property->First(); controller; controller = controller->m_next) {
                static_cast<CUnkGrowingControllers&>(m_controllers).Add(CUnkHeldController(controller));
            }
        }
    }
    CUnkAnimatedNode* group = CastGroup(node);
    if (group) {
        for (unsigned int i = 0; i < group->m_childCount; i++) {
            CUnkAnimatedNode* child = group->m_children[i];
            if (child) {
                bool enter = true;
                CUnkAnimatedNode* below = CastGroup(child);
                if (below) {
                    CDaviGameLevelNodeInfo info(reinterpret_cast<int>(below), p_level, 1);
                    if (info.m_type && info.m_type->VUnk0x2c(below)) {
                        enter = false;
                    }
                }
                if (enter) {
                    Unk0x004e9cf0(child, p_level);
                }
            }
        }
    }
}
