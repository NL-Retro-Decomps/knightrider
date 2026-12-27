// The mission compiler. The class name is the game's (from its RTTI); the other names are ours.

#ifndef MISSION_COMPILER_H
#define MISSION_COMPILER_H

#include "davi_string.h"

typedef int (*MissionCommand)();

class CUnkScriptCompiler {
public:
    CUnkScriptCompiler();
    void Unk0x005563b0(const DaviString& p_name, MissionCommand p_command);
    virtual ~CUnkScriptCompiler();
};

// VTABLE: KNIGHTRIDER 0x0060fb4c
class CAppMissionCompiler : public CUnkScriptCompiler {
public:
    CAppMissionCompiler();
    virtual ~CAppMissionCompiler();


private:
    char m_unk0x04[0x74];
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

extern CAppMissionCompiler* g_unk0x00659464;

#endif
