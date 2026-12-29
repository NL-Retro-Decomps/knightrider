// Stand-ins for base classes that are not declared yet: only the constructor that a derived class calls, and a
// virtual destructor so that the table pointer exists. The names and the parameter types are ours.

#ifndef UNK_BASES_H
#define UNK_BASES_H

class CGeneralVehicle;
class DaviString;
class CKittVehicle;
class CPlayerVehicle;

class CUnkBase0x004d8d50 {
public:
    CUnkBase0x004d8d50(void* p_unk1, void* p_unk2);
    virtual ~CUnkBase0x004d8d50();
};

class CUnkBase0x0050ed30 {
public:
    CUnkBase0x0050ed30(void* p_unk);
    virtual ~CUnkBase0x0050ed30();
};

// The base of the respawn trigger's type (0x52e1d0) is a class of the program.
#include "object_types.h"

// VTABLE: KNIGHTRIDER 0x00614f0c
class CVehicle;
class CVehicleType {
public:
    CVehicleType(void* p_unk);
    CVehicle* Unk0x0050ed60(void* p_unk);

public:
    virtual ~CVehicleType();
};

// VTABLE: KNIGHTRIDER 0x00614f0c
class CPlayerVehicleType : public CVehicleType {
public:
    CPlayerVehicleType(void* p_unk);
public:
    CPlayerVehicle* Unk0x00509700(void* p_unk);

public:
    virtual ~CPlayerVehicleType();
};

// VTABLE: KNIGHTRIDER 0x0060f050
class CGeneralVehicleType : public CPlayerVehicleType {
public:
    CGeneralVehicleType(void* p_unk);
public:
    CGeneralVehicle* Unk0x00421f50(void* p_unk);

public:
    virtual ~CGeneralVehicleType();
};

// VTABLE: KNIGHTRIDER 0x0060f63c
class CKittVehicleType : public CPlayerVehicleType {
public:
    CKittVehicleType(void* p_unk);
public:
    CKittVehicle* Unk0x0042c660(void* p_unk);

public:
    virtual ~CKittVehicleType();
};

#endif
