// Collecting the controllers of a tree of the engine's nodes. All the names here are ours, apart from the
// names of the two templates, which are the game's.

struct IniSection;

class CDaviGameState {
public:
    virtual ~CDaviGameState();
    virtual const void* GetType() const; // vtable+0x04

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x34 - 0x08];
    CDaviGameState* m_next; // 0x34: the next controller
};

template <class T>
class CDaviRCPtr;

template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(CDaviGameState* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->m_refs++;
        }
    }
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other); // 0x004b4340
    __forceinline ~CDaviRCPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CDaviGameState* m_object; // 0x00
};

// The row of controllers grows with the functions the linker kept for other rows. The classes are specialized
// as a whole, so that both stay calls.
class CUnkFreedItem;

template <class T>
class DaviArray;

template <>
class DaviArray<CDaviRCPtr<CUnkFreedItem> > {
public:
    void Reserve(int p_capacity);
};

template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const;
};

inline void* operator new(unsigned int, void* p_where)
{
    return p_where;
}

struct CUnkControllerRow {
    void Add(const CDaviRCPtr<CDaviGameState>& p_item)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<CDaviRCPtr<CUnkFreedItem> >*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count) CDaviRCPtr<CDaviGameState>(p_item);
        m_count++;
    }

    CDaviRCPtr<CDaviGameState>* m_items; // 0x00
    int m_count;                         // 0x04
    int m_capacity;                      // 0x08
};

class CFixedPropIntList {
public:
    unsigned int Unk0x00556ea0(); // the first controller, whatever the return type says
};

class CUnkParent;
bool Unk0x0052d2c0(CUnkParent* p_parent); // child_removal.cpp

// A property of a node, as far as its count shows.
class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: releases
};

// The pointer of the second loop, which is released with a call.
struct CUnkHeldController {
    CUnkHeldController(CDaviGameState* p_object) : m_object(p_object)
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

    CDaviGameState* m_object;
};

struct CUnkPropertyLink {
    CDaviGameState* m_property;    // 0x00
    CUnkPropertyLink* m_next;      // 0x04
};

// Read through a counted pointer that is gone again at once.
__forceinline CDaviGameState* TakeProperty(CDaviGameState* const& p_property)
{
    CDaviGameState* object = p_property;
    if (object) {
        object->m_refs++;
        object->Release();
    }
    return object;
}

struct CUnkStateKind {
    const char* m_name;
    const CUnkStateKind* m_base; // 0x04
};

class CUnkStateNode {
public:
    virtual void V00();
    virtual const CUnkStateKind* GetType() const; // vtable+0x04

    bool IsKindOf(const void* p_type) const
    {
        for (const CUnkStateKind* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }

    char m_unk0x04[0xbc - 0x04];
    CUnkPropertyLink m_properties; // 0xbc
    char m_unk0xc4[0xe4 - 0xc4];
    CUnkStateNode** m_children; // 0xe4: of a group
    int m_unk0xe8;
    unsigned int m_count; // 0xec
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp

static inline CUnkStateNode* CastStateGroup(CUnkStateNode* p_node)
{
    return p_node ? (p_node->IsKindOf(&g_unk0x0065cdb0) ? p_node : 0) : 0;
}

// The object of a time controller's animation, as far as it is set up here.
class CUnkTimeAnimation {
public:
    void Unk0x0052d360(void* p_state);

    char m_unk0x00[0xc4];
    CUnkControllerRow m_controllers; // 0xc4
};

// Takes the controllers of the node, of its properties and of everything below it.
// FUNCTION: KNIGHTRIDER 0x0052d360
void CUnkTimeAnimation::Unk0x0052d360(void* p_state)
{
    CUnkStateNode* node = reinterpret_cast<CUnkStateNode*>(p_state);
    if (!node) {
        return;
    }
    Unk0x0052d2c0(reinterpret_cast<CUnkParent*>(node));
    for (CDaviGameState* controller = reinterpret_cast<CDaviGameState*>(
             reinterpret_cast<CFixedPropIntList*>(node)->Unk0x00556ea0());
         controller; controller = controller->m_next) {
        m_controllers.Add(CDaviRCPtr<CDaviGameState>(controller));
    }
    for (CUnkPropertyLink* link = &node->m_properties; link; link = link->m_next) {
        CDaviGameState* property = TakeProperty(link->m_property);
        if (property) {
            Unk0x0052d2c0(reinterpret_cast<CUnkParent*>(property));
            for (CDaviGameState* controller = reinterpret_cast<CDaviGameState*>(
                     reinterpret_cast<CFixedPropIntList*>(property)->Unk0x00556ea0());
                 controller; controller = controller->m_next) {
                CUnkHeldController held(controller);
                m_controllers.Add(*reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(&held));
            }
        }
    }
    CUnkStateNode* group = CastStateGroup(node);
    if (group) {
        for (unsigned int i = 0; i < group->m_count; i++) {
            Unk0x0052d360(group->m_children[i]);
        }
    }
}
