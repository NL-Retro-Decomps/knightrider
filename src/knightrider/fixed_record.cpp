// The base of the records and the kinds of property. The names are ours, apart from the class names.

#include "fixed_record.h"

#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x0043f080
CFixedPropInt::CFixedPropInt(const DaviString& p_name)
{
}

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

// STUB: KNIGHTRIDER 0x0043f6f0
void CFixedPropFK::SetTarget(const DaviString& p_name)
{
}

// STUB: KNIGHTRIDER 0x0043f7d0
void CFixedPropFKList::SetTarget(const DaviString& p_name)
{
}

// FUNCTION: KNIGHTRIDER 0x0043f8e0
CFixedRecord::CFixedRecord()
{
    {
        CFixedPropIntType type;
        m_unk0x08 = Add("Id", type);
    }
}

// STUB: KNIGHTRIDER 0x0043fa20
CDaviRCPtr<CFixedProperty> CFixedRecord::Add(const DaviString& p_name, const CFixedPropertyType& p_type)
{
    CDaviRCPtr<CFixedProperty> property = p_type.Create(p_name);
    m_properties.Add(property);
    return property;
}
