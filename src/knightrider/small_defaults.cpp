// Constructors and functions that set default values. All names are ours, but
// CAppGameObjectDedicated is the game's.

#include "app_game_object_dedicated.h"

// FUNCTION: KNIGHTRIDER 0x004b7b40
void CAppGameObjectDedicated::Unk0x004b7b40(bool p_value)
{
    if (p_value == m_listed) {
        return;
    }
    m_listed = p_value;
    if (m_holder) {
        m_holder->Put(&m_node, p_value);
    }
    else if (m_fallback) {
        m_fallback->Put(&m_node, p_value);
    }
}

struct CUnkTuningData {
    char m_unk0x00[0x1c];
    float m_unk0x1c;
    float m_unk0x20;
    float m_unk0x24;
    float m_unk0x28;
    float m_unk0x2c;
    char m_unk0x30[0x414 - 0x30];
    float m_unk0x414[4];
    float m_unk0x424[4];
    float m_unk0x434[4];
    char m_unk0x444[0x454 - 0x444];
    float m_unk0x454;
    float m_unk0x458;
    char m_unk0x45c[0x488 - 0x45c];
    float m_unk0x488;
    char m_unk0x48c[0x494 - 0x48c];
    float m_unk0x494;
    float m_unk0x498;
    float m_unk0x49c;
    char m_unk0x4a0[0x4e4 - 0x4a0];
    float m_unk0x4e4;
    float m_unk0x4e8;
};

// Does not match yet: the registers that hold the constants.
// FUNCTION: KNIGHTRIDER 0x004c1240
void __stdcall Unk0x004c1240(CUnkTuningData* p_data)
{
    p_data->m_unk0x1c = 300.0f;
    p_data->m_unk0x20 = 0.0f;
    p_data->m_unk0x24 = 1000.0f;
    p_data->m_unk0x28 = 1000.0f;
    p_data->m_unk0x2c = 7000.0f;
    for (int i = 0; i < 4; i++) {
        p_data->m_unk0x414[i] = 90000.0f;
    }
    p_data->m_unk0x494 = 50.5f;
    p_data->m_unk0x498 = 1.5f;
    p_data->m_unk0x49c = 2.5f;
    p_data->m_unk0x488 = 8500.0f;
    p_data->m_unk0x424[0] = 9000.0f;
    p_data->m_unk0x424[1] = 9000.0f;
    p_data->m_unk0x434[0] = 7200.0f;
    p_data->m_unk0x434[1] = 7200.0f;
    p_data->m_unk0x424[2] = 9000.0f;
    p_data->m_unk0x424[3] = 9000.0f;
    p_data->m_unk0x434[2] = 7200.0f;
    p_data->m_unk0x434[3] = 7200.0f;
    p_data->m_unk0x454 = 0.0f;
    p_data->m_unk0x458 = 0.0f;
    p_data->m_unk0x4e4 = 5.5f;
    p_data->m_unk0x4e8 = 15.5f;
}

struct CUnkRecordData {
    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
    int m_unk0x24;
    float m_unk0x28;
    int m_unk0x2c;
    int m_unk0x30;
    bool m_unk0x34;
    int m_unk0x38;
    int m_unk0x3c;
    int m_unk0x40;
    int m_unk0x44;
    int m_unk0x48;
    int m_unk0x4c;
    bool m_unk0x50;
    int m_unk0x54;
    int m_unk0x58;
    int m_unk0x5c;
    float m_unk0x60;
    float m_unk0x64;
    int m_unk0x68;
    bool m_unk0x6c;
    int m_unk0x70;
    int m_unk0x74;
    int m_unk0x78;
    int m_unk0x7c;
    int m_unk0x80;
    int m_unk0x84;
};

// GLOBAL: KNIGHTRIDER 0x00614964
float g_unk0x00614964;

struct CUnkRecordBase : public CUnkRecordData {
    CUnkRecordBase();
};

// VTABLE: KNIGHTRIDER 0x00614f04
// class CUnkRecord

class CUnkRecord : public CUnkRecordBase {
public:
    CUnkRecord();

    virtual void Unk0x00();
};

inline CUnkRecordBase::CUnkRecordBase()
{
    m_unk0x04 = 0;
    m_unk0x08 = 0;
    m_unk0x0c = 0;
    m_unk0x10 = 0;
    m_unk0x14 = 0;
    m_unk0x18 = 0;
    m_unk0x1c = 0;
    m_unk0x20 = 0;
    m_unk0x24 = 0;
    m_unk0x28 = g_unk0x00614964;
    m_unk0x2c = -1;
    m_unk0x30 = 0;
    m_unk0x34 = false;
    m_unk0x38 = 0;
    m_unk0x3c = 0;
    m_unk0x40 = 0;
    m_unk0x44 = 0;
    m_unk0x48 = 0;
    m_unk0x4c = 0;
    m_unk0x50 = false;
    m_unk0x54 = 0;
    m_unk0x58 = 0;
    m_unk0x5c = 0;
    m_unk0x60 = 0.1f;
    m_unk0x64 = 0.01f;
    m_unk0x68 = 0;
    m_unk0x6c = false;
    m_unk0x70 = -1;
    m_unk0x74 = 0;
    m_unk0x78 = 0;
    m_unk0x7c = -1;
    m_unk0x80 = -1;
    m_unk0x84 = 0;
}

// FUNCTION: KNIGHTRIDER 0x00508c40
CUnkRecord::CUnkRecord()
{
}

struct CUnkSpinStep {
    char m_unk0x00[0x0c];
    int m_count; // 0x0c
};

struct CUnkSpinSetup {
    char m_unk0x00[0x14];
    CUnkSpinStep* m_step; // 0x14
};

struct CUnkSpinOptions {
    char m_unk0x00[0x15];
    bool m_reversed; // 0x15
};

struct CUnkSpinSource {
    char m_unk0x00[0x58];
    CUnkSpinOptions* m_options; // 0x58
    char m_unk0x5c[0x64 - 0x5c];
    CUnkSpinSetup* m_setup; // 0x64
};

struct CUnkSpinArgument {
    char m_unk0x00[0x0c];
    CUnkSpinSource* m_source; // 0x0c
};

class CUnkSpinner {
public:
    void Unk0x00509640(const CUnkSpinArgument* p_argument, int p_value);

    char m_unk0x00[0x48];
    int m_value; // 0x48
    char m_unk0x4c[0x68 - 0x4c];
    int m_total; // 0x68
};

// FUNCTION: KNIGHTRIDER 0x00509640
void CUnkSpinner::Unk0x00509640(const CUnkSpinArgument* p_argument, int p_value)
{
    CUnkSpinSource* source = p_argument->m_source;
    int count = source->m_setup->m_step->m_count;
    if (p_value != m_value) {
        int change = p_value - m_value;
        if (source->m_options->m_reversed) {
            change = -change;
        }
        m_value = p_value;
        if (change > count / 2) {
            change -= count;
        }
        else if (change < -(count / 2)) {
            change += count;
        }
        m_total += change;
    }
}

// Counts the words of a counted text.
struct CUnkTextData {
    unsigned short m_unk0x00;
    unsigned short m_length; // 0x02
    unsigned short m_unk0x04;
    char m_text[1]; // 0x06
};

struct CUnkText {
    CUnkTextData* m_data;
};

// 0x0040c300 calls it as a method, though it does not use the object.
class CUnk0x0040c950 {
public:
    int Unk0x0040c950(const CUnkText& p_text);
};

// FUNCTION: KNIGHTRIDER 0x0040c950
int CUnk0x0040c950::Unk0x0040c950(const CUnkText& p_text)
{
    int words = 0;
    CUnkTextData* data = p_text.m_data;
    unsigned int length = data->m_length;
    int state = 1;
    for (unsigned int i = 0; i < length; i++) {
        char letter = data->m_text[i];
        bool space = letter == ' ' || letter == '\n' || letter == '\t';
        switch (state) {
        case 1:
            if (!space) {
                words++;
                state = 0;
            }
            break;
        case 0:
            if (space) {
                state = 1;
            }
            break;
        }
    }
    return words;
}

struct CUnkPlaceValue {
    float m_x;
    float m_y;
    float m_z;
};

// The zero vector, defined in small_vectors.cpp.
struct CUnkTriple3;
extern CUnkTriple3 g_unk0x0065ce60;

// GLOBAL: KNIGHTRIDER 0x00612864
float g_unk0x00612864 = 10000.0f;

struct CUnkSlotData {
    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
    int m_unk0x1c;
    int m_unk0x20;
    CUnkPlaceValue m_place; // 0x24
    int m_unk0x30;
    int m_unk0x34;
    int m_unk0x38;
    int m_unk0x3c;
    float m_unk0x40;
    float m_unk0x44;
    float m_unk0x48;
};

struct CUnkSlotBase : public CUnkSlotData {
    CUnkSlotBase();
};

class CUnkObject0x004ab4e0 : public CUnkSlotBase {
public:
    CUnkObject0x004ab4e0();

    virtual void Unk0x00();
};

inline CUnkSlotBase::CUnkSlotBase()
{
    m_unk0x04 = -1;
    m_unk0x08 = -1;
    m_unk0x20 = -1;
    m_unk0x0c = 0;
    m_unk0x10 = 0;
    m_unk0x14 = 0;
    m_unk0x18 = 0;
    m_unk0x1c = 0;
    m_place = reinterpret_cast<const CUnkPlaceValue&>(g_unk0x0065ce60);
    m_unk0x30 = 0;
    m_unk0x34 = 0;
    m_unk0x38 = 0;
    m_unk0x3c = 0;
    m_unk0x40 = g_unk0x00612864;
    m_unk0x44 = g_unk0x00612864;
    m_unk0x48 = g_unk0x00612864;
}

// Does not match yet: the register that holds -1.
// FUNCTION: KNIGHTRIDER 0x004ab4e0
CUnkObject0x004ab4e0::CUnkObject0x004ab4e0()
{
}
