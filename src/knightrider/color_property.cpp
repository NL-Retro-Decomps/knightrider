// The reading of the property of the menu that holds a colour. CDaviMenuPropertyNiColorA is the game's name (from
// its RTTI); the other names are ours.

class NiColorA {
public:
    NiColorA() {}
    NiColorA(float p_r, float p_g, float p_b, float p_a) : r(p_r), g(p_g), b(p_b), a(p_a) {}

    float r, g, b, a;
};

class CDaviSettingInfo {
public:
    unsigned int Unk0x004dd910(); // menu_settings.cpp
};

class CUnk0x004dd880 {
public:
    int Unk0x004dd8b0(int p_unk); // small_families.cpp
};

class CDaviMenuPropertyNiColorA {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14(NiColorA p_color);

    void Unk0x004a1c60(CUnk0x004dd880* p_setting);

    char m_unk0x04[0x28];
    NiColorA m_unk0x2c; // 0x2c
    NiColorA m_unk0x3c; // 0x3c
    NiColorA m_unk0x4c; // 0x4c
};

// The setting holds up to four numbers from 0 to 255.
// FUNCTION: KNIGHTRIDER 0x004a1c60
void CDaviMenuPropertyNiColorA::Unk0x004a1c60(CUnk0x004dd880* p_setting)
{
    NiColorA color(0.0f, 0.0f, 0.0f, 0.0f);
    int count = reinterpret_cast<CDaviSettingInfo*>(p_setting)->Unk0x004dd910();
    if (count > 0) {
        color.r = p_setting->Unk0x004dd8b0(0) * (1.0f / 255.0f);
    }
    if (count > 1) {
        color.g = p_setting->Unk0x004dd8b0(1) * (1.0f / 255.0f);
    }
    if (count > 2) {
        color.b = p_setting->Unk0x004dd8b0(2) * (1.0f / 255.0f);
    }
    if (count > 3) {
        color.a = p_setting->Unk0x004dd8b0(3) * (1.0f / 255.0f);
    }
    Unk0x14(color);
    m_unk0x4c = m_unk0x3c = m_unk0x2c = color;
}
