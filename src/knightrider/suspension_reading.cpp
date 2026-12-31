// Reads where a wheel sits from the vehicle's settings. All names are ours.

#include "davi_string.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "ini_file.h"

class CUnk0x004dd880 {
public:
    float Unk0x004dd880(int p_index); // small_families.cpp
};

// A counted object without the -1 on its release.
struct CUnkSuspensionPart {
    virtual ~CUnkSuspensionPart();

    void AddRef() { m_refs++; }
    __forceinline void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkSuspensionState;

struct CUnkWheelPlace {
    CUnkWheelPlace() {}
    CUnkWheelPlace(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x;
    float m_y;
    float m_z;
};

class CUnkSuspension {
public:
    void Unk0x00507310(
        CUnkSuspensionPart* p_part,
        CDaviSettingList* p_file,
        const DaviString& p_name,
        const CUnkSuspensionState* p_state,
        int p_unused
    );
    void Unk0x00507680(CUnkSuspensionPart* p_part, const CUnkSuspensionState* p_state); // vehicle_steps_two.cpp

    CDaviRCPtr<CUnkSuspensionPart> m_part; // 0x00
    int m_wheel;                           // 0x04
    char m_unk0x08[0x54 - 8];
    CUnkWheelPlace m_offset; // 0x54
};

// FUNCTION: KNIGHTRIDER 0x00507310
void CUnkSuspension::Unk0x00507310(
    CUnkSuspensionPart* p_part,
    CDaviSettingList* p_file,
    const DaviString& p_name,
    const CUnkSuspensionState* p_state,
    int p_unused
)
{
    CDaviSettingCategory* section = p_file->Unk0x004dc210("wheel");
    CUnk0x004dd880* info = reinterpret_cast<CUnk0x004dd880*>(section->Unk0x004dca10("offsetfromphysics", "0,0,0"));
    float x = info->Unk0x004dd880(0);
    float y = info->Unk0x004dd880(1);
    float z = info->Unk0x004dd880(2);
    m_offset = CUnkWheelPlace(x, y, z);
    if (p_name.FindNoCase("wheel left front", 0) == 0) {
        m_wheel = 0;
    }
    else if (p_name.FindNoCase("wheel right rear", 0) == 0) {
        m_wheel = 3;
    }
    else if (p_name.FindNoCase("wheel left rear", 0) == 0) {
        m_wheel = 2;
    }
    else if (p_name.FindNoCase("wheel right front", 0) == 0) {
        m_wheel = 1;
    }
    Unk0x00507680(p_part, p_state);
    m_part = p_part;
}
