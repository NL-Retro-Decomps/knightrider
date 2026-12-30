// A graphical vehicle is made from a description. The class names CDaviGameObjectGraphicalVehicle and CDaviRC are the
// game's; the other names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

struct CUnkTriple3 {
    float m_x;
    float m_y;
    float m_z;
};

struct CUnkMatrix33 {
    float m_values[9];
};

// A counted object that keeps its count at 4 and is deleted without the count being marked.
class CUnkShared {
public:
    virtual ~CUnkShared();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkSharedPtr {
public:
    ~CUnkSharedPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    void operator=(CUnkShared* const& p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }

    CUnkShared* m_object;
};

class CUnkVehicleArgs {
public:
    CUnkVehicleArgs(); // leaf_constructors.cpp
    virtual void Unk0x00();

    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    CDaviRCPtr<CDaviRC> m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
    CUnkSharedPtr m_unk0x1c;
    CUnkMatrix33 m_rotation; // 0x20
    CUnkTriple3 m_place;     // 0x44
    DaviString m_name;       // 0x50
    bool m_unk0x54;
    bool m_unk0x55;
    bool m_unk0x56;
    bool m_unk0x57;
    bool m_unk0x58;
};

struct CUnkVehicleDescription {
    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
    DaviString m_name; // 0x0c
    int m_unk0x10;
    int m_unk0x14;
    CUnkShared* m_unk0x18;
    CUnkTriple3 m_place;     // 0x1c
    CUnkMatrix33 m_rotation; // 0x28
    char m_unk0x4c[0x58 - 0x4c];
    int m_unk0x58;
};

class CUnkVehicleSet;
class CDaviGameObjectGraphicalVehicle;
CDaviGameObjectGraphicalVehicle* Unk0x005039c0(int p_first, CUnkVehicleSet* p_set); // script_and_trigger_casts.cpp

class CUnkVehicleBuilder {
public:
    CDaviGameObjectGraphicalVehicle* Unk0x0050fb10(CUnkVehicleDescription* p_description, CUnkVehicleSet* p_set);
};

// FUNCTION: KNIGHTRIDER 0x0050fb10
CDaviGameObjectGraphicalVehicle* CUnkVehicleBuilder::Unk0x0050fb10(CUnkVehicleDescription* p_description,
                                                                   CUnkVehicleSet* p_set)
{
    CUnkVehicleArgs args;
    args.m_name = p_description->m_name;
    args.m_place = p_description->m_place;
    args.m_rotation = p_description->m_rotation;
    args.m_unk0x14 = p_description->m_unk0x10;
    args.m_unk0x1c = p_description->m_unk0x18;
    args.m_unk0x04 = p_description->m_unk0x58;
    args.m_unk0x08 = p_description->m_unk0x04;
    args.m_unk0x0c = p_description->m_unk0x08;
    return Unk0x005039c0(reinterpret_cast<int>(&args), p_set);
}
