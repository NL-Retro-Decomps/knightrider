// The class name CDaviGamePhantomListener is the game's (from its RTTI). The other names are ours.

class CDaviGamePhantomListener {
public:
    void Unk0x004bad70(int p_unk);

private:
    char m_unk0x00[0x04];
    int m_unk0x04;
};

// FUNCTION: KNIGHTRIDER 0x004bad70
void CDaviGamePhantomListener::Unk0x004bad70(int p_unk)
{
    m_unk0x04 = 0;
    delete this;
}
