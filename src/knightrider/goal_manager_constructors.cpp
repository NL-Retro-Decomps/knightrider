// Small constructors of classes whose bases are written elsewhere. The class names are the game's (from its
// RTTI); the member names are ours and many types are not known.

#include "davi_string.h"

class CAIGoalManagerBase {
public:
    CAIGoalManagerBase();
    virtual ~CAIGoalManagerBase();

    int m_unk0x04;
};

class CAIGoalManager : public CAIGoalManagerBase {
public:
    CAIGoalManager();
    virtual ~CAIGoalManager();

    int m_unk0x08;
};

// FUNCTION: KNIGHTRIDER 0x00519a00
CAIGoalManager::CAIGoalManager() : m_unk0x08(0)
{
}

// Its constructor (0x004d4410) is in leaf_methods_six.cpp.
class CUnkTwoTexts {
public:
    CUnkTwoTexts();
    ~CUnkTwoTexts();

    char m_unk0x00[0x30];
};

class CSndSource {
public:
    CSndSource();
    virtual ~CSndSource();

    CUnkTwoTexts m_unk0x04;
    bool m_unk0x34;
};

// FUNCTION: KNIGHTRIDER 0x004d34c0
CSndSource::CSndSource() : m_unk0x34(false)
{
}
