// The application makes its mission compiler the first time it is asked for. CAppMissionCompiler is the game's
// name (from its RTTI); names with Unk in them, the members and the functions are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "mission_compiler.h"

class CUnk0x00483ec0 {
public:
    CDaviSettingList* Unk0x00483ec0(); // render_options.cpp
    CDaviRC* Unk0x00422370();

    char m_unk0x00[0x3b0];
    CDaviRCPtr<CDaviRC> m_compiler; // 0x3b0: a CAppMissionCompiler, held as what is counted
};

// FUNCTION: KNIGHTRIDER 0x00422370
CDaviRC* CUnk0x00483ec0::Unk0x00422370()
{
    if (!m_compiler.Get()) {
        m_compiler = reinterpret_cast<CDaviRC*>(new CAppMissionCompiler);
        bool messages = Unk0x00483ec0()
                            ->Unk0x004dc210("DaemonCompiler")
                            ->Unk0x004dca10("GenerateEventMessages", "0")
                            ->Unk0x004dd850()
                            .ToBool();
        if (messages) {
            reinterpret_cast<char*>(m_compiler.Get())[0x74] = 1;
        }
        else {
            reinterpret_cast<char*>(m_compiler.Get())[0x74] = 0;
        }
    }
    return m_compiler.Get();
}
