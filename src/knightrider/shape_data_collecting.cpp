// Collects the shapes below a node in a sorted row. The Davi names are the game's, the others are ours.

extern int g_unk0x0065cdb0;
class CUnkRtti;
extern CUnkRtti g_unk0x0065cd78; // leaf_methods_eleven.cpp

class CUnkPartCount {
public:
    virtual ~CUnkPartCount();
    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }
    int m_refs;
    char m_unk0x08[0xe8 - 8];
    CUnkPartCount* m_data;
};

class CUnkHullPartPtr {
public:
    CUnkHullPartPtr(CUnkPartCount* p) : m_object(p)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    CUnkHullPartPtr(const CUnkHullPartPtr& p_other);
    ~CUnkHullPartPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }
    void operator=(const CUnkHullPartPtr& p_other);
    CUnkPartCount* m_object;
};

class DaviString;
class CDaviIniRawTextEntry;
template <class T> class CDaviRCPtr;

// The row of davi_array.h, here without the bodies: the linker could keep an Insert that is made here instead of the
// one of string_and_part_inserts.cpp.
template <class T>
class DaviArray {
public:
    void Insert(T* p_where, int p_count, const T& p_item);
};

template <class T, class K>
class DaviSortedArray {
public:
    int Search(const K& p_key, bool& p_found) const;
};

typedef DaviSortedArray<CDaviRCPtr<CDaviIniRawTextEntry>, DaviString> CUnkFoundRow;

struct CUnkNiType {
    const char* m_name;
    const CUnkNiType* m_base;
};

class CUnkNiNode {
public:
    virtual ~CUnkNiNode();
    virtual const CUnkNiType* V04() const;
    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }
    bool IsKindOf(const void* p_type) const
    {
        for (const CUnkNiType* type = V04(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }
    int m_refs;
    char m_unk0x08[0xe4 - 8];
    CUnkNiNode** m_children;
    CUnkPartCount* m_data;
    unsigned int m_used;
};

inline CUnkNiNode* Cast(const void* p_type, CUnkNiNode* p_object)
{
    return p_object->IsKindOf(p_type) ? p_object : 0;
}

class CDaviGameState;

class CUnkHullPartRow {
public:
    int Unk0x0048f0b0(CDaviGameState* p_node);
    int Insert(CUnkPartCount* const& key, const CUnkHullPartPtr& p_item)
    {
        bool found;
        int at = reinterpret_cast<const CUnkFoundRow*>(this)->Search(reinterpret_cast<const DaviString&>(key), found);
        if (m_unique && found) {
            return -1;
        }
        reinterpret_cast<DaviArray<CUnkHullPartPtr>*>(this)->Insert(m_items + at, 1, p_item);
        return at;
    }
    CUnkHullPartPtr* m_items;
    int m_count;
    int m_capacity;
    int m_unk0x0c[2];
    bool m_unique;
};

// Gives how many shapes were added.
// FUNCTION: KNIGHTRIDER 0x0048f0b0
int CUnkHullPartRow::Unk0x0048f0b0(CDaviGameState* p_node)
{
    const CUnkNiNode* node = reinterpret_cast<const CUnkNiNode*>(p_node);
    int count = 0;
    for (unsigned int i = 0; i < node->m_used; i++) {
        CUnkNiNode* child = node->m_children[i];
        if (child) {
            CUnkNiNode* shape = Cast(&g_unk0x0065cd78, child);
            if (shape) {
                CUnkPartCount* data = shape->m_data;
                if (Insert(data, CUnkHullPartPtr(reinterpret_cast<CUnkPartCount*>(shape))) >= 0) {
                    count++;
                }
            }
            else {
                CUnkNiNode* group = Cast(&g_unk0x0065cdb0, child);
                if (group) {
                    count += Unk0x0048f0b0(reinterpret_cast<CDaviGameState*>(group));
                }
            }
        }
    }
    return count;
}
