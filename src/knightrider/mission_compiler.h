// The mission compiler. The class name is the game's (from its RTTI); the other names are ours.

#ifndef MISSION_COMPILER_H
#define MISSION_COMPILER_H

#include "davi_string.h"

namespace Daemon {
class CArgument;
}

class CUnkScriptValue;
struct CUnkScriptContext;

// The arguments of a script command.
struct CUnkScriptArguments {
    CUnkScriptValue** m_items; // 0x00
    int m_count;               // 0x04
};

// All commands look like this. What they return is null for those that answer nothing.
typedef Daemon::CArgument* (*MissionCommand)(CUnkScriptContext* p_context, int p_unused,
    CUnkScriptArguments& p_arguments);

class CUnkScriptCompiler {
public:
    CUnkScriptCompiler();
    void Unk0x005563b0(const DaviString& p_name, MissionCommand p_command);
    virtual ~CUnkScriptCompiler();
};

// Numbers that start at 0. That they are one object of their own follows from the order of the constructor:
// it writes them before the table of the class (0x436d90; LIKELY, this form is the one that matches).
struct CUnkMissionState {
    CUnkMissionState()
        : m_unk0x78(0), m_unk0x7c(0), m_unk0x80(0), m_unk0x84(0), m_unk0x88(0), m_unk0x8c(0), m_unk0x90(0),
          m_unk0x94(0), m_unk0x98(0), m_unk0x9c(0), m_unk0xa0(0), m_unk0xa4(0), m_unk0xa8(0), m_unk0xac(0),
          m_unk0xb0(0), m_unk0xb4(0), m_unk0xbc(0)
    {
    }

    int m_unk0x78;
    int m_unk0x7c;
    int m_unk0x80;
    int m_unk0x84;
    int m_unk0x88;
    int m_unk0x8c;
    int m_unk0x90;
    int m_unk0x94;
    int m_unk0x98;
    int m_unk0x9c;
    int m_unk0xa0;
    int m_unk0xa4;
    int m_unk0xa8;
    int m_unk0xac;
    int m_unk0xb0;
    int m_unk0xb4;
    char m_unk0xb8[0x4];
    int m_unk0xbc;
};

// VTABLE: KNIGHTRIDER 0x0060fb4c
class CAppMissionCompiler : public CUnkScriptCompiler {
public:
    CAppMissionCompiler();
    virtual ~CAppMissionCompiler();

private:
    char m_unk0x04[0x74];
    CUnkMissionState m_unk0x78; // 0x78
};

extern CAppMissionCompiler* g_unk0x00659464;

// Defined in mission_difficulty.cpp.
Daemon::CArgument* MissionCommand0x00438490(CUnkScriptContext* p_context, int p_unused,
    CUnkScriptArguments& p_arguments);

#endif
