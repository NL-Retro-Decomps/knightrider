#ifndef FIXED_RECORD_H
#define FIXED_RECORD_H

// The fixed database: records with named properties. The class names are the game's (from its RTTI).
// Members and functions are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"

// VTABLE: KNIGHTRIDER 0x0060ff98
class CFixedProperty : public CDaviRC {
public:
    CFixedProperty(const DaviString& p_name);

    virtual void* Unk0x0043f070();                          // vtable+0x04
    virtual void Load(CDaviSettingCategory* p_category) = 0; // vtable+0x08

    DaviString* Unk0x0043fcb0();

protected:
    DaviString m_name; // 0x08
};

// VTABLE: KNIGHTRIDER 0x0060ffa8
class CFixedPropInt : public CFixedProperty {
public:
    CFixedPropInt(const DaviString& p_name);

    virtual void* Unk0x0043f070();
    virtual void Load(CDaviSettingCategory* p_category);

protected:
    int m_unk0x0c; // 0x0c
};

// VTABLE: KNIGHTRIDER 0x0060ffd8
class CFixedPropIntList : public CFixedProperty {
public:
    CFixedPropIntList(const DaviString& p_name);

    virtual void* Unk0x0043f070();
    virtual void Load(CDaviSettingCategory* p_category);

    int Unk0x0043f280(int p_index);
    unsigned int Unk0x00556ea0();

protected:
    DaviArray<int> m_unk0x0c; // 0x0c
};

// VTABLE: KNIGHTRIDER 0x0060ffb8
class CFixedPropFloat : public CFixedProperty {
public:
    CFixedPropFloat(const DaviString& p_name);

    virtual void* Unk0x0043f070();
    virtual void Load(CDaviSettingCategory* p_category);

protected:
    float m_unk0x0c; // 0x0c
};

// VTABLE: KNIGHTRIDER 0x0060ffe8
class CFixedPropFloatList : public CFixedProperty {
public:
    CFixedPropFloatList(const DaviString& p_name);

    virtual void* Unk0x0043f070();
    virtual void Load(CDaviSettingCategory* p_category);

    float Unk0x0043f4d0(int p_index);

protected:
    DaviArray<float> m_unk0x0c; // 0x0c
};

// VTABLE: KNIGHTRIDER 0x0060ffc8
class CFixedPropString : public CFixedProperty {
public:
    CFixedPropString(const DaviString& p_name);

    virtual void* Unk0x0043f070();
    virtual void Load(CDaviSettingCategory* p_category);

protected:
    DaviString m_unk0x0c; // 0x0c
};

// VTABLE: KNIGHTRIDER 0x0060fff8
class CFixedPropFK : public CFixedPropInt {
public:
    CFixedPropFK(const DaviString& p_name);

    virtual void* Unk0x0043f070();

    void SetTarget(const DaviString& p_name);

private:
    DaviString m_unk0x10; // 0x10
    int m_unk0x14;        // 0x14
};

// VTABLE: KNIGHTRIDER 0x00610008
class CFixedPropFKList : public CFixedPropIntList {
public:
    CFixedPropFKList(const DaviString& p_name);

    virtual void* Unk0x0043f070();
    virtual void Load(CDaviSettingCategory* p_category);

    void SetTarget(const DaviString& p_name);
    int Unk0x0043f7e0(int p_index);
    void Unk0x0043f7f0(int p_value, int p_index);

private:
    DaviString m_unk0x18;     // 0x18
    DaviArray<int> m_unk0x1c; // 0x1c
};

// Makes a property of one kind.
class CFixedPropertyType {
public:
    virtual CDaviRCPtr<CFixedProperty> Create(const DaviString& p_name) const = 0; // vtable+0x00
};

// VTABLE: KNIGHTRIDER 0x00610018
class CFixedPropIntType : public CFixedPropertyType {
public:
    virtual CDaviRCPtr<CFixedProperty> Create(const DaviString& p_name) const;
};

// VTABLE: KNIGHTRIDER 0x00616940
class CFixedPropIntListType : public CFixedPropertyType {
public:
    virtual CDaviRCPtr<CFixedProperty> Create(const DaviString& p_name) const;
};

// VTABLE: KNIGHTRIDER 0x006169e8
class CFixedPropFloatType : public CFixedPropertyType {
public:
    virtual CDaviRCPtr<CFixedProperty> Create(const DaviString& p_name) const;
};

// VTABLE: KNIGHTRIDER 0x00616958
class CFixedPropFloatListType : public CFixedPropertyType {
public:
    virtual CDaviRCPtr<CFixedProperty> Create(const DaviString& p_name) const;
};

// VTABLE: KNIGHTRIDER 0x00616930
class CFixedPropStringType : public CFixedPropertyType {
public:
    virtual CDaviRCPtr<CFixedProperty> Create(const DaviString& p_name) const;
};

// VTABLE: KNIGHTRIDER 0x00616948
class CFixedPropFKType : public CFixedPropertyType {
public:
    virtual CDaviRCPtr<CFixedProperty> Create(const DaviString& p_name) const;
};

// VTABLE: KNIGHTRIDER 0x00616920
class CFixedPropFKListType : public CFixedPropertyType {
public:
    virtual CDaviRCPtr<CFixedProperty> Create(const DaviString& p_name) const;
};

// VTABLE: KNIGHTRIDER 0x00610020
class CFixedRecord : public CDaviRC {
public:
    CFixedRecord();
    CDaviRCPtr<CFixedProperty> Add(const DaviString& p_name, const CFixedPropertyType& p_type);

protected:
    CDaviRCPtr<CFixedProperty> m_unk0x08;                 // 0x08
    DaviArray<CDaviRCPtr<CFixedProperty> > m_properties; // 0x0c
};

#endif
