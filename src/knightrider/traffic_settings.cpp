// Reads how far a car of the traffic looks ahead and back. All names but those of the classes are ours.

struct IniSection {
    float GetFloatOrAdd(const char* p_key, float p_default); // ini_section_text.cpp
};

class CDaviIniFile {
public:
    IniSection* FindSection(const char* p_name) const; // ini_file.cpp
};

class CDaviGameObjectPhysics {
public:
    virtual ~CDaviGameObjectPhysics();
};

class CCheapPhysicalVehicle : public CDaviGameObjectPhysics {
public:
    virtual ~CCheapPhysicalVehicle();
};

class CUnkRouteUser {
public:
    void Unk0x00527880(float p_to, float p_from); // constructors_with_steps.cpp
};

class CUnkTrafficCar {
public:
    void Unk0x005207e0(CDaviIniFile* p_file, int p_first, int p_second);

    char m_unk0x00[0xc4];
    CDaviGameObjectPhysics* m_physics; // 0xc4
    char m_unk0xc8[0x2d4 - 0xc8];
    int m_unk0x2d4; // 0x2d4
    int m_unk0x2d8; // 0x2d8
};

// GLOBAL: KNIGHTRIDER 0x0063b988
// ??_R0?AVCDaviGameObjectPhysics@@@8

// GLOBAL: KNIGHTRIDER 0x00642da8
// ??_R0?AVCCheapPhysicalVehicle@@@8

// FUNCTION: KNIGHTRIDER 0x005207e0
void CUnkTrafficCar::Unk0x005207e0(CDaviIniFile* p_file, int p_first, int p_second)
{
    float front;
    float rear;
    IniSection* section = p_file->FindSection("traffic");
    if (section == 0) {
        front = 20.0f;
        rear = -20.0f;
    }
    else {
        front = section->GetFloatOrAdd("front", 20.0f);
        rear = section->GetFloatOrAdd("rear", -20.0f);
    }
    CUnkRouteUser* user = reinterpret_cast<CUnkRouteUser*>(dynamic_cast<CCheapPhysicalVehicle*>(m_physics));
    user->Unk0x00527880(front, rear);
    m_unk0x2d4 = p_first;
    m_unk0x2d8 = p_second;
}
