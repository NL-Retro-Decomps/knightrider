// The class names are the game's (from its RTTI). The other names are ours.

struct CameraTargetState {
    char m_unk0x000[0x3b0];
    char m_unk0x3b0;
};

// The run-time type information makes CDaviCameraPropertyStatic the base of the class below. That the
// function at 0x004076e0 belongs to it is our inference: it is called with the same this pointer.
class CDaviCameraPropertyStatic {
public:
    CameraTargetState* Unk0x004076e0(void* p_unk);
};

class CAppCameraPropertyStaticDisableKitt : public CDaviCameraPropertyStatic {
public:
    void Unk0x00438e50(void* p_unk);
    void Unk0x00438e70(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x00438e50
void CAppCameraPropertyStaticDisableKitt::Unk0x00438e50(void* p_unk)
{
    CameraTargetState* state = CDaviCameraPropertyStatic::Unk0x004076e0(p_unk);
    state->m_unk0x3b0 = 0;
}

// FUNCTION: KNIGHTRIDER 0x00438e70
void CAppCameraPropertyStaticDisableKitt::Unk0x00438e70(void* p_unk)
{
    CameraTargetState* state = CDaviCameraPropertyStatic::Unk0x004076e0(p_unk);
    state->m_unk0x3b0 = 1;
}
