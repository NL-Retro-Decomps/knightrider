// Functions that make an object from two values. The classes are not known yet: they are named after their
// constructors, the sizes are what the functions pass to new, and the types of the values are a guess.

class CUnk0x005194f0 {
public:
    CUnk0x005194f0(int p_first, int p_second);

    char m_unk0x00[0x28];
};

// FUNCTION: KNIGHTRIDER 0x00519890
CUnk0x005194f0* NewUnk0x00519890(int p_first, int p_second)
{
    return new CUnk0x005194f0(p_first, p_second);
}

class CAIGoalBackup {
public:
    CAIGoalBackup(int p_first, int p_second);

    char m_unk0x00[0x48];
};

// FUNCTION: KNIGHTRIDER 0x005224a0
CAIGoalBackup* NewUnk0x005224a0(int p_first, int p_second)
{
    return new CAIGoalBackup(p_first, p_second);
}

class CAIGoalBashByOpponent {
public:
    CAIGoalBashByOpponent(int p_first, int p_second);

    char m_unk0x00[0x50];
};

// FUNCTION: KNIGHTRIDER 0x00522fd0
CAIGoalBashByOpponent* NewUnk0x00522fd0(int p_first, int p_second)
{
    return new CAIGoalBashByOpponent(p_first, p_second);
}

class CAIGoalBreakFree {
public:
    CAIGoalBreakFree(int p_first, int p_second);

    char m_unk0x00[0x48];
};

// FUNCTION: KNIGHTRIDER 0x00523670
CAIGoalBreakFree* NewUnk0x00523670(int p_first, int p_second)
{
    return new CAIGoalBreakFree(p_first, p_second);
}

class CAIGoalCutoff {
public:
    CAIGoalCutoff(int p_first, int p_second);

    char m_unk0x00[0x2c];
};

// FUNCTION: KNIGHTRIDER 0x00524eb0
CAIGoalCutoff* NewUnk0x00524eb0(int p_first, int p_second)
{
    return new CAIGoalCutoff(p_first, p_second);
}

class CAIGoalHinder {
public:
    CAIGoalHinder(int p_first, int p_second);

    char m_unk0x00[0x38];
};

// FUNCTION: KNIGHTRIDER 0x00525ec0
CAIGoalHinder* NewUnk0x00525ec0(int p_first, int p_second)
{
    return new CAIGoalHinder(p_first, p_second);
}
