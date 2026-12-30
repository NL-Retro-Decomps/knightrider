// Reading the global physics options from an ini file. The names are ours.

#include "davi_string.h"

struct IniEntry;
class CDaviSettingCategory;

class CDaviSettingInfo {
public:
    DaviString Unk0x004dd850(); // setting_value.cpp
};

class CDaviSettingCategory {
public:
    CDaviSettingInfo* Unk0x004dca10(const char* p_name, const char* p_default); // ini_file.cpp
};

struct IniSection {
    IniEntry* FindOrAddBool(const char* p_key, bool p_default);                    // ini_file.cpp
    IniEntry* FindOrAddFloat(const char* p_key, float p_default, int p_digits);    // ini_file.cpp
};

class CDaviSettingList {
public:
    CDaviSettingCategory* Unk0x004dc210(const char* p_name); // ini_file.cpp
};

class CDaviIniDiskFile : public CDaviSettingList {
public:
    bool Save(); // ini_file.cpp

    char m_unk0x00[0xc];
    DaviString m_path; // 0x0c
};

// An empty function that the linker kept under this name (deleting_destructors.cpp).
class CDaviObjectNoCopy {
public:
    virtual ~CDaviObjectNoCopy();
};

int Unk0x004dec40(const char* p_text, char p_separator);              // tiny_methods2.cpp
float __cdecl Unk0x004dea20(const char* p_text, char p_separator, int p_unk); // small_families.cpp

class CUnkSeparatedText {
public:
    CUnkSeparatedText(const DaviString& p_text); // sibling_shapes.cpp
    float Number(int p_index) const { return Unk0x004dea20(m_text.Text(), m_separator, p_index); }

    DaviString m_text; // 0x00
    char m_separator;  // 0x04
};

struct CUnkGravity {
    CUnkGravity() {}
    CUnkGravity(float p_x, float p_y, float p_z) : x(p_x), y(p_y), z(p_z) {}

    float x;
    float y;
    float z;
};

class CUnkPhysicsOptions {
public:
    void Unk0x004cb8e0(CDaviIniDiskFile* p_file);

    DaviString m_path;    // 0x00
    bool m_rayCastCars;   // 0x04
    float m_frameRate;    // 0x08
    CUnkGravity m_gravity; // 0x0c
    bool m_fixedTimeStep; // 0x18
};

// FUNCTION: KNIGHTRIDER 0x004cb8e0
void CUnkPhysicsOptions::Unk0x004cb8e0(CDaviIniDiskFile* p_file)
{
    char name[] = "GlobalPhysicsOptionsPC";
    CDaviSettingCategory* category = p_file->Unk0x004dc210(name);
    IniSection* section = reinterpret_cast<IniSection*>(category);
    m_rayCastCars = reinterpret_cast<CDaviSettingInfo*>(section->FindOrAddBool("RayCastCars", m_rayCastCars))
                        ->Unk0x004dd850()
                        .ToBool();
    m_frameRate = reinterpret_cast<CDaviSettingInfo*>(section->FindOrAddFloat("PhysicsFrameRate", m_frameRate, 2))
                      ->Unk0x004dd850()
                      .ToFloat();
    m_path = p_file->m_path;
    CUnkSeparatedText text(category->Unk0x004dca10("Gravity", "0,0,-9.81")->Unk0x004dd850());
    if (Unk0x004dec40(text.m_text.Text(), text.m_separator) != 3) {
        m_gravity = CUnkGravity(0.0f, 0.0f, -9.81f);
    }
    else {
        m_gravity.x = text.Number(0);
        m_gravity.y = text.Number(1);
        m_gravity.z = text.Number(2);
    }
    m_fixedTimeStep =
        reinterpret_cast<CDaviSettingInfo*>(section->FindOrAddBool("SimulateFixedTimeStep", m_fixedTimeStep))
            ->Unk0x004dd850()
            .ToBool();
    p_file->Save();
    reinterpret_cast<CDaviObjectNoCopy*>(this)->CDaviObjectNoCopy::~CDaviObjectNoCopy();
}
