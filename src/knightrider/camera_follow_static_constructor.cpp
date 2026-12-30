// The constructor of the camera that follows from a fixed place, and the settings it reads. The class names are the
// game's (from its RTTI); the member names are ours. The vtable is annotated where the destructor is.

#include "camera_property_static_base.h"
#include "davi_setting.h"
#include "ini_file.h"

struct CUnkTriple3 {
    float m_x;
    float m_y;
    float m_z;
};

extern CUnkTriple3 g_unk0x0065ce60; // the zero vector, defined in small_vectors.cpp

int Unk0x00484500(); // trivial_methods.cpp

class CUnk0x00483ec0 {
public:
    CDaviSettingList* Unk0x00483ec0(); // render_options.cpp
};

class CDaviCameraPropertyDynamic : public CDaviCameraProperty {
public:
    CDaviCameraPropertyDynamic();
    virtual ~CDaviCameraPropertyDynamic();
};

class CDaviCameraPropertyDynamicFollow : public CDaviCameraPropertyDynamic {
public:
    CDaviCameraPropertyDynamicFollow();
    virtual ~CDaviCameraPropertyDynamicFollow();

    int m_unk0x0c;
};

class CDaviCameraPropertyDynamicFollowOutside : public CDaviCameraPropertyDynamicFollow {
public:
    CDaviCameraPropertyDynamicFollowOutside(); // camera_dynamic_constructors.cpp
    virtual ~CDaviCameraPropertyDynamicFollowOutside();

    CUnkTriple3 m_unk0x10;
    CUnkTriple3 m_unk0x1c;
};

class CDaviCameraPropertyDynamicFollowStatic : public CDaviCameraPropertyDynamicFollowOutside {
public:
    CDaviCameraPropertyDynamicFollowStatic();
    virtual ~CDaviCameraPropertyDynamicFollowStatic();

    CUnkTriple3 m_offset;  // 0x28
    float m_horizontal;    // 0x34
    float m_vertical;      // 0x38
    float m_unk0x3c;       // 0x3c
    float m_speed;         // 0x40
    bool m_unk0x44;        // 0x44
    CUnkTriple3 m_unk0x48; // 0x48
};

// FUNCTION: KNIGHTRIDER 0x0041f400
CDaviCameraPropertyDynamicFollowStatic::CDaviCameraPropertyDynamicFollowStatic()
    : m_offset(g_unk0x0065ce60), m_horizontal(4.0f), m_vertical(1.0f), m_unk0x3c(0.0f), m_speed(0.2f),
      m_unk0x44(false), m_unk0x48(g_unk0x0065ce60)
{
    CDaviSettingList* settings = reinterpret_cast<CUnk0x00483ec0*>(Unk0x00484500())->Unk0x00483ec0();
    IniSection* section =
        reinterpret_cast<IniSection*>(settings->Unk0x004dc210("DaviCameraPropertyDynamicFollowStatic"));
    m_horizontal = section->GetFloatOrAdd("AmplitudeHor", m_horizontal);
    m_vertical = section->GetFloatOrAdd("AmplitudeVer", m_vertical);
    m_speed = section->GetFloatOrAdd("Speed", m_speed);
    reinterpret_cast<CDaviIniDiskFile*>(settings)->Save();
}
