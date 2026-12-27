// The class names CAppGameStatePause and CAppGameStateMCMessage are the game's. The other names are ours.

class StateTarget {
public:
    bool Unk0x0049fdf0(int p_value);
};

class CAppGameStatePause {
public:
    bool Unk0x00415710(int p_value, int p_unused);
    bool Unk0x00415730(int p_value, int p_unused);

private:
    char m_unk0x04[0x34];
    StateTarget* m_unk0x38;

public:
    virtual ~CAppGameStatePause();
};

class CAppGameStateMCMessage {
public:
    bool Unk0x0053ffe0(int p_value, int p_unused);
    bool Unk0x00540000(int p_value, int p_unused);

private:
    char m_unk0x04[0x64];
    StateTarget* m_unk0x68;

public:
    virtual ~CAppGameStateMCMessage();
};

// FUNCTION: KNIGHTRIDER 0x00415710
bool CAppGameStatePause::Unk0x00415710(int p_value, int p_unused)
{
    m_unk0x38->Unk0x0049fdf0(p_value);
    return true;
}

// FUNCTION: KNIGHTRIDER 0x00415730
bool CAppGameStatePause::Unk0x00415730(int p_value, int p_unused)
{
    return m_unk0x38->Unk0x0049fdf0(p_value) ? true : false;
}

// FUNCTION: KNIGHTRIDER 0x0053ffe0
bool CAppGameStateMCMessage::Unk0x0053ffe0(int p_value, int p_unused)
{
    m_unk0x68->Unk0x0049fdf0(p_value);
    return true;
}

// FUNCTION: KNIGHTRIDER 0x00540000
bool CAppGameStateMCMessage::Unk0x00540000(int p_value, int p_unused)
{
    return m_unk0x68->Unk0x0049fdf0(p_value) ? true : false;
}

// Deleting destructors. A destructor marked STUB is not matched yet.
#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x00415390
CAppGameStatePause::~CAppGameStatePause()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00415370
// CAppGameStatePause::`scalar deleting destructor'

// STUB: KNIGHTRIDER 0x0053f530
CAppGameStateMCMessage::~CAppGameStateMCMessage()
{
}

// SYNTHETIC: KNIGHTRIDER 0x0053f510
// CAppGameStateMCMessage::`scalar deleting destructor'

#pragma auto_inline(on)
