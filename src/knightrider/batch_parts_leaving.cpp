// Takes the parts of a batch out of the scene, and closes the gaps that this leaves in the rows of children. All names are
// ours.

class CUnkFreedItem {
public:
    virtual ~CUnkFreedItem();

    void AddRef() { m_refs++; }

    int m_refs; // 0x04
};

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: lets go of it
};

// An empty pointer, made only to compare with.
struct CUnkNone {
    CUnkNone(CUnkFreedItem* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkNone()
    {
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
    }

    CUnkFreedItem* m_object;
};

class CUnkHullPartPtr {
public:
    void operator=(const CUnkHullPartPtr& p_other); // target_settings.cpp

    // The same once more, in place.
    void Take(const CUnkHullPartPtr& p_other)
    {
        if (p_other.m_object) {
            p_other.m_object->AddRef();
        }
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
        m_object = p_other.m_object;
    }
    bool operator!=(const CUnkNone& p_other) const { return m_object != p_other.m_object; }
    bool operator!=(const CUnkHullPartPtr& p_other) const { return m_object != p_other.m_object; }

    CUnkFreedItem* m_object;
};

CUnkHullPartPtr* Unk0x0047d660(unsigned int p_count); // part_array_growing.cpp: the engine's, a new row
void Unk0x0047d6b0(CUnkHullPartPtr* p_items, unsigned int p_count);

// This empty body is not the engine's: it only gives the call a name.
#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x0047d6b0
// Unk0x0047d6b0

void Unk0x0047d6b0(CUnkHullPartPtr* p_items, unsigned int p_count)
{
}
#pragma auto_inline(on)

class CUnkChildRow {
public:
    void Unk0x004b36e0(); // node_children_compacting.cpp: closes the gaps

    void Compact()
    {
        if (m_filled != m_size) {
            if (m_filled) {
                unsigned int to = 0;
                for (unsigned int i = 0; i < m_size; i++) {
                    if (m_items[i] != CUnkNone(0)) {
                        if (m_items[to] != m_items[i]) {
                            m_items[to].Take(m_items[i]);
                        }
                        to++;
                    }
                }
            }
            CUnkHullPartPtr* items = m_items;
            unsigned int max = m_max;
            m_size = m_filled;
            m_max = m_filled;
            m_items = Unk0x0047d660(m_max);
            for (unsigned int i = 0; i < m_size; i++) {
                m_items[i] = items[i];
            }
            Unk0x0047d6b0(items, max);
        }
    }
    // Forgets the empty places at the end.
    void Trim()
    {
        while (m_size > 0) {
            if (m_items[m_size - 1] != CUnkNone(0)) {
                break;
            }
            m_size--;
        }
    }

    int m_unk0x00;
    CUnkHullPartPtr* m_items; // 0x04
    unsigned int m_max;       // 0x08
    unsigned int m_size;      // 0x0c
    unsigned int m_filled;    // 0x10
};

class CUnkBatchNode;

// A counted pointer that a function gives back.
struct CUnkGivenNode {
    inline ~CUnkGivenNode();

    CUnkBatchNode* m_object;
};

class CUnkBatchNode {
public:
    virtual ~CUnkBatchNode();
    virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4c();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5c();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6c();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7c();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8c();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9c();
    virtual CUnkGivenNode Detach(CUnkBatchNode* p_child); // vtable+0xa0

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x18 - 0x08];
    CUnkBatchNode* m_parent; // 0x18
    char m_unk0x1c[0xe0 - 0x1c];
    CUnkChildRow m_children; // 0xe0
};

inline CUnkGivenNode::~CUnkGivenNode()
{
    if (m_object) {
        m_object->Release();
    }
}

struct CUnkBatchPart {
    char m_unk0x00[0x20];
    CUnkBatchNode* m_node; // 0x20
};

class CUnkSinkState {
public:
    void Unk0x004afb60();

    char m_unk0x00[0x08];
    CUnkBatchPart** m_parts; // 0x08
    int m_count;             // 0x0c
    char m_unk0x10[0x20 - 0x10];
    CUnkBatchNode* m_root; // 0x20
};

// FUNCTION: KNIGHTRIDER 0x004afb60
void CUnkSinkState::Unk0x004afb60()
{
    CUnkBatchNode* last = 0;
    for (int i = 0; i < m_count; i++) {
        CUnkBatchNode* node = m_parts[i]->m_node;
        CUnkBatchNode* parent = node->m_parent;
        if (parent != last) {
            last = parent;
        }
        parent->Detach(node);
    }
    last->m_children.Unk0x004b36e0();
    last->m_children.Trim();
    if (last != m_root) {
        CUnkBatchNode* root = m_root;
        root->m_children.Compact();
        root->m_children.Trim();
    }
}
