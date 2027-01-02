// The goals an opponent knows by name, before those of the parser it builds on. The goal names are the game's (from
// its RTTI); the other names are ours.

#include "davi_string.h"

#include <string.h>

class CAIGoalBreakFree;
class CAIGoalBackup;
class CAIGoalBashByOpponent;
class CAIGoalHinder;
class CAIGoalCutoff;
class CUnkDriverGoal;

CAIGoalBreakFree* NewUnk0x00523670(int p_first, int p_second);             // two_argument_factories.cpp
CAIGoalBackup* NewUnk0x005224a0(int p_first, int p_second);                // two_argument_factories.cpp
CAIGoalBashByOpponent* NewUnk0x00522fd0(int p_first, int p_second);        // two_argument_factories.cpp
CAIGoalHinder* NewUnk0x00525ec0(int p_first, int p_second);                // two_argument_factories.cpp
CAIGoalCutoff* NewUnk0x00524eb0(int p_first, int p_second);                // two_argument_factories.cpp
CUnkDriverGoal* Unk0x00523f60(int p_first, int p_second, int p_third);     // sibling_shapes.cpp

class CUnkRamParser {
public:
    int Unk0x0051e5c0(const DaviString& p_word, int p_unk); // leaf_methods_three.cpp
};

class CUnkOpponentParser : public CUnkRamParser {
public:
    int Unk0x005275e0(const DaviString& p_word, int p_unk);

    char m_unk0x00[0x174];
    int m_target; // 0x174
};

static inline bool Is(const DaviString& p_word, const char* p_name)
{
    return strcmpi(p_word.Text(), p_name) == 0;
}

// FUNCTION: KNIGHTRIDER 0x005275e0
int CUnkOpponentParser::Unk0x005275e0(const DaviString& p_word, int p_unk)
{
    if (Is(p_word, "BreakFree")) {
        return reinterpret_cast<int>(NewUnk0x00523670(p_unk, reinterpret_cast<int>(this)));
    }
    if (Is(p_word, "Cruise")) {
        int target = m_target;
        return reinterpret_cast<int>(Unk0x00523f60(p_unk, target, reinterpret_cast<int>(this)));
    }
    if (Is(p_word, "Backup")) {
        return reinterpret_cast<int>(NewUnk0x005224a0(p_unk, reinterpret_cast<int>(this)));
    }
    if (Is(p_word, "BashByOpponent")) {
        return reinterpret_cast<int>(NewUnk0x00522fd0(p_unk, reinterpret_cast<int>(this)));
    }
    if (Is(p_word, "Hinder")) {
        return reinterpret_cast<int>(NewUnk0x00525ec0(p_unk, reinterpret_cast<int>(this)));
    }
    if (Is(p_word, "Cutoff")) {
        return reinterpret_cast<int>(NewUnk0x00524eb0(p_unk, reinterpret_cast<int>(this)));
    }
    return Unk0x0051e5c0(p_word, p_unk);
}
