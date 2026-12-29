// Whether one of a group of wheel sets answers yes. The names are ours.

class CUnkWheels {
public:
    bool Unk0x004c5d80();

    char m_unk0x00[0x0c];
};

class CUnk0x004c5dc0 {
public:
    bool Unk0x004c5dc0();

    char m_unk0x00[0x0c];
};

class CUnkWheelGroups {
public:
    bool Unk0x004c5ff0();
    bool Unk0x004c6030();

    char m_unk0x00[0x10];
    CUnkWheels* m_items; // 0x10
    int m_count;         // 0x14
};

// FUNCTION: KNIGHTRIDER 0x004c5ff0
bool CUnkWheelGroups::Unk0x004c5ff0()
{
    int count = m_count;
    for (int i = 0; i < count; i++) {
        if (m_items[i].Unk0x004c5d80()) {
            return true;
        }
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x004c6030
bool CUnkWheelGroups::Unk0x004c6030()
{
    int count = m_count;
    for (int i = 0; i < count; i++) {
        if (reinterpret_cast<CUnk0x004c5dc0*>(&m_items[i])->Unk0x004c5dc0()) {
            return true;
        }
    }
    return false;
}
