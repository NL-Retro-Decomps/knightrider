// Classes that more than one file needs. The class names are the game's (from its RTTI), the names of the
// functions and parameters are ours. They are declared only as far as needed.

#ifndef SHARED_BASES_H
#define SHARED_BASES_H

class CDaviGameObjectEntityType {
public:
    CDaviGameObjectEntityType(void* p_unk);
    virtual ~CDaviGameObjectEntityType();
};

// VTABLE: KNIGHTRIDER 0x00613f9c
class CRaceGameObjectEntityType : public CDaviGameObjectEntityType {
public:
    CRaceGameObjectEntityType(void* p_unk);
    virtual ~CRaceGameObjectEntityType();
};

// VTABLE: KNIGHTRIDER 0x00615028
class CVehicleBaseType : public CRaceGameObjectEntityType {
public:
    CVehicleBaseType(void* p_unk);
    virtual ~CVehicleBaseType();
};

class CRaceMenuRequesterType {
public:
    CRaceMenuRequesterType(void* p_unk);
    virtual ~CRaceMenuRequesterType();
};

class CDaviMenuNodeType {
public:
    CDaviMenuNodeType(void* p_unk);
    virtual ~CDaviMenuNodeType();
    void* Unk0x0049de40();
};

// VTABLE: KNIGHTRIDER 0x0061100c
class CDaviMenuControlType : public CDaviMenuNodeType {
public:
    CDaviMenuControlType(void* p_unk);
    void* Unk0x00491350();
};

#endif
