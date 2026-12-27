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
};

// FUNCTION: KNIGHTRIDER 0x004a3530
void CDaviMenuText::Unk0x004a3530(void* p_unk)
{
    m_unk0xc8.Unk0x004a4190(p_unk);
}
