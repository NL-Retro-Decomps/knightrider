// Putting a part in an array that grows when it is full. The texts of the checks and the path of their file come from
// the program, the names of the classes, their functions and their members are ours. STRONGLY SUPPORTED: the array is
// the one of counted_slot_arrays.cpp. 0x0043b3f0 calls that SetAt (0x0043c480) with its own this, and the members and
// the text, file and line of the check of the place are the same.

// The runtime's _assert, under the name of ours that matrix_columns.cpp explains.
void Unk0x00557ae7(const char* p_text, const char* p_file, unsigned int p_line);

#define CHECK_ARRAY(check, text, line)                                                                                 \
    if (!(check)) {                                                                                                    \
        Unk0x00557ae7(text, "..\\..\\..\\..\\..\\Release\\Libraries\\NiSdk\\Win32\\NiTArray.inl", line);               \
    }

// The release that is a function of its own.
class CUnkOwnCounted {
public:
    void Unk0x00403d90();
};

class CUnkHullPart {
public:
    virtual ~CUnkHullPart();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// A counted pointer to nothing. The original makes and ends it in three ways: both in place (this one), only the
// start in place (CUnkHullPartPtr), or both with a call (CDaviRCPtr<NiNode>). Which goes where was read from the calls.
struct CUnkNoPart {
    CUnkNoPart(CUnkHullPart* p_part) : m_object(p_part)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkNoPart()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkHullPart* m_object; // 0x00
};

class NiNode;

template <class T>
class CDaviRCPtr;

// The program folded the functions of the counted pointers; the constructor has its name in leaf_getters_100c.cpp, the
// destructor in target_settings.cpp.
template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node); // 0x00490050
    __forceinline ~CDaviRCPtr();

    CUnkHullPart* m_object; // 0x00
};

class CUnkHullPartPtr {
public:
    CUnkHullPartPtr(CUnkHullPart* p_part) : m_object(p_part)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkHullPartPtr();                             // target_settings.cpp
    void operator=(const CUnkHullPartPtr& p_other); // target_settings.cpp
    void operator=(const CDaviRCPtr<NiNode>& p_other) { *this = reinterpret_cast<const CUnkHullPartPtr&>(p_other); }

    bool operator!=(const CUnkHullPartPtr& p_other) const { return m_object != p_other.m_object; }
    bool operator==(const CDaviRCPtr<NiNode>& p_other) const { return m_object == p_other.m_object; }
    bool operator!=(const CDaviRCPtr<NiNode>& p_other) const { return m_object != p_other.m_object; }
    bool operator==(const CUnkNoPart& p_other) const { return m_object == p_other.m_object; }
    bool operator!=(const CUnkNoPart& p_other) const { return m_object != p_other.m_object; }

    // The assignment, in place.
    void Take(const CUnkHullPartPtr& p_other)
    {
        if (p_other.m_object) {
            p_other.m_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_other.m_object;
    }
    void Drop()
    {
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
        m_object = 0;
    }

    CUnkHullPart* m_object; // 0x00
};

inline CDaviRCPtr<NiNode>::~CDaviRCPtr()
{
    reinterpret_cast<CUnkHullPartPtr*>(this)->~CUnkHullPartPtr();
}

class CUnkFreedItem;
void Unk0x0043bca0(CUnkFreedItem** p_items, int p_count); // leaf_methods_three.cpp
CUnkHullPartPtr* Unk0x0047d660(unsigned int p_count);     // the engine's: so many empty pointers, from the pool

// Empty: the body is the engine's. It is here only to give the calls of it a name.
#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x0047d660
// Unk0x0047d660

CUnkHullPartPtr* Unk0x0047d660(unsigned int p_count)
{
    return 0;
}
#pragma auto_inline(on)

class CUnkSlotPtr;

template <class T>
class CUnkSlotArray {
public:
    virtual ~CUnkSlotArray();
    void SetAt(unsigned int p_index, const T& p_element); // counted_slot_arrays.cpp

    T* m_base;              // 0x04
    unsigned int m_maxSize; // 0x08
    unsigned int m_size;    // 0x0c
    unsigned int m_used;    // 0x10
    unsigned int m_growBy;  // 0x14
};

class CUnkPartArray {
public:
    virtual ~CUnkPartArray();

    int Unk0x0043b3f0(const CUnkHullPartPtr& p_part);
    unsigned int Unk0x0043bae0(unsigned int p_index, const CUnkHullPartPtr& p_part);

    // Moves the parts to new room. The old number of places goes through a variable of the caller.
    __forceinline void Move(unsigned int p_capacity, unsigned int& p_old)
    {
        p_old = m_capacity;
        CUnkHullPartPtr* parts = m_parts;
        m_capacity = p_capacity;
        m_parts = Unk0x0047d660(p_capacity);
        CHECK_ARRAY(m_parts, "m_pBase", 0x73)
        for (unsigned int i = 0; i < m_size; i++) {
            m_parts[i] = parts[i];
        }
        Unk0x0043bca0(reinterpret_cast<CUnkFreedItem**>(parts), p_old);
    }

    CUnkHullPartPtr* m_parts; // 0x04
    unsigned int m_capacity;  // 0x08
    unsigned int m_size;      // 0x0c
    unsigned int m_used;      // 0x10
    unsigned int m_growBy;    // 0x14
};

// Puts the part in the first empty place, or else behind the last. Gives the place, or -1 when there is no part.
// FUNCTION: KNIGHTRIDER 0x0043b3f0
int CUnkPartArray::Unk0x0043b3f0(const CUnkHullPartPtr& p_part)
{
    if (p_part == CUnkNoPart(0)) {
        return -1;
    }
    unsigned int size = m_size;
    for (unsigned int i = 0; i < size; i++) {
        if (m_parts[i] == CUnkNoPart(0)) {
            m_parts[i].Take(p_part);
            m_used++;
            return i;
        }
    }
    if (size >= m_capacity) {
        // Only one variable for the place to empty and for the old number of places, found by trying, gives the stack
        // of the original.
        unsigned int number;
        unsigned int capacity = m_growBy + size;
        CHECK_ARRAY(capacity > 0, "uiMaxSize > 0", 0x4e)
        if (capacity != m_capacity) {
            // Cannot happen unless the sum above overflows. LIKELY this is a function that sets the size, in place.
            if (capacity < m_size) {
                for (number = capacity; number < m_size; number++) {
                    if (m_parts[number] != CUnkHullPartPtr(0)) {
                        m_parts[number] = CDaviRCPtr<NiNode>(0);
                        m_used--;
                    }
                }
                m_size = capacity;
            }
            Move(capacity, number);
        }
    }
    reinterpret_cast<CUnkSlotArray<CUnkSlotPtr>*>(this)->SetAt(size, reinterpret_cast<const CUnkSlotPtr&>(p_part));
    return size;
}

// Puts the part in this place, for which the array is made larger when needed. Gives the place.
// FUNCTION: KNIGHTRIDER 0x0043bae0
unsigned int CUnkPartArray::Unk0x0043bae0(unsigned int p_index, const CUnkHullPartPtr& p_part)
{
    if (p_index >= m_capacity) {
        unsigned int number;
        unsigned int capacity = m_growBy + p_index;
        CHECK_ARRAY(capacity > 0, "uiMaxSize > 0", 0x4e)
        if (capacity != m_capacity) {
            // As above: only when the sum overflows, for the size is never more than the capacity.
            if (capacity < m_size) {
                for (number = capacity; number < m_size; number++) {
                    if (m_parts[number] != CUnkNoPart(0)) {
                        m_parts[number].Drop();
                        m_used--;
                    }
                }
                m_size = capacity;
            }
            Move(capacity, number);
        }
    }
    // SetAt of counted_slot_arrays.cpp, in place.
    CHECK_ARRAY(p_index < m_capacity, "uiIndex < m_uiMaxSize", 0x92)
    if (p_index < m_capacity) {
        if (p_index >= m_size) {
            m_size = p_index + 1;
            if (p_part != CUnkHullPartPtr(0)) {
                m_used++;
            }
        }
        else if (p_part != CDaviRCPtr<NiNode>(0)) {
            if (m_parts[p_index] == CDaviRCPtr<NiNode>(0)) {
                m_used++;
            }
        }
        else if (m_parts[p_index] != CDaviRCPtr<NiNode>(0)) {
            m_used--;
        }
        m_parts[p_index] = p_part;
    }
    return p_index;
}
