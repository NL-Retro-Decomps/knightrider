// Small methods of a level node, a save game, an input device, a log file and a few holders. CDaviGameLevelNodeInfo
// and CDaviMemoryCardPC::CSaveGamePC are the game's names (from its RTTI); the other names and all members are ours.

#include <stdio.h>

#include "davi_array.h"
#include "davi_string.h"

#pragma auto_inline(off)

class CUnkPlainCounted {
public:
    virtual ~CUnkPlainCounted();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkPlainHandle {
    ~CUnkPlainHandle()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkPlainCounted* m_object;
};

class CUnkListWithHandle {
public:
    ~CUnkListWithHandle();

    CUnkPlainHandle m_handle;  // 0x00
    DaviArray<int> m_values; // 0x04
};

// FUNCTION: KNIGHTRIDER 0x004b0390
CUnkListWithHandle::~CUnkListWithHandle()
{
}

class CUnkShadow {
public:
    ~CUnkShadow(); // at 0x006058b0
};

class CUnkShadowOwner {
public:
    virtual void v00();
    virtual void Unk0x04();

    void Unk0x004b51e0();

    char m_unk0x04[0x5c - 4];
    CUnkShadow* m_shadow; // 0x5c
};

// FUNCTION: KNIGHTRIDER 0x004b51e0
void CUnkShadowOwner::Unk0x004b51e0()
{
    if (m_shadow) {
        delete m_shadow;
        m_shadow = 0;
    }
    Unk0x04();
}

class CUnkNodeContent {
public:
    virtual ~CUnkNodeContent();
};

// VTABLE: KNIGHTRIDER 0x00612d4c
class CDaviGameLevelNodeInfo {
public:
    CDaviGameLevelNodeInfo(int p_unk0, int p_unk1, int p_unk2);
    virtual ~CDaviGameLevelNodeInfo();

    void Unk0x004b5be0(int p_unk0, int p_unk1, int p_unk2); // game_level_node_settings.cpp

    bool m_owns;                // 0x04
    CUnkNodeContent* m_content; // 0x08
};

// SYNTHETIC: KNIGHTRIDER 0x004b5ba0
// CDaviGameLevelNodeInfo::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x004b5b70
CDaviGameLevelNodeInfo::CDaviGameLevelNodeInfo(int p_unk0, int p_unk1, int p_unk2)
{
    Unk0x004b5be0(p_unk0, p_unk1, p_unk2);
}

// Inlinable, so that the deleting destructor takes it in.
#pragma auto_inline(on)
// FUNCTION: KNIGHTRIDER 0x004b5e70
CDaviGameLevelNodeInfo::~CDaviGameLevelNodeInfo()
{
    if (m_owns) {
        if (m_content) {
            delete m_content;
        }
        m_owns = false;
    }
    m_content = 0;
}
#pragma auto_inline(off)

class CUnkListenerOf {
public:
    virtual void v00();
    virtual void Unk0x04(void* p_owner);
};

class CUnkListenedTo {
public:
    void Unk0x004b7d40();

    char m_unk0x00[0x40];
    CUnkListenerOf* m_listener; // 0x40
};

// FUNCTION: KNIGHTRIDER 0x004b7d40
void CUnkListenedTo::Unk0x004b7d40()
{
    if (m_listener) {
        m_listener->Unk0x04(this);
    }
}

class CUnkFirstAsked {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual bool Unk0x0c();
};

class CUnkSecondAsked {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual bool Unk0x20();
};

class CUnkAskingVehicle {
public:
    bool Unk0x004b9d20();

    char m_unk0x00[0x74];
    bool m_active; // 0x74
    char m_unk0x75[0xc4 - 0x75];
    CUnkFirstAsked* m_first;   // 0xc4
    CUnkSecondAsked* m_second; // 0xc8
};

// FUNCTION: KNIGHTRIDER 0x004b9d20
bool CUnkAskingVehicle::Unk0x004b9d20()
{
    if (m_active) {
        if (m_first && m_first->Unk0x0c()) {
            return true;
        }
        if (m_second && m_second->Unk0x20()) {
            return true;
        }
    }
    return false;
}

struct CUnkWorldStep {
    char m_unk0x00[0x98];
    int m_step; // 0x98
};

class CUnkFollowedBody {
public:
    void Unk0x004ccf60();
    void Unk0x004b9fd0();

    char m_unk0x00[0xa4];
    int m_step; // 0xa4
    char m_unk0xa8[0xc0 - 0xa8];
    CUnkWorldStep* m_world; // 0xc0
};

// FUNCTION: KNIGHTRIDER 0x004b9fd0
void CUnkFollowedBody::Unk0x004b9fd0()
{
    if (m_step != m_world->m_step) {
        Unk0x004ccf60();
    }
}

// The settings of a placeholder. The same class is in placeholder_replacing.cpp, with names for the members, and
// 0x004bcb50 in launch_settings.cpp reads them (there CUnk0x004bcb50).
class CUnkReplaceSettings {
public:
    CUnkReplaceSettings();

    bool m_unk0x00;
    bool m_unk0x01;
    DaviString m_unk0x04;
    DaviString m_unk0x08;
    DaviString m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
};

// FUNCTION: KNIGHTRIDER 0x004bccd0
CUnkReplaceSettings::CUnkReplaceSettings() : m_unk0x00(true), m_unk0x01(false), m_unk0x10(0), m_unk0x14(0), m_unk0x18(0)
{
}

class CUnkMarkedSetup {
public:
    void Unk0x004c48a0();
    void Unk0x004c48b0();

    char m_unk0x00[0x14];
    bool m_done; // 0x14
};

// FUNCTION: KNIGHTRIDER 0x004c48a0
void CUnkMarkedSetup::Unk0x004c48a0()
{
    Unk0x004c48b0();
    m_done = true;
}

struct CUnkFoundValue {
    char m_unk0x00[0x14];
    float m_value; // 0x14
};

class CUnkValueTable {
public:
    float Unk0x004c4fa0(int p_unk0, int p_unk1);
    CUnkFoundValue* Unk0x004c4fd0(int p_unk0, int p_unk1);
};

// FUNCTION: KNIGHTRIDER 0x004c4fa0
float CUnkValueTable::Unk0x004c4fa0(int p_unk0, int p_unk1)
{
    CUnkFoundValue* found = Unk0x004c4fd0(p_unk0, p_unk1);
    if (found) {
        return found->m_value;
    }
    return 0.0f;
}

extern const bool g_unk0x0065ad65;

class CUnkLogFile {
public:
    void Unk0x004c5140();
    void Unk0x004c5160();
    void Unk0x004c51a0(const DaviString& p_line);

    DaviString m_path; // 0x00
    FILE* m_file;      // 0x04
    int m_unk0x08;
    bool m_enabled; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x004c5140
void CUnkLogFile::Unk0x004c5140()
{
    if (m_file) {
        fclose(m_file);
        m_file = 0;
    }
}

// FUNCTION: KNIGHTRIDER 0x004c5160
void CUnkLogFile::Unk0x004c5160()
{
    if (g_unk0x0065ad65 && m_enabled) {
        m_unk0x08 = 0;
        m_file = fopen(m_path.Text(), "a+");
        if (!m_file) {
            m_enabled = false;
        }
    }
}

// Writes one line, and closes the file after more than ten.
// FUNCTION: KNIGHTRIDER 0x004c51a0
void CUnkLogFile::Unk0x004c51a0(const DaviString& p_line)
{
    if (g_unk0x0065ad65) {
        if (!m_file && m_enabled) {
            m_unk0x08 = 0;
            m_file = fopen(m_path.Text(), "a+");
            if (!m_file) {
                m_enabled = false;
            }
        }
        if (m_file) {
            fprintf(m_file, "%s\n", p_line.Text());
            if (m_unk0x08 > 10) {
                if (m_file) {
                    fclose(m_file);
                    m_file = 0;
                }
                m_unk0x08 = 0;
            }
        }
    }
}

class CUnkWheelGroups {
public:
    bool Unk0x004c5ff0();
    bool Unk0x004c6030();
    int Unk0x004c6070();
    int Unk0x004c60a0();
};

// FUNCTION: KNIGHTRIDER 0x004c6070
int CUnkWheelGroups::Unk0x004c6070()
{
    return Unk0x004c5ff0() && !Unk0x004c6030() ? 1 : 0;
}

// FUNCTION: KNIGHTRIDER 0x004c60a0
int CUnkWheelGroups::Unk0x004c60a0()
{
    return Unk0x004c6030() && !Unk0x004c5ff0() ? 1 : 0;
}

class CUnkEnumerated {
public:
    void Unk0x004c62c0(int p_device);
    bool Unk0x004c63a0(int p_type, int p_flags, int p_which);

    char m_unk0x00[0x48];
    int m_device; // 0x48
};

// GLOBAL: KNIGHTRIDER 0x0065b514
int g_unk0x0065b514;

// GLOBAL: KNIGHTRIDER 0x0065b518
int g_unk0x0065b518;

// FUNCTION: KNIGHTRIDER 0x004c6120
int __stdcall Unk0x004c6120(int p_device, CUnkEnumerated* p_list)
{
    if (g_unk0x0065b518 == g_unk0x0065b514) {
        p_list->Unk0x004c62c0(p_device);
        return 0;
    }
    g_unk0x0065b518++;
    return 1;
}

// The part of IDirectInput that is used here.
struct CUnkDeviceEnumerator {
    virtual void __stdcall V0();
    virtual void __stdcall V1();
    virtual void __stdcall V2();
    virtual void __stdcall V3();
    virtual int __stdcall EnumDevices(int p_type, int(__stdcall* p_callback)(int, CUnkEnumerated*),
                                      CUnkEnumerated* p_context, int p_flags); // vtable+0x10
};

int Unk0x004c6290(); // trivial_methods.cpp

// FUNCTION: KNIGHTRIDER 0x004c63a0
bool CUnkEnumerated::Unk0x004c63a0(int p_type, int p_flags, int p_which)
{
    g_unk0x0065b514 = p_which;
    g_unk0x0065b518 = 0;
    reinterpret_cast<CUnkDeviceEnumerator*>(Unk0x004c6290())->EnumDevices(p_type, Unk0x004c6120, this, p_flags);
    return m_device ? true : false;
}

class CUnkForwardedDevice {
public:
    void Unk0x004c0f60(int p_unk0, int p_unk1);

    char m_unk0x00[0x14];
    class CPhysicalVehicle* m_body; // 0x14
};

struct CUnkForceVector {
    CUnkForceVector& operator+=(const CUnkForceVector& p_other)
    {
        m_x += p_other.m_x;
        m_y += p_other.m_y;
        m_z += p_other.m_z;
        return *this;
    }

    float m_x;
    float m_y;
    float m_z;
};

class CUnkForceState {
public:
    CUnkForceState(); // force_system_constructor.cpp

    CUnkForceVector m_forces[13]; // 0x00
    CUnkForceVector m_torque;     // 0x9c
    bool m_active;                // 0xa8

    void Add(const CUnkForceState& p_other)
    {
        for (int i = 0; i < 13; i++) {
            m_forces[i] += p_other.m_forces[i];
        }
        m_torque += p_other.m_torque;
    }
};

class CUnkForceMaker {
public:
    virtual void v00();
    virtual CUnkForceState* Unk0x04(int p_unk);
};

struct CUnkSlotSource;

class CUnkSlotFiller {
public:
    void Unk0x004d25a0(CUnkSlotSource* p_source); // leaf_methods_three.cpp
};

// The vehicle of the physics; CPhysicalVehicle is the game's name (from its RTTI).
class CPhysicalVehicle {
public:
    void Unk0x004cdff0(int p_unk0, int p_unk1); // physvehicle_driving.cpp
    void Unk0x004ccba0(int p_unk);

    char m_unk0x00[0x44];
    CUnkForceMaker** m_makers; // 0x44
    int m_makerCount;          // 0x48
    char m_unk0x4c[4];
    CUnkSlotFiller* m_filler; // 0x50
    char m_unk0x54[4];
    bool m_still; // 0x58, nothing was applied the last time
};

// The forces of every maker are added up; one time without any is handed on too.
// FUNCTION: KNIGHTRIDER 0x004ccba0
void CPhysicalVehicle::Unk0x004ccba0(int p_unk)
{
    CUnkForceState total;
    bool any = false;
    for (int i = 0; i < m_makerCount; i++) {
        CUnkForceState* state = m_makers[i]->Unk0x04(p_unk);
        if (state->m_active) {
            total.Add(*state);
            any = true;
        }
    }
    if (any || !m_still) {
        if (m_filler) {
            m_filler->Unk0x004d25a0(reinterpret_cast<CUnkSlotSource*>(&total));
        }
        if (!any) {
            m_still = true;
        }
        else {
            m_still = false;
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x004c0f60
void CUnkForwardedDevice::Unk0x004c0f60(int p_unk0, int p_unk1)
{
    m_body->Unk0x004cdff0(p_unk0, p_unk1);
    m_body->Unk0x004ccba0(p_unk1);
}

class CDaviMemoryCardPC {
public:
    class CSaveGamePC {
    public:
        CSaveGamePC(CDaviMemoryCardPC* p_card)
            : m_card(p_card), m_unk0x08(0), m_unk0x0c(0), m_unk0x10(0), m_unk0x14(0)
        {
        }
        virtual ~CSaveGamePC();

        CDaviMemoryCardPC* m_card; // 0x04
        int m_unk0x08;
        int m_unk0x0c;
        int m_unk0x10;
        int m_unk0x14;
    };

    CSaveGamePC* Unk0x004bfbd0();
};

// FUNCTION: KNIGHTRIDER 0x004bfbd0
CDaviMemoryCardPC::CSaveGamePC* CDaviMemoryCardPC::Unk0x004bfbd0()
{
    return new CSaveGamePC(this);
}
