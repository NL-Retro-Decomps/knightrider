// Two more shapes of small methods. All names are ours. A STUB is not written yet.

#pragma auto_inline(off)

class CUnkCallee0x0050a3d0 {
public:
    bool Unk0x0050a3d0(int p_unk1, int p_unk2);
};

// STUB: KNIGHTRIDER 0x0050a3d0
bool CUnkCallee0x0050a3d0::Unk0x0050a3d0(int p_unk1, int p_unk2)
{
    return false;
}

class CUnkCallee0x005294d0 {
public:
    bool Unk0x005294d0(int p_unk1, int p_unk2);
};

// STUB: KNIGHTRIDER 0x005294d0
bool CUnkCallee0x005294d0::Unk0x005294d0(int p_unk1, int p_unk2)
{
    return false;
}

class CUnk0x004227f0 : public CUnkCallee0x0050a3d0 {
public:
    bool Unk0x004227f0(int p_unk1, int p_unk2);

    char m_unk0x00[0x3b1];
    bool m_unk0x3b1;
};

// FUNCTION: KNIGHTRIDER 0x004227f0
bool CUnk0x004227f0::Unk0x004227f0(int p_unk1, int p_unk2)
{
    bool result = Unk0x0050a3d0(p_unk1, p_unk2);
    return m_unk0x3b1 ? result : false;
}

class CUnk0x0042e210 : public CUnkCallee0x0050a3d0 {
public:
    bool Unk0x0042e210(int p_unk1, int p_unk2);

    char m_unk0x00[0x3b0];
    bool m_unk0x3b0;
};

// FUNCTION: KNIGHTRIDER 0x0042e210
bool CUnk0x0042e210::Unk0x0042e210(int p_unk1, int p_unk2)
{
    bool result = Unk0x0050a3d0(p_unk1, p_unk2);
    return m_unk0x3b0 ? result : false;
}

class CUnk0x004363b0 : public CUnkCallee0x005294d0 {
public:
    bool Unk0x004363b0(int p_unk1, int p_unk2);

    char m_unk0x00[0x138];
    bool m_unk0x138;
};

// FUNCTION: KNIGHTRIDER 0x004363b0
bool CUnk0x004363b0::Unk0x004363b0(int p_unk1, int p_unk2)
{
    bool result = Unk0x005294d0(p_unk1, p_unk2);
    return m_unk0x138 ? result : false;
}
