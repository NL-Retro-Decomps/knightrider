// The kinds of property of the fixed database. The class names are the game's (from its RTTI); members and
// functions are ours.

#include "fixed_record.h"

#include <string.h>

inline int CompareNoCase(const DaviString& p_text, const char* p_other)
{
    return _strcmpi(p_text.Text(), p_other);
}

// The rows grow here: through DaviArray's own Add the compiler does not inline the growing.
class CUnkIntRow : public DaviArray<int> {
public:
    void Push(const int& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (m_count > 1 ? m_count : 1);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            int* items = (int*) operator new(capacity * sizeof(int));
            int* to = items;
            int* end = m_items + m_count;
            for (int* from = m_items; from != end; from++) {
                new (to) int(*from);
                to++;
            }
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) int(p_item);
        m_count++;
    }
};

class CUnkFloatRow : public DaviArray<float> {
public:
    void Push(const float& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (m_count > 1 ? m_count : 1);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            float* items = (float*) operator new(capacity * sizeof(float));
            float* to = items;
            float* end = m_items + m_count;
            for (float* from = m_items; from != end; from++) {
                new (to) float(*from);
                to++;
            }
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) float(p_item);
        m_count++;
    }
};

// GLOBAL: KNIGHTRIDER 0x00636c18
// g_unk0x00636c18
const char* g_unk0x00636c18 = "Empty";

// GLOBAL: KNIGHTRIDER 0x00636c1c
// g_unk0x00636c1c
const char* g_unk0x00636c1c = "Empty";

extern DaviString g_unk0x00659628;

#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x00556ea0
unsigned int CFixedPropIntList::Unk0x00556ea0()
{
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x0043f040
CFixedProperty::CFixedProperty(const DaviString& p_name) : m_name(p_name)
{
}

// FUNCTION: KNIGHTRIDER 0x0043f080
CFixedPropInt::CFixedPropInt(const DaviString& p_name) : CFixedProperty(p_name), m_unk0x0c(0)
{
}

// SYNTHETIC: KNIGHTRIDER 0x0043f120
// CFixedProperty::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x0043f0b0
void CFixedPropInt::Load(CDaviSettingCategory* p_category)
{
    m_unk0x0c = p_category->Unk0x004dca10(Unk0x0043fcb0()->Text(), "0")->Unk0x004dd850().ToInt();
}

// FUNCTION: KNIGHTRIDER 0x0043f100
CFixedPropFloat::CFixedPropFloat(const DaviString& p_name) : CFixedProperty(p_name), m_unk0x0c(0)
{
}

// FUNCTION: KNIGHTRIDER 0x0043f160
void CFixedPropFloat::Load(CDaviSettingCategory* p_category)
{
    m_unk0x0c = p_category->Unk0x004dca10(Unk0x0043fcb0()->Text(), "0.0")->Unk0x004dd850().ToFloat();
}

// FUNCTION: KNIGHTRIDER 0x0043f1b0
CFixedPropString::CFixedPropString(const DaviString& p_name) : CFixedProperty(p_name), m_unk0x0c(g_unk0x00659628)
{
}

// FUNCTION: KNIGHTRIDER 0x0043f1f0
void CFixedPropString::Load(CDaviSettingCategory* p_category)
{
    m_unk0x0c = p_category->Unk0x004dca10(Unk0x0043fcb0()->Text(), g_unk0x00659628.Text())->Unk0x004dd850();
}

// FUNCTION: KNIGHTRIDER 0x0043f240
CFixedPropIntList::CFixedPropIntList(const DaviString& p_name) : CFixedProperty(p_name)
{
}

// FUNCTION: KNIGHTRIDER 0x0043f280
int CFixedPropIntList::Unk0x0043f280(int p_index)
{
    return m_unk0x0c[p_index];
}

// FUNCTION: KNIGHTRIDER 0x0043f290
void CFixedPropIntList::Load(CDaviSettingCategory* p_category)
{
    DaviString value =
        p_category->Unk0x004dca10(Unk0x0043fcb0()->Text(), g_unk0x00636c18)->Unk0x004dd930(0);
    if (CompareNoCase(value, g_unk0x00636c18) != 0 && CompareNoCase(value, "") != 0) {
        unsigned int count = p_category->Unk0x004dca10(Unk0x0043fcb0()->Text(), "0")->Unk0x004dd910();
        for (unsigned int i = 0; i < count; i++) {
            int item = p_category->Unk0x004dca10(Unk0x0043fcb0()->Text(), "0")->Unk0x004dd930(i).ToInt();
            static_cast<CUnkIntRow&>(m_unk0x0c).Push(item);
        }
        return;
    }
    m_unk0x0c.Clear(false);
}

// FUNCTION: KNIGHTRIDER 0x0043f440
CFixedPropFloatList::CFixedPropFloatList(const DaviString& p_name) : CFixedProperty(p_name)
{
}

// SYNTHETIC: KNIGHTRIDER 0x0043f470
// CFixedPropIntList::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x0043f4d0
float CFixedPropFloatList::Unk0x0043f4d0(int p_index)
{
    return m_unk0x0c[p_index];
}

// FUNCTION: KNIGHTRIDER 0x0043f4e0
void CFixedPropFloatList::Load(CDaviSettingCategory* p_category)
{
    DaviString value =
        p_category->Unk0x004dca10(Unk0x0043fcb0()->Text(), g_unk0x00636c1c)->Unk0x004dd930(0);
    if (CompareNoCase(value, g_unk0x00636c1c) != 0 && CompareNoCase(value, "") != 0) {
        unsigned int count = p_category->Unk0x004dca10(Unk0x0043fcb0()->Text(), "0")->Unk0x004dd910();
        for (unsigned int i = 0; i < count; i++) {
            float item = p_category->Unk0x004dca10(Unk0x0043fcb0()->Text(), "0")->Unk0x004dd930(i).ToFloat();
            static_cast<CUnkFloatRow&>(m_unk0x0c).Push(item);
        }
        return;
    }
    m_unk0x0c.Clear(false);
}

// FUNCTION: KNIGHTRIDER 0x0043f690
CFixedPropFK::CFixedPropFK(const DaviString& p_name) : CFixedPropInt(p_name), m_unk0x10("")
{
}

// SYNTHETIC: KNIGHTRIDER 0x0043f6c0
// CFixedPropFK::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x0043f6f0
void CFixedPropFK::SetTarget(const DaviString& p_name)
{
    m_unk0x10 = p_name;
}

// FUNCTION: KNIGHTRIDER 0x0043f710
CFixedPropFKList::CFixedPropFKList(const DaviString& p_name) : CFixedPropIntList(p_name), m_unk0x18("")
{
}

// SYNTHETIC: KNIGHTRIDER 0x0043f750
// CFixedPropFKList::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x0043f7d0
void CFixedPropFKList::SetTarget(const DaviString& p_name)
{
    m_unk0x18 = p_name;
}

// FUNCTION: KNIGHTRIDER 0x0043f7e0
int CFixedPropFKList::Unk0x0043f7e0(int p_index)
{
    return m_unk0x1c[p_index];
}

// FUNCTION: KNIGHTRIDER 0x0043f7f0
void CFixedPropFKList::Unk0x0043f7f0(int p_value, int p_index)
{
    m_unk0x1c[p_index] = p_value;
}

// FUNCTION: KNIGHTRIDER 0x0043f810
void CFixedPropFKList::Load(CDaviSettingCategory* p_category)
{
    CFixedPropIntList::Load(p_category);
    for (unsigned int i = 0; i < Unk0x00556ea0(); i++) {
        static_cast<CUnkIntRow&>(m_unk0x1c).Push(0);
    }
}

// FUNCTION: KNIGHTRIDER 0x0043fcb0
DaviString* CFixedProperty::Unk0x0043fcb0()
{
    return &m_name;
}
