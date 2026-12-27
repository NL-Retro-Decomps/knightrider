// The class name CDaviMenuText is the game's (from its RTTI). The other names are ours.

class DaviMenuTextPart {
public:
    void Unk0x004a4190(void* p_unk);
};

class CDaviMenuText {
public:
    void Unk0x004a3530(void* p_unk);

private:
    char m_unk0x00[0xc8];
    DaviMenuTextPart m_unk0xc8;

public:
    void* Unk0x004a34a0();
};

// FUNCTION: KNIGHTRIDER 0x004a3530
void CDaviMenuText::Unk0x004a3530(void* p_unk)
{
    m_unk0xc8.Unk0x004a4190(p_unk);
}

class CUnk0x0051e0a0;
extern CUnk0x0051e0a0 g_unk0x0065aa38;

// FUNCTION: KNIGHTRIDER 0x004a34a0
void* CDaviMenuText::Unk0x004a34a0()
{
    return &g_unk0x0065aa38;
}
