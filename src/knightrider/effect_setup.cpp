// Hands the settings of an object to the parts that use them. The names are ours.

class CUnkCapped {
public:
    void Unk0x004c9ad0(float p_value);

    char m_unk0x00[0x64];
};

class CUnkCursor {
public:
    void Unk0x004cb000(int p_index);

    char m_unk0x00[0x28];
};

class CUnkSamples {
public:
    void Unk0x004c9da0(const int* p_values);

    char m_unk0x00[0x30];
};

class CUnkFill {
public:
    void Unk0x004c9a40(const int* p_from, bool p_flag, int p_value);
};

class CUnkEffectSetup {
public:
    void Unk0x004ca2a0();

    int m_unk0x00;
    int m_unk0x04;
    float m_unk0x08;
    float m_unk0x0c;
    const int* m_unk0x10;
    int m_unk0x14;
    bool m_unk0x18;
    char m_unk0x19[0x38 - 0x19];
    CUnkCapped m_unk0x38;
    CUnkCapped m_unk0x9c;
};

// FUNCTION: KNIGHTRIDER 0x004ca2a0
void CUnkEffectSetup::Unk0x004ca2a0()
{
    m_unk0x38.Unk0x004c9ad0(m_unk0x08);
    m_unk0x9c.Unk0x004c9ad0(m_unk0x0c);
    reinterpret_cast<CUnkCursor*>(reinterpret_cast<char*>(this) + 0xb0)->Unk0x004cb000(m_unk0x04);
    reinterpret_cast<CUnkSamples*>(reinterpret_cast<char*>(this) + 0xd8)->Unk0x004c9da0(m_unk0x10);
    reinterpret_cast<CUnkFill*>(reinterpret_cast<char*>(this) + 0x108)
        ->Unk0x004c9a40(reinterpret_cast<const int*>(m_unk0x14), m_unk0x18, *reinterpret_cast<int*>(&m_unk0x08));
}
