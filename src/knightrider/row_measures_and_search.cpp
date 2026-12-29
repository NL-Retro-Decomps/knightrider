// A few calculations and an append of bytes. The names are ours.

#include <new.h>

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CUnkNumberedB : public CDaviRC {};

class CUnkRoundRobinOwnerB {
public:
    CDaviRCPtr<CUnkNumberedB> Unk0x004c6f40(int p_number); // round_robin_rows.cpp
};

class CUnkGroupOfRows {
public:
    float Unk0x004c60d0(); // input_device_updates.cpp
};

struct CUnkRowHolder {
    char m_unk0x00[0x7c];
    CUnkRoundRobinOwnerB m_rows; // 0x7c
};

struct CUnkRowSource {
    char m_unk0x00[0x08];
    char* m_holder; // 0x08
};

class CUnkRowGap {
public:
    float Unk0x005079a0(const CUnkRowSource* p_source);

    static float Gap(CUnkNumberedB* p_first, CUnkNumberedB* p_second)
    {
        return reinterpret_cast<CUnkGroupOfRows*>(p_second)->Unk0x004c60d0()
               - reinterpret_cast<CUnkGroupOfRows*>(p_first)->Unk0x004c60d0();
    }

    char m_unk0x00[0x160];
    int m_first;  // 0x160
    int m_second; // 0x164
};

// How far the second row is ahead of the first one.
// FUNCTION: KNIGHTRIDER 0x005079a0
float CUnkRowGap::Unk0x005079a0(const CUnkRowSource* p_source)
{
    CUnkRoundRobinOwnerB* rows = &reinterpret_cast<CUnkRowHolder*>(p_source->m_holder)->m_rows;
    CDaviRCPtr<CUnkNumberedB> first = rows->Unk0x004c6f40(m_first);
    CDaviRCPtr<CUnkNumberedB> second = rows->Unk0x004c6f40(m_second);
    return Gap(first.Get(), second.Get());
}

class CUnkFormula {
public:
    float Unk0x004ded10(float p_value); // sibling_shapes.cpp

    char m_unk0x00[0x3c];
};

static const float c_limit = 2.0f;

class CUnkAxleCurves {
public:
    float Unk0x004ce460(float p_value, int p_wheel);

    char m_unk0x00[0x1b4];
    int m_wheels;        // 0x1b4
    char m_unk0x1b8[0x1bc - 0x1b8];
    float m_frontScale;  // 0x1bc
    float m_rearScale;   // 0x1c0
    float m_frontOffset; // 0x1c4
    float m_rearOffset;  // 0x1c8
    char m_unk0x1cc[0x200 - 0x1cc];
    CUnkFormula m_front; // 0x200
    CUnkFormula m_rear;  // 0x23c
};

// The value through the curve of one axle, without its sign.
// Does not match yet: the original leaves the two factors on the floating-point stack in another order.
// FUNCTION: KNIGHTRIDER 0x004ce460
float CUnkAxleCurves::Unk0x004ce460(float p_value, int p_wheel)
{
    if (p_value > c_limit) {
        p_value = c_limit;
    }
    float value;
    float scale;
    float offset;
    if ((m_wheels == 4 && (p_wheel == 0 || p_wheel == 1)) || (m_wheels == 2 && p_wheel == 0)) {
        value = m_front.Unk0x004ded10(p_value);
        scale = m_frontScale;
        offset = m_frontOffset;
    }
    else {
        value = m_rear.Unk0x004ded10(p_value);
        scale = m_rearScale;
        offset = m_rearOffset;
    }
    float result = scale * value + offset;
    if (result < 0.0f) {
        result = -result;
    }
    return result;
}

class CUnk0x004862f0 {
public:
    float Unk0x004862f0(); // leaf_getters.cpp
};

class CUnk0x00486300 {
public:
    float Unk0x00486300(); // leaf_getters.cpp
};

struct CUnkPoint2 {
    CUnkPoint2(float p_x, float p_y) : m_x(p_x), m_y(p_y) {}

    float m_x;
    float m_y;
};

struct CUnkAspect {
    char m_unk0x00[0x1414];
    float m_width;  // 0x1414
    float m_height; // 0x1418
};

class CUnkScaledBar {
public:
    CUnkPoint2 Unk0x004a3830(void* p_meter);

    char m_unk0x00[0x3c];
    CUnkAspect* m_aspect; // 0x3c
    char m_unk0x40[0x78 - 0x40];
    float m_size; // 0x78
};

// The size of the bar for how full the meter is.
// FUNCTION: KNIGHTRIDER 0x004a3830
CUnkPoint2 CUnkScaledBar::Unk0x004a3830(void* p_meter)
{
    if (static_cast<CUnk0x004862f0*>(p_meter)->Unk0x004862f0() > 0.0f) {
        float level = static_cast<CUnk0x00486300*>(p_meter)->Unk0x00486300();
        float part = level / static_cast<CUnk0x004862f0*>(p_meter)->Unk0x004862f0();
        return CUnkPoint2(m_aspect->m_width / m_aspect->m_height * part * m_size, m_size);
    }
    return CUnkPoint2(0.0f, m_size);
}

// As DaviArray, with everything put in place.
template <class T>
struct CUnkGrownRow {
    __forceinline void Add(const T& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > (int) (0x7fffffff / sizeof(T))) {
                capacity = 0x7fffffff / sizeof(T);
            }
            T* items = (T*) operator new(capacity * sizeof(T));
            T* target = items;
            T* end = m_items + m_count;
            for (T* source = m_items; source != end; source++, target++) {
                new (target) T(*source);
            }
            operator delete(m_items);
            m_capacity = capacity;
            m_items = items;
        }
        new (m_items + m_count) T(p_item);
        m_count++;
    }

    T* m_items;     // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

class CUnkByteStore {
public:
    bool Unk0x004bfae0(const char* p_data, int p_count);

    char m_unk0x00[0x08];
    CUnkGrownRow<char> m_bytes; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x004bfae0
bool CUnkByteStore::Unk0x004bfae0(const char* p_data, int p_count)
{
    for (int i = 0; i < p_count; i++) {
        m_bytes.Add(p_data[i]);
    }
    return true;
}
