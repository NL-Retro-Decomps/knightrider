// The time of the camera animation of the intro. The class name of the object is the game's (from its RTTI);
// the other names are ours.

float Unk0x004cbad0(float p_value, float p_low, float p_high); // mission_compiler.cpp

class CUnkChildType;
extern CUnkChildType g_unk0x00659fd8; // child_removal.cpp

struct CUnkAnimationLength {
    char m_unk0x00[0x18];
    float m_end; // 0x18
};

class CUnkAnimationHolder {
public:
    CUnkAnimationLength* Unk0x0058c6f0(const CUnkChildType* p_type);
};

class CUnk0x0043af40 {
public:
    int Unk0x0043af40(); // trivial_methods.cpp
};

class CUnkAnimatedObject {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual void SetTime(float p_time, int p_unk); // 0x60
};

struct CUnkFrameTime {
    float m_unk0x00;
    float m_elapsed; // 0x04
};

class CDaviGameObjectIntroCameraAnimation {
public:
    void Unk0x0043ae40(const CUnkFrameTime* p_time);

    CUnkAnimatedObject* GetObject() const { return m_loaded ? m_object : 0; }

    char m_unk0x00[0x94];
    bool m_loaded;               // 0x94
    CUnkAnimatedObject* m_object; // 0x98
    char m_unk0x9c[0xa4 - 0x9c];
    bool m_measure; // 0xa4
    char m_unk0xa5[0xc4 - 0xa5];
    float m_at;     // 0xc4
    bool m_playing; // 0xc8
    float m_length; // 0xcc
};

// FUNCTION: KNIGHTRIDER 0x0043ae40
void CDaviGameObjectIntroCameraAnimation::Unk0x0043ae40(const CUnkFrameTime* p_time)
{
    if (m_measure) {
        CUnkAnimationLength* length =
            reinterpret_cast<CUnkAnimationHolder*>(reinterpret_cast<CUnk0x0043af40*>(this)->Unk0x0043af40())
                ->Unk0x0058c6f0(&g_unk0x00659fd8);
        if (length) {
            float end = length->m_end;
            m_length = end - end * 0.001;
        }
    }
    if (m_playing) {
        if (m_at >= m_length) {
            if (m_length > 0.0f) {
                m_playing = false;
                return;
            }
        }
        m_at = Unk0x004cbad0(p_time->m_elapsed + m_at, 0.0f, m_length);
        GetObject()->SetTime(m_at, 1);
    }
}
