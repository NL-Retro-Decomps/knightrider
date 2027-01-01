// The destructor of Daemon::CCompiler, the base of CAppMissionCompiler. The class name is the game's (from its RTTI),
// the other names are ours.

#include "script_compiler.h"

class CUnkSessionHolder {
public:
    void Unk0x005533b0(CDaviRC* p_session); // leaf_methods_three.cpp
};

// FUNCTION: KNIGHTRIDER 0x00553270
Daemon::CCompiler::~CCompiler()
{
    delete m_token;
    reinterpret_cast<CUnkSessionHolder*>(this)->Unk0x005533b0(m_session.Get());
    m_session = 0;
}
