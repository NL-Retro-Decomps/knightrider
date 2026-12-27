// Classes that more than one file needs. The class names are the game's (from its RTTI), the names of the
// functions and parameters are ours. They are declared only as far as needed.

#ifndef SHARED_BASES_H
#define SHARED_BASES_H

#include "object_types.h"

// VTABLE: KNIGHTRIDER 0x00612e9c
class CDaviGameObjectEntityType : public CDaviGameObjectType {
public:
    CDaviGameObjectEntityType(const DaviString& p_name);
};

// VTABLE: KNIGHTRIDER 0x00613f9c
class CRaceGameObjectEntityType : public CDaviGameObjectEntityType {
public:
    CRaceGameObjectEntityType(const DaviString& p_name);
    virtual ~CRaceGameObjectEntityType();
};

// VTABLE: KNIGHTRIDER 0x00615028
class CVehicleBaseType : public CRaceGameObjectEntityType {
public:
    CVehicleBaseType(const DaviString& p_name);
    virtual ~CVehicleBaseType();
};

class CRaceMenuRequesterType {
public:
    CRaceMenuRequesterType(void* p_unk);
    virtual ~CRaceMenuRequesterType();
};

// VTABLE: KNIGHTRIDER 0x006122a0
class CDaviMenuNodeType : public CDaviGameObjectType {
public:
    CDaviMenuNodeType(const DaviString& p_name)
        : CDaviGameObjectType(p_name)
    {
    }
    void* Unk0x0049de40();
};

// VTABLE: KNIGHTRIDER 0x0061100c
class CDaviMenuControlType : public CDaviMenuNodeType {
public:
    CDaviMenuControlType(const DaviString& p_name);
    void* Unk0x00491350();
};

// VTABLE: KNIGHTRIDER 0x00612fb4
class CDaviGameObjectPhantomType : public CDaviGameObjectType {
public:
    CDaviGameObjectPhantomType(const DaviString& p_name);
};

// VTABLE: KNIGHTRIDER 0x00611218
class CDaviMenuControlInteractiveType : public CDaviMenuControlType {
public:
    CDaviMenuControlInteractiveType(const DaviString& p_name);
    void* Unk0x00492540();
};

class CDaviMenuControlSlider;
class CDaviMenuControlState;

// VTABLE: KNIGHTRIDER 0x00612054
class CDaviMenuControlSliderType : public CDaviMenuControlInteractiveType {
public:
    CDaviMenuControlSliderType();
    CDaviMenuControlSlider* Unk0x0049cab0(void* p_unk);
    void* Unk0x0049caa0();
};

// VTABLE: KNIGHTRIDER 0x0061218c
class CDaviMenuControlStateType : public CDaviMenuControlType {
public:
    CDaviMenuControlStateType();
    CDaviMenuControlState* Unk0x0049d8b0(void* p_unk);
    void* Unk0x0049d8a0();
};

// VTABLE: KNIGHTRIDER 0x00612268
class CDaviMenuFocusFollowerType : public CDaviMenuNodeType {
public:
    CDaviMenuFocusFollowerType();
    void* Unk0x0049ddf0();
};

// VTABLE: KNIGHTRIDER 0x006123d0
class CDaviMenuRotatorType : public CDaviMenuNodeType {
public:
    CDaviMenuRotatorType();
    void* Unk0x004a20f0();
};

// VTABLE: KNIGHTRIDER 0x0061249c
class CDaviMenuTextType : public CDaviMenuNodeType {
public:
    CDaviMenuTextType();
    void* Unk0x004a32e0();
};

#endif
