// The base of the records and the kinds of property. The names are ours, apart from the class names.

#include "fixed_record.h"

CDaviRCPtr<CDaviRC>* Unk0x004c9460(
    CDaviRCPtr<CDaviRC>* p_first,
    CDaviRCPtr<CDaviRC>* p_last,
    CDaviRCPtr<CDaviRC>* p_to); // leaf_methods_twelve.cpp

// The row of the properties, as DaviArray with everything put in place.
struct CUnkPropertyRow {
    void Add(const CDaviRCPtr<CFixedProperty>& p_property)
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
        new (m_items + m_count) CDaviRCPtr<CFixedProperty>(p_property);
        m_count++;
    }

    CDaviRCPtr<CDaviRC>* m_items;
    int m_count;
    int m_capacity;
};

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x0043eef0
CDaviRCPtr<CFixedProperty> CFixedPropIntType::Create(const DaviString& p_name) const
{
    return new CFixedPropInt(p_name);
}

// FUNCTION: KNIGHTRIDER 0x0043ef20
CDaviRCPtr<CFixedProperty> CFixedPropIntListType::Create(const DaviString& p_name) const
{
    return new CFixedPropIntList(p_name);
}

// FUNCTION: KNIGHTRIDER 0x0043ef50
CDaviRCPtr<CFixedProperty> CFixedPropFloatType::Create(const DaviString& p_name) const
{
    return new CFixedPropFloat(p_name);
}

// FUNCTION: KNIGHTRIDER 0x0043ef80
CDaviRCPtr<CFixedProperty> CFixedPropFloatListType::Create(const DaviString& p_name) const
{
    return new CFixedPropFloatList(p_name);
}

// FUNCTION: KNIGHTRIDER 0x0043efb0
CDaviRCPtr<CFixedProperty> CFixedPropStringType::Create(const DaviString& p_name) const
{
    return new CFixedPropString(p_name);
}

// FUNCTION: KNIGHTRIDER 0x0043efe0
CDaviRCPtr<CFixedProperty> CFixedPropFKType::Create(const DaviString& p_name) const
{
    return new CFixedPropFK(p_name);
}

// FUNCTION: KNIGHTRIDER 0x0043f010
CDaviRCPtr<CFixedProperty> CFixedPropFKListType::Create(const DaviString& p_name) const
{
    return new CFixedPropFKList(p_name);
}

// FUNCTION: KNIGHTRIDER 0x0043f8e0
CFixedRecord::CFixedRecord()
{
    {
        CFixedPropIntType type;
        m_unk0x08 = Add("Id", type);
    }
}

// FUNCTION: KNIGHTRIDER 0x0043fa20
CDaviRCPtr<CFixedProperty> CFixedRecord::Add(const DaviString& p_name, const CFixedPropertyType& p_type)
{
    CDaviRCPtr<CFixedProperty> property = p_type.Create(p_name);
    reinterpret_cast<CUnkPropertyRow*>(&m_properties)->Add(property);
    return property;
}

// The deleting destructor inlines Clear and DestroyItems, but not the
// CDaviRCPtr destructor inside the loop, at this depth.
#pragma inline_depth(5)

// SYNTHETIC: KNIGHTRIDER 0x0043f9a0
// CFixedRecord::`scalar deleting destructor'
