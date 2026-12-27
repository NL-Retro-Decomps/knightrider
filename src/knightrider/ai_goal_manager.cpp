// The class name CAIGoalManager is the game's (from its RTTI). The other names are ours.

class AIGoalTarget {
public:
    virtual void V00();
    virtual void V04(void* p_unk);
};

class CAIGoalManager {
public:
    void Unk0x00519a80(void* p_unk);

private:
    char m_unk0x04[0x4];
    AIGoalTarget* m_unk0x08;

public:
    virtual ~CAIGoalManager();
};

// FUNCTION: KNIGHTRIDER 0x00519a80
void CAIGoalManager::Unk0x00519a80(void* p_unk)
{
    m_unk0x08->V04(p_unk);
}

// Deleting destructors. A destructor marked STUB is not matched yet.
#pragma auto_inline(off)

// STUB: KNIGHTRIDER 0x00519a40
CAIGoalManager::~CAIGoalManager()
{
}

// SYNTHETIC: KNIGHTRIDER 0x00519a20
// CAIGoalManager::`scalar deleting destructor'

#pragma auto_inline(on)
