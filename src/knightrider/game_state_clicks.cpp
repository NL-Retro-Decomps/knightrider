// The clicks of the legal text, loading and pause states: all three tell their listener where. The class names are
// the game's (from its RTTI); everything else is ours.

struct CUnkPoint0x0040e560 {
    float m_x;
    float m_y;
    int m_z;
};

struct CUnkClick0x0040e560 {
    float m_x;
    float m_y;
    int m_z;
    class CUnkClickListener* m_listener;
    void* m_sender;

    void Place(float p_x, float p_y, int p_z)
    {
        m_x = p_x;
        m_y = p_y;
        m_z = p_z;
    }
};

class CUnkClickListener {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void Unk0x10(CUnkClick0x0040e560* p_click, int p_unk);
};

class CAppGameStateLegalText {
public:
    void Unk0x0040e560(const CUnkPoint0x0040e560& p_point, int p_button);

    char m_unk0x00[0x30];
    CUnkClickListener* m_listener;
};

// FUNCTION: KNIGHTRIDER 0x0040e560
void CAppGameStateLegalText::Unk0x0040e560(const CUnkPoint0x0040e560& p_point, int p_button)
{
    if (!p_button && m_listener) {
        CUnkClick0x0040e560 click;
        click.Place(p_point.m_x, p_point.m_y, p_point.m_z);
        click.m_sender = this;
        click.m_listener = m_listener;
        m_listener->Unk0x10(&click, 0);
    }
}

class CAppGameStateLoading {
public:
    void Unk0x00412dc0(const CUnkPoint0x0040e560& p_point, int p_button);

    char m_unk0x00[0x2c];
    CUnkClickListener* m_listener;
};

// FUNCTION: KNIGHTRIDER 0x00412dc0
void CAppGameStateLoading::Unk0x00412dc0(const CUnkPoint0x0040e560& p_point, int p_button)
{
    if (!p_button && m_listener) {
        CUnkClick0x0040e560 click;
        click.Place(p_point.m_x, p_point.m_y, p_point.m_z);
        click.m_sender = this;
        click.m_listener = m_listener;
        m_listener->Unk0x10(&click, 0);
    }
}

class CAppGameStatePause {
public:
    void Unk0x004156c0(const CUnkPoint0x0040e560& p_point, int p_button);

    char m_unk0x00[0x38];
    CUnkClickListener* m_listener;
};

// FUNCTION: KNIGHTRIDER 0x004156c0
void CAppGameStatePause::Unk0x004156c0(const CUnkPoint0x0040e560& p_point, int p_button)
{
    if (!p_button && m_listener) {
        CUnkClick0x0040e560 click;
        click.m_sender = this;
        click.m_listener = m_listener;
        click.Place(p_point.m_x, p_point.m_y, p_point.m_z);
        m_listener->Unk0x10(&click, 0);
    }
}
