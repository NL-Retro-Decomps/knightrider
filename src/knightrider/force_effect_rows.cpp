// Three constructors that fill rows with one empty item for each wheel. The names are ours.

#include "davi_array.h"

extern const float g_unk0x0060f548;

struct IniEntry;
class CDaviMenuAnimationRef;

// 0x0060a2f0: the copy of CopyItems for pointers, annotated in davi_menu_animation.cpp.
CDaviMenuAnimationRef** CopyPointers(
    CDaviMenuAnimationRef** p_from, CDaviMenuAnimationRef** p_end, CDaviMenuAnimationRef** p_to);

template <>
inline int DaviArray<IniEntry*>::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (m_count > extra ? m_count : extra);
    if (capacity > 0x1fffffff) {
        capacity = 0x1fffffff;
    }
    return capacity;
}

// A row that grows with the copy called.
struct CUnkCalledRow {
    CUnkCalledRow() : m_items(0), m_count(0), m_capacity(0) {}

    int NextCapacity(int p_needed) const
    {
        int extra = p_needed - m_count;
        int capacity = m_count + (m_count > extra ? m_count : extra);
        if (capacity > 0x1fffffff) {
            capacity = 0x1fffffff;
        }
        return capacity;
    }

    void Add(void* const& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = NextCapacity(m_count + 1);
            void** items = static_cast<void**>(operator new(capacity * sizeof(void*)));
            CopyPointers(
                reinterpret_cast<CDaviMenuAnimationRef**>(m_items),
                reinterpret_cast<CDaviMenuAnimationRef**>(m_items + m_count),
                reinterpret_cast<CDaviMenuAnimationRef**>(items));
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) void*(p_item);
        m_count++;
    }

    void** m_items; // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

// A row that grows through DaviArray::Reserve.
struct CUnkReservedRow {
    CUnkReservedRow() : m_items(0), m_count(0), m_capacity(0) {}

    void Add(IniEntry* const& p_item) { reinterpret_cast<DaviArray<IniEntry*>*>(this)->Add(p_item); }

    IniEntry** m_items; // 0x00
    int m_count;        // 0x04
    int m_capacity;     // 0x08
};

// A row that grows in place.
struct CUnkInlineRow {
    CUnkInlineRow() : m_items(0), m_count(0), m_capacity(0) {}

    int NextCapacity(int p_needed) const
    {
        int extra = p_needed - m_count;
        int capacity = m_count + (m_count > extra ? m_count : extra);
        if (capacity > 0x1fffffff) {
            capacity = 0x1fffffff;
        }
        return capacity;
    }

    void Add(void* const& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = NextCapacity(m_count + 1);
            void** items = static_cast<void**>(operator new(capacity * sizeof(void*)));
            CopyItems(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) void*(p_item);
        m_count++;
    }

    void** m_items; // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

// Three rows of an entry for each wheel.
class CUnkWheelRows {
public:
    CUnkWheelRows(int p_count);

    int m_count;           // 0x00
    int m_unk0x04;         // 0x04
    int m_unk0x08;         // 0x08
    CUnkCalledRow m_first; // 0x0c
    CUnkCalledRow m_second; // 0x18
    CUnkReservedRow m_third; // 0x24
};

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x004c9b00
CUnkWheelRows::CUnkWheelRows(int p_count) : m_count(p_count), m_unk0x04(0)
{
    for (int i = 0; i < m_count; i++) {
        m_first.Add(0);
        m_second.Add(0);
        m_third.Add(0);
    }
}

#pragma auto_inline(on)

class CUnkSuspended {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual float Unk0x18();
};

struct CUnkHandlingData {
    char m_unk0x00[0x20];
    float m_unk0x20; // 0x20

    float Unk0x00Value() const { return m_unk0x20; }
};

struct CUnkHandling {
    char m_unk0x00[0x98];
    CUnkHandlingData* m_data; // 0x98
};

struct CUnkForcedVehicle {
    char m_unk0x00[0x0c];
    CUnkHandling* m_handling; // 0x0c
    char m_unk0x10[0xd8 - 0x10];
    CUnkSuspended* m_wheels[0x22]; // 0xd8
    float m_unk0x160;              // 0x160
    float m_unk0x164;              // 0x164

    float Unk0x00First() const { return m_unk0x160; }
    float Unk0x00Second() const { return m_unk0x164; }
};

// What each wheel's suspension does.
class CUnkSuspensionRows {
public:
    CUnkSuspensionRows(CUnkForcedVehicle* p_vehicle, int p_count);

    CUnkForcedVehicle* m_vehicle; // 0x00
    int m_count;                  // 0x04
    float m_unk0x08;              // 0x08
    int m_unk0x0c;                // 0x0c
    bool m_unk0x10;               // 0x10
    CUnkCalledRow m_first;        // 0x14
    CUnkReservedRow m_second;     // 0x20
    CUnkCalledRow m_third;        // 0x2c
};

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x004c9690
CUnkSuspensionRows::CUnkSuspensionRows(CUnkForcedVehicle* p_vehicle, int p_count)
    : m_vehicle(p_vehicle), m_count(p_count), m_unk0x10(false)
{
    m_unk0x08 = m_vehicle->m_handling->m_data->Unk0x00Value();
    for (int i = 0; i < m_count; i++) {
        m_unk0x08 = m_vehicle->m_wheels[i]->Unk0x18();
        m_third.Add(0);
        m_first.Add(0);
        m_second.Add(0);
    }
    float value = m_unk0x08;
    m_unk0x08 = value * g_unk0x0060f548;
}

#pragma auto_inline(on)

struct CUnkCurveKey;
class CUnkListed;

class CUnkCurveOwner {
public:
    CUnkCurveOwner(int p_count, CUnkCurveKey* p_keys, float p_unk0x04, float p_unk0x10); // curve_owner_constructor.cpp

    char m_unk0x00[0x64];
};

class CLeaf0x004c9a80 {
public:
    CLeaf0x004c9a80* Unk0x004c9a80(); // leaf_getters_100c.cpp
};

struct CUnkClearedFour {
    CUnkClearedFour() { reinterpret_cast<CLeaf0x004c9a80*>(this)->Unk0x004c9a80(); }

    char m_unk0x00[0x14];
};

class CUnkListOfListed {
public:
    CUnkListOfListed(int p_count, CUnkListed** p_items, void* p_owner); // found_or_made.cpp

    char m_unk0x00[0x28];
};

// The force effects of one vehicle.
class CUnkForceEffects {
public:
    CUnkForceEffects(
        CUnkForcedVehicle* p_vehicle,
        int p_keyCount,
        CUnkCurveKey* p_keys,
        int p_listedCount,
        CUnkListed** p_listed,
        void* p_owner,
        int p_count);

    int m_count;                     // 0x00
    int m_unk0x04;                   // 0x04
    int m_unk0x08;                   // 0x08
    float m_unk0x0c;                 // 0x0c
    int m_unk0x10;                   // 0x10
    int m_unk0x14;                   // 0x14
    bool m_unk0x18;                  // 0x18
    bool m_unk0x19;                  // 0x19
    CUnkForcedVehicle* m_vehicle;    // 0x1c
    CUnkInlineRow m_first;           // 0x20
    CUnkInlineRow m_second;          // 0x2c
    CUnkCurveOwner m_curve;          // 0x38
    CUnkClearedFour m_cleared;       // 0x9c
    CUnkListOfListed m_list;         // 0xb0
    CUnkWheelRows m_wheels;          // 0xd8
    CUnkSuspensionRows m_suspension; // 0x108
};

// FUNCTION: KNIGHTRIDER 0x004c9dd0
CUnkForceEffects::CUnkForceEffects(
    CUnkForcedVehicle* p_vehicle,
    int p_keyCount,
    CUnkCurveKey* p_keys,
    int p_listedCount,
    CUnkListed** p_listed,
    void* p_owner,
    int p_count)
    : m_count(p_count), m_unk0x04(0), m_unk0x08(0), m_unk0x0c(1.0f), m_unk0x10(0), m_unk0x14(0), m_unk0x18(false),
      m_unk0x19(false), m_vehicle(p_vehicle),
      m_curve(p_keyCount, p_keys, p_vehicle->Unk0x00Second(), p_vehicle->Unk0x00First()),
      m_list(p_listedCount, p_listed, p_owner), m_wheels(p_count), m_suspension(p_vehicle, p_count)
{
    for (int i = 0; i < m_count; i++) {
        m_first.Add(0);
        m_second.Add(0);
    }
}
