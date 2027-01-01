// The values a vehicle starts with when there are none for it (physical_vehicle_making.cpp). The names are ours.

struct CUnkDefaultVector {
    CUnkDefaultVector() {}
    CUnkDefaultVector(float p_x, float p_y, float p_z) : x(p_x), y(p_y), z(p_z) {}

    float x;
    float y;
    float z;
};

struct CUnkDefaultPoint {
    float x;
    float y;
};

// The same object as CPhysicalVehicleTemplate of physical_vehicle_template.cpp, which has all members; here only those
// that the function below sets.
struct CUnkVehicleData {
    char m_unk0x00[0x10 - 0x0];
    float m_unk0x10;
    char m_unk0x14[0x1c - 0x14];
    float m_unk0x1c;
    int m_unk0x20;
    float m_unk0x24;
    float m_unk0x28;
    float m_unk0x2c;
    char m_unk0x30[0x38 - 0x30];
    float m_unk0x38;
    float m_unk0x3c;
    float m_unk0x40;
    float m_unk0x44;
    char m_unk0x48[0x9c - 0x48];
    CUnkDefaultVector m_unk0x9c;
    bool m_unk0xa8;
    char m_unk0xa9[0x3e8 - 0xa9];
    float m_unk0x3e8;
    float m_unk0x3ec;
    char m_unk0x3f0[0x414 - 0x3f0];
    float m_unk0x414[4];
    float m_unk0x424[4];
    float m_unk0x434[4];
    float m_unk0x444[4];
    float m_unk0x454;
    float m_unk0x458;
    float m_unk0x45c;
    float m_unk0x460;
    char m_unk0x464[0x484 - 0x464];
    float m_unk0x484;
    float m_unk0x488;
    float m_unk0x48c;
    float m_unk0x490;
    float m_unk0x494;
    float m_unk0x498;
    float m_unk0x49c;
    float m_unk0x4a0;
    char m_unk0x4a4[0x4a8 - 0x4a4];
    float m_unk0x4a8;
    int m_unk0x4ac; // how many of the next row are used
    float m_unk0x4b0[8];
    char m_unk0x4d0[0x4e0 - 0x4d0];
    int m_wheelCount; // 0x4e0
    float m_unk0x4e4;
    float m_unk0x4e8;
    char m_unk0x4ec[0x4f4 - 0x4ec];
    CUnkDefaultPoint m_first[10];  // 0x4f4
    CUnkDefaultPoint m_second[10]; // 0x544
    CUnkDefaultPoint m_third[10];  // 0x594
    char m_unk0x5e4[0x5e8 - 0x5e4];
    float m_unk0x5e8;
    char m_unk0x5ec[0x628 - 0x5ec];
    float m_unk0x628;
    float m_unk0x62c;
    float m_unk0x630;
    float m_unk0x634;
    float m_unk0x638;
    float m_unk0x63c;
    float m_unk0x640;
    float m_unk0x644;
    float m_unk0x648;
    float m_unk0x64c;
};

// Found by trying: with four single stores each, the stores to 0x4b8, 0x4bc, 0x4c0 and 0x4c4 come too early.
inline void SetFour(float* p_row, float p_value)
{
    p_row[0] = p_value;
    p_row[1] = p_value;
    p_row[2] = p_value;
    p_row[3] = p_value;
}

struct CUnkTuningData;

void __stdcall Unk0x004c1240(CUnkTuningData* p_data); // small_defaults.cpp: changes some of them for two wheels

extern const float g_unk0x0060f730; // float_constants.cpp: 0.1

// The same object as CGOPhysicalVehicle of physical_vehicle_making.cpp.
class CUnkVehicleSetup {
public:
    void Unk0x004c0f90();

    char m_unk0x00[0x0c];
    CUnkVehicleData* m_data; // 0x0c
    char m_unk0x10[0x50 - 0x10];
    int m_wheelCount; // 0x50
};

// Does not match yet: the registers that hold the constants and the copy of the vector at 0x9c, where the original does not
// use ebp, and the stores to 0x638 and 0x63c, which the original has between the three of that copy. The values and all else
// are the same.
// FUNCTION: KNIGHTRIDER 0x004c0f90
void CUnkVehicleSetup::Unk0x004c0f90()
{
    CUnkVehicleData* data = m_data;
    data->m_wheelCount = m_wheelCount;
    data->m_unk0x1c = 1500.0f;
    data->m_unk0x20 = 1;
    data->m_unk0x24 = 1.0f;
    data->m_unk0x28 = 1.8f;
    data->m_unk0x2c = 1.7f;
    data->m_unk0x38 = 0.05f;
    data->m_unk0x3c = 1.2f;
    data->m_unk0x40 = 1.0f;
    data->m_unk0x44 = 1.05f;
    data->m_unk0x10 = 0.0f;
    data->m_unk0xa8 = true;
    data->m_unk0x628 = 0.01f;
    data->m_unk0x9c = CUnkDefaultVector(0.0f, 1.5f, -1.0f);
    data->m_unk0x638 = 5.0f;
    data->m_unk0x63c = 0.01f;
    data->m_unk0x45c = 200.0f;
    data->m_unk0x460 = 200.0f;
    data->m_unk0x3ec = -1.5f;
    data->m_unk0x494 = 50.5f;
    data->m_unk0x498 = 1.5f;
    data->m_unk0x49c = 2.5f;
    data->m_unk0x3e8 = 2.0f;
    data->m_unk0x4a0 = 400.0f;
    data->m_unk0x484 = 250.0f;
    data->m_unk0x488 = 5500.0f;
    data->m_unk0x48c = 1500.0f;
    data->m_unk0x490 = 0.0f;
    data->m_unk0x4a8 = 3.8f;
    data->m_unk0x4ac = 6;
    data->m_unk0x4b0[0] = -2.8f;
    data->m_unk0x4b0[1] = 2.8f;
    SetFour(data->m_unk0x434, 6400.0f);
    data->m_unk0x4b0[2] = 2.2f;
    data->m_unk0x4b0[3] = 1.3f;
    data->m_unk0x4b0[4] = 1.0f;
    SetFour(data->m_unk0x424, 8000.0f);
    data->m_unk0x454 = 75000.0f;
    data->m_unk0x458 = 75000.0f;
    data->m_unk0x4b0[5] = 0.8f;
    SetFour(data->m_unk0x414, 80000.0f);
    data->m_unk0x62c = 0.18f;
    data->m_unk0x630 = 0.8f;
    data->m_unk0x634 = 0.5f;
    data->m_unk0x640 = 0.18f;
    data->m_unk0x644 = 0.8f;
    data->m_unk0x648 = 0.5f;
    SetFour(data->m_unk0x444, 80000.0f);
    data->m_unk0x64c = 7.0f;
    data->m_unk0x4e4 = 4.0f;
    data->m_unk0x4e8 = 6.5f;
    data->m_unk0x5e8 = 0.0f;
    float value = 0.0f;
    int i;
    for (i = 0; i < 10; i++) {
        data->m_first[i].x = value;
        data->m_first[i].y = 0.5f;
        data->m_second[i].x = value;
        data->m_second[i].y = 0.5f;
        value += 0.1f;
    }
    for (i = 0; i < 10; i++) {
        data->m_third[i].x = i * g_unk0x0060f730;
        data->m_third[i].y = 0.5f;
    }
    if (m_wheelCount == 2) {
        Unk0x004c1240(reinterpret_cast<CUnkTuningData*>(data));
    }
}
