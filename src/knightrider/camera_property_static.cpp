// The class names are the game's (from its RTTI). The other names are ours.

class CameraStaticEffect {
public:
    void Unk0x004884d0();
};

class CAppCameraPropertyStaticDebugInfo {
public:
    void Unk0x004043e0(int p_unused, int p_value);

private:
    char m_unk0x00[0x10];
    CameraStaticEffect* m_unk0x10;
};

// FUNCTION: KNIGHTRIDER 0x004043e0
void CAppCameraPropertyStaticDebugInfo::Unk0x004043e0(int p_unused, int p_value)
{
    if (p_value == 1) {
        m_unk0x10->Unk0x004884d0();
    }
}

class CAppCameraPropertyStaticMissionResultView {
public:
    void Unk0x0040b460(int p_unused, int p_value);

private:
    char m_unk0x00[0x0c];
    CameraStaticEffect* m_unk0x0c;
};

// FUNCTION: KNIGHTRIDER 0x0040b460
void CAppCameraPropertyStaticMissionResultView::Unk0x0040b460(int p_unused, int p_value)
{
    if (p_value == 1) {
        m_unk0x0c->Unk0x004884d0();
    }
}

class CAppCameraPropertyStaticKittInfo {
public:
    void Unk0x00404aa0(int p_unk);

private:
    void Unk0x00404510(int p_unk);

    char m_unk0x00[0x0c];
    bool m_unk0x0c;
};

// FUNCTION: KNIGHTRIDER 0x00404aa0
void CAppCameraPropertyStaticKittInfo::Unk0x00404aa0(int p_unk)
{
    if (!m_unk0x0c) {
        Unk0x00404510(p_unk);
    }
}
