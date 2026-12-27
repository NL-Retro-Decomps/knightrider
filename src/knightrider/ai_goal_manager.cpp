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
    char m_unk0x00[0x08];
    AIGoalTarget* m_unk0x08;
};

// FUNCTION: KNIGHTRIDER 0x00519a80
void CAIGoalManager::Unk0x00519a80(void* p_unk)
{
    m_unk0x08->V04(p_unk);
}
