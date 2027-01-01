// Adding a camera to the camera controller, and the list of the cameras' names. The class names are the game's (from
// its RTTI); the names of the functions and members are ours.

#include "camera_property_static_base.h"
#include "davi_array.h"
#include "davi_rc_ptr.h"

struct CUnkPair32 {
    CUnkPair32(int p_first, int p_second) : m_unk0x00(p_first), m_unk0x04(p_second) {}

    int m_unk0x00;
    int m_unk0x04;
};

// Only what is called here (row_growth_and_walks.cpp).
template <>
class DaviArray<CUnkPair32> {
public:
    void Insert(CUnkPair32* p_where, int p_count, const CUnkPair32& p_item);
};

class CUnkSortedPairs {
public:
    int Unk0x004904a0(int p_key, bool* p_found) const; // finds the place of a number
};

// The cameras in the order of a number.
struct CUnkCameraOrder {
    int Search(const int& p_key, bool& p_found) const
    {
        return reinterpret_cast<const CUnkSortedPairs*>(this)->Unk0x004904a0(reinterpret_cast<int>(&p_key), &p_found);
    }
    int Add(const CUnkPair32& p_item, const int& p_key)
    {
        bool found;
        int index = Search(p_key, found);
        if (m_unique && found) {
            return -1;
        }
        reinterpret_cast<DaviArray<CUnkPair32>*>(this)->Insert(m_items + index, 1, p_item);
        return index;
    }

    CUnkPair32* m_items; // 0x00
    int m_count;         // 0x04
    int m_capacity;      // 0x08
    int m_descending;    // 0x0c
    void* m_compare;     // 0x10
    bool m_unique;       // 0x14
};

CDaviRCPtr<CDaviRC>* Unk0x004c9460(
    CDaviRCPtr<CDaviRC>* p_first, CDaviRCPtr<CDaviRC>* p_last, CDaviRCPtr<CDaviRC>* p_to); // leaf_methods_twelve.cpp

struct CUnkCameraProperties {
    void Add(const CDaviRCPtr<CDaviRC>& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CDaviRCPtr<CDaviRC>* items = (CDaviRCPtr<CDaviRC>*) operator new(capacity * 4);
            Unk0x004c9460(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CDaviRCPtr<CDaviRC>(p_item);
        m_count++;
    }

    CDaviRCPtr<CDaviRC>* m_items; // 0x00
    int m_count;                  // 0x04
    int m_capacity;               // 0x08
};

struct CUnkNumberedName {
    CUnkNumberedName(int p_number, const DaviString& p_name) : m_number(p_number), m_name(p_name) {}

    int m_number;      // 0x00
    DaviString m_name; // 0x04
};

// Only what is called here (pair_searches.cpp).
template <>
class DaviArray<CUnkNumberedName> {
public:
    DaviArray();
    ~DaviArray();
    int Count() const { return m_count; }
    void Insert(CUnkNumberedName* p_where, int p_count, const CUnkNumberedName& p_item); // numbered_row_inserting.cpp
    void InsertAt(int p_index, const CUnkNumberedName& p_item) { Insert(m_items + p_index, 1, p_item); }
    const CUnkNumberedName& operator[](int p_index) const;

    CUnkNumberedName* m_items; // 0x00
    int m_count;               // 0x04
    int m_capacity;            // 0x08
};

struct CUnkCameraNames : public DaviArray<CUnkNumberedName> {
    typedef int (*Compare)(CUnkNumberedName p_item, const DaviString& p_key);

    int Search(const DaviString& p_key, bool& p_found) const
    {
        if (m_count == 0) {
            p_found = false;
            return 0;
        }
        int direction = m_descending ? 1 : -1;
        int low = 0;
        int high = m_count - 1;
        p_found = false;
        int middle;
        int order;
        do {
            middle = (low + high) / 2;
            order = m_compare((*this)[middle], p_key);
            if (order == 0) {
                p_found = true;
                return middle;
            }
            else {
                order = order < 0 ? -1 : 1;
                if (order == direction) {
                    low = middle + 1;
                }
                else {
                    high = middle - 1;
                }
            }
        } while (low <= high);
        if (order == direction) {
            return middle + 1;
        }
        return middle;
    }
    int Add(const CUnkNumberedName& p_item, const DaviString& p_key)
    {
        bool found;
        int index = Search(p_key, found);
        if (m_unique && found) {
            return -1;
        }
        InsertAt(index, p_item);
        return index;
    }

    int m_descending;  // 0x0c
    Compare m_compare; // 0x10
    bool m_unique;     // 0x14
};

// GLOBAL: KNIGHTRIDER 0x00632370
// ??_R0?AVCDaviCameraProperty@@@8

// GLOBAL: KNIGHTRIDER 0x00632398
// ??_R0?AVCDaviCameraPropertyDynamic@@@8

// GLOBAL: KNIGHTRIDER 0x006325d0
// ??_R0?AVCDaviCameraPropertyStatic@@@8

class CDaviCameraPropertyDynamic : public CDaviCameraProperty {
public:
    CDaviCameraPropertyDynamic();
    virtual ~CDaviCameraPropertyDynamic();
    virtual void VUnk0x04();
    virtual void VUnk0x08();
    virtual void VUnk0x0c();
    virtual void VUnk0x10();
    virtual DaviString Unk0x00401b40(); // vtable+0x14
};

class CUnkStateTarget {
public:
    void Unk0x0041de70(void* p_unk); // leaf_getters_50f.cpp
};

class CDaviCameraController : public CDaviRC {
public:
    virtual ~CDaviCameraController();
    void Unk0x0041df80(CDaviCameraProperty* p_property, int p_first, int p_second);
    void Unk0x0041e1e0();

    DaviString m_name;                 // 0x08
    CUnkCameraOrder m_firstOrder;      // 0x0c
    CUnkCameraOrder m_secondOrder;     // 0x24
    CUnkCameraProperties m_properties; // 0x3c
    CUnkCameraNames m_names;           // 0x48
    bool m_named;                      // 0x60
};

// Adds a camera at two numbers, which become at least the number of cameras that are there.
// FUNCTION: KNIGHTRIDER 0x0041df80
void CDaviCameraController::Unk0x0041df80(CDaviCameraProperty* p_property, int p_first, int p_second)
{
    if (m_firstOrder.m_count > p_first) {
        p_first = m_firstOrder.m_count;
    }
    if (m_secondOrder.m_count > p_second) {
        p_second = m_secondOrder.m_count;
    }
    m_firstOrder.Add(CUnkPair32(reinterpret_cast<int>(p_property), p_first), p_first);
    m_secondOrder.Add(CUnkPair32(reinterpret_cast<int>(p_property), p_second), p_second);
    m_properties.Add(CDaviRCPtr<CDaviRC>(p_property));
    reinterpret_cast<CUnkStateTarget*>(this)->Unk0x0041de70(p_property);
}

// Puts the names of the cameras that move in order.
// FUNCTION: KNIGHTRIDER 0x0041e1e0
void CDaviCameraController::Unk0x0041e1e0()
{
    for (int i = 0; i < m_properties.m_count; i++) {
        CDaviCameraPropertyDynamic* moving
            = dynamic_cast<CDaviCameraPropertyDynamic*>(static_cast<CDaviCameraProperty*>(m_properties.m_items[i].Get()));
        // The result is not used in the original either.
        dynamic_cast<CDaviCameraPropertyStatic*>(static_cast<CDaviCameraProperty*>(m_properties.m_items[i].Get()));
        if (moving) {
            DaviString name = moving->Unk0x00401b40();
            m_names.Add(CUnkNumberedName(i, name), name);
        }
    }
    m_named = true;
}
