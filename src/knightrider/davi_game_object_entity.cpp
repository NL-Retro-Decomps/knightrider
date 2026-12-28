// Methods of CDaviGameObjectEntity that pass work on to the object at 0xc4 when it is set. All names are ours
// (name guessed); the function they call is a stub in small_forwards.cpp.

class CUnkTarget0x004bc0c0 {
public:
    int Unk0x004bc0c0();
};

class CDaviGameObjectEntity {
public:
    void Unk0x004b9ff0();

private:
    char m_unk0x00[0xc4];
    CUnkTarget0x004bc0c0* m_unk0xc4;
};

// FUNCTION: KNIGHTRIDER 0x004b9ff0
void CDaviGameObjectEntity::Unk0x004b9ff0()
{
    if (m_unk0xc4) {
        m_unk0xc4->Unk0x004bc0c0();
    }
}