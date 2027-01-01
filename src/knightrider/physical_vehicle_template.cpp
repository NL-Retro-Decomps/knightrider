// The default values of the description from which the physics makes a vehicle. CPhysicalObjectTemplate and
// CPhysicalVehicleTemplate are the game's names (from its RTTI); members and the other names are ours.

#include "davi_string.h"

extern const float g_unk0x0060f730; // float_constants.cpp: 0.1

class CUnkPhysicsText {
public:
    ~CUnkPhysicsText(); // 0x00464600

    char* m_text; // 0x00
};

// In the RTTI IVP_Template_Real_Object stands between this class and CPhysicalObjectTemplate; it is left out here.
class IVP_Template_Object {
public:
    IVP_Template_Object();

    CUnkPhysicsText m_name; // 0x04
};

struct CUnkTemplatePoint {
    CUnkTemplatePoint() {}
    CUnkTemplatePoint(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x;
    float m_y;
    float m_z;
};

// release_destructors.cpp has the constructor and the members.
class CPhysicalObjectTemplate : public IVP_Template_Object {
public:
    CPhysicalObjectTemplate();
    virtual ~CPhysicalObjectTemplate() {}

    char m_unk0x08[0x58 - 0x08];
    DaviString m_unk0x58; // 0x58
    char m_unk0x5c[0xbc - 0x5c];
};

// The one that 0x004cba90 makes; game_level_constructor.cpp uses it too.
class CUnkWorld {
public:
    char m_unk0x00[0x04];
    bool m_unk0x04; // 0x04
};

extern CUnkWorld* g_unk0x0065b5e8; // handlers_and_factories.cpp
CUnkWorld* Unk0x004cba90();        // makes it

inline CUnkWorld* World()
{
    if (!g_unk0x0065b5e8) {
        return Unk0x004cba90();
    }
    return g_unk0x0065b5e8;
}

// Two numbers, LIKELY a point of a curve: in the last of the three rows below the first number goes from 0 to 1.
struct CUnkCurvePoint {
    CUnkCurvePoint() : m_x(0.0f), m_y(0.0f) {}

    float m_x;
    float m_y;
};

// What is set five at a time at the end of the object.
struct CUnkTemplateFive {
    float m_unk0x00;
    float m_unk0x04;
    float m_unk0x08;
    float m_unk0x0c;
    float m_unk0x10;
};

// VTABLE: KNIGHTRIDER 0x00613738
class CPhysicalVehicleTemplate : public CPhysicalObjectTemplate {
public:
    CPhysicalVehicleTemplate();
    virtual ~CPhysicalVehicleTemplate() {}

    // The descriptions of the wheels. physical_vehicle_wheels.cpp has them as one row; here they are four members,
    // because the original calls their constructor four times.
    CPhysicalObjectTemplate m_unk0xbc;
    CPhysicalObjectTemplate m_unk0x178;
    CPhysicalObjectTemplate m_unk0x234;
    CPhysicalObjectTemplate m_unk0x2f0;
    CUnkTemplatePoint m_places[4]; // 0x3ac: of the wheels
    bool m_unk0x3dc;
    float m_unk0x3e0;
    float m_unk0x3e4;
    float m_unk0x3e8;
    float m_unk0x3ec;
    float m_unk0x3f0;
    char m_unk0x3f4[0x414 - 0x3f4];
    float m_unk0x414[4];
    float m_unk0x424[4];
    float m_unk0x434[4];
    float m_unk0x444[4];
    float m_unk0x454;
    float m_unk0x458;
    float m_unk0x45c;
    float m_unk0x460;
    float m_unk0x464;
    float m_unk0x468;
    float m_unk0x46c;
    float m_unk0x470;
    float m_unk0x474;
    float m_unk0x478;
    float m_unk0x47c;
    float m_unk0x480;
    float m_unk0x484;
    float m_unk0x488;
    float m_unk0x48c;
    float m_unk0x490;
    float m_unk0x494;
    float m_unk0x498;
    float m_unk0x49c;
    float m_unk0x4a0;
    float m_unk0x4a4;
    float m_unk0x4a8;
    int m_unk0x4ac; // not set here; 0x004c4b20 copies this many of the next row, and 0x004c0f90 sets it to 6
    // One row, as 0x004c4b20 goes through it (STRONGLY SUPPORTED). LIKELY the ratios of the gears: 2.8, 2.2, 1.3, 1.0
    // and 0.8 here, and 0x004c0f90 puts -2.8 in front of them.
    float m_unk0x4b0[8];
    float m_unk0x4d0;
    float m_unk0x4d4;
    float m_unk0x4d8;
    float m_unk0x4dc;
    // 0x4e0: name STRONGLY SUPPORTED. 0x004c0f90 fills it from the number of wheels (physical_vehicle_wheels.cpp, 0x50).
    int m_wheelCount;
    float m_unk0x4e4;
    float m_unk0x4e8;
    float m_unk0x4ec;
    float m_unk0x4f0;
    CUnkCurvePoint m_unk0x4f4[10];
    CUnkCurvePoint m_unk0x544[10];
    CUnkCurvePoint m_unk0x594[10];
    float m_unk0x5e4;
    float m_unk0x5e8;
    float m_unk0x5ec[12];
    float m_unk0x61c;
    float m_unk0x620;
    float m_unk0x624;
    CUnkTemplateFive m_unk0x628;
    CUnkTemplateFive m_unk0x63c;
};

// SYNTHETIC: KNIGHTRIDER 0x004cf100
// CPhysicalVehicleTemplate::`scalar deleting destructor'

// Does not match yet: the original loads the 10 of the first loop of ten much earlier (0x004ceea2), and it stores
// 0x4c0 after the first 0.0 is loaded instead of before it. All else is the same. Tried without effect: the 10 as a
// variable, the two sums set to 0.0 earlier, and an inline setter for the rows of five.
// FUNCTION: KNIGHTRIDER 0x004cecb0
CPhysicalVehicleTemplate::CPhysicalVehicleTemplate()
{
    m_wheelCount = 4;
    if (World()->m_unk0x04) {
        m_unk0x3dc = true;
    }
    else {
        m_unk0x3dc = false;
    }
    m_places[0] = CUnkTemplatePoint(-15.0f, -2.0f, 15.0f);
    m_places[1] = CUnkTemplatePoint(15.0f, -2.0f, 15.0f);
    m_places[2] = CUnkTemplatePoint(-15.0f, -2.0f, -15.0f);
    m_places[3] = CUnkTemplatePoint(15.0f, -2.0f, -15.0f);
    m_unk0x3e0 = 0.1f;
    m_unk0x3e4 = 0.5f;
    m_unk0x3e8 = 2.0f;
    m_unk0x3ec = 1.5f;
    m_unk0x3f0 = 0.0f;
    int i;
    for (i = 0; i < m_wheelCount; i++) {
        m_unk0x414[i] = 15000.0f;
        m_unk0x424[i] = 8000.0f;
        m_unk0x434[i] = 1600.0f;
        m_unk0x444[i] = 8000.0f;
    }
    m_unk0x454 = 10000.0f;
    m_unk0x458 = 10000.0f;
    m_unk0x45c = 0.4f;
    m_unk0x460 = 8.0f;
    m_unk0x464 = 1.0f;
    m_unk0x468 = 1.0f;
    m_unk0x46c = 0.0f;
    m_unk0x470 = 0.0f;
    m_unk0x474 = 1.0f;
    m_unk0x478 = 1.0f;
    m_unk0x47c = 1.0f;
    m_unk0x480 = 1.0f;
    m_unk0x484 = 120.0f;
    m_unk0x488 = 4000.0f;
    m_unk0x48c = 1500.0f;
    m_unk0x490 = 0.75f;
    m_unk0x494 = 0.5f;
    m_unk0x498 = 1.5f;
    m_unk0x49c = 10.5f;
    m_unk0x4a0 = 180.0f;
    m_unk0x4a4 = -75.0f;
    m_unk0x4a8 = 3.8f;
    m_unk0x4b0[0] = 2.8f;
    m_unk0x4b0[1] = 2.2f;
    m_unk0x4b0[2] = 1.3f;
    m_unk0x4b0[3] = 1.0f;
    // Found by trying: with four single stores more of the order differs.
    for (i = 4; i < 8; i++) {
        m_unk0x4b0[i] = 0.8f;
    }
    m_unk0x4d0 = 0.85f;
    m_unk0x4d4 = 0.55f;
    m_unk0x4d8 = 0.2f;
    m_unk0x4dc = 0.9f;
    m_unk0x628.m_unk0x00 = 0.0f;
    m_unk0x628.m_unk0x04 = 0.0f;
    m_unk0x628.m_unk0x08 = 0.0f;
    m_unk0x628.m_unk0x0c = 0.0f;
    m_unk0x628.m_unk0x10 = 1.0f;
    m_unk0x63c.m_unk0x00 = 0.0f;
    m_unk0x63c.m_unk0x04 = 0.0f;
    m_unk0x63c.m_unk0x08 = 0.0f;
    m_unk0x63c.m_unk0x0c = 0.0f;
    m_unk0x63c.m_unk0x10 = 1.0f;
    m_unk0x4e4 = 1.0f;
    m_unk0x4e8 = 1.0f;
    m_unk0x4ec = 0.0f;
    m_unk0x4f0 = 0.0f;
    // The same number for both, from 0.4 to 4 and from 0.5 to 5.
    float first = 0.0f;
    float second = 0.0f;
    for (i = 0; i < 10; i++) {
        first += 0.4f;
        second += 0.5f;
        m_unk0x4f4[i].m_x = first;
        m_unk0x4f4[i].m_y = first;
        m_unk0x544[i].m_x = second;
        m_unk0x544[i].m_y = second;
    }
    for (i = 0; i < 10; i++) {
        m_unk0x594[i].m_x = i * g_unk0x0060f730;
        m_unk0x594[i].m_y = 0.5f;
    }
    m_unk0x594[9].m_x = 1.0f;
    m_unk0x61c = 1.0f;
    m_unk0x620 = 1.0f;
    m_unk0x624 = 1.0f;
    m_unk0x5e4 = 0.0f;
    m_unk0x5e8 = 10.5f;
    m_unk0x5ec[0] = 0.0f;
    m_unk0x5ec[1] = 0.0f;
    m_unk0x5ec[2] = 0.0f;
    m_unk0x5ec[3] = 0.0f;
    m_unk0x5ec[4] = 0.0f;
    m_unk0x5ec[5] = 0.0f;
    m_unk0x5ec[6] = 0.0f;
    m_unk0x5ec[7] = 0.0f;
    m_unk0x5ec[8] = 0.0f;
    m_unk0x5ec[9] = 0.0f;
    m_unk0x5ec[10] = 0.0f;
    m_unk0x5ec[11] = 0.0f;
}
