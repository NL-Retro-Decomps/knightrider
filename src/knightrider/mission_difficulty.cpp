// The script command that answers with a number of the mission, for the difficulty the game is played at. It
// is a file of its own because of the pragma below. The command's name is the game's; the other names are ours.

#include "davi_memory.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "mission_compiler.h"

#include <string.h>

namespace Daemon {
class CArgument : public CDaviRC {
public:
    CArgument(float p_value) : m_unk0x08(3) { m_unk0x10 = p_value; }

    virtual ~CArgument();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }
    void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }

    int m_unk0x08;        // 0x08: the kind
    DaviString m_unk0x0c; // 0x0c
    float m_unk0x10;      // 0x10
};
}

class CUnkScriptValue {
public:
    const DaviString& Unk0x00556bf0();
};

struct CUnkScriptValueFormula {
    float Unk0x004665b0();
};

struct CUnk0x0043fcc0 {
    void* Unk0x0043fcc0();
};

struct CUnkScriptDifficulty {
    char m_unk0x00[0x18];
    CUnkScriptValueFormula* m_unk0x18; // 0x18: easy
    CUnkScriptValueFormula* m_unk0x1c; // 0x1c: medium
    CUnkScriptValueFormula* m_unk0x20; // 0x20: hard
    CUnk0x0043fcc0* m_unk0x24;  // 0x24
};

class CFixedPropIntList {
public:
    unsigned int Unk0x00556ea0();
};

class CFixedPropFKList {
public:
    int Unk0x0043f7e0(int p_index);
};

class CUnkMissionData : public CDaviRC {
public:
    char m_unk0x08[0x48 - 0x08];
    CFixedPropFKList* m_unk0x48; // 0x48
};

class CUnkMissionRef : public CDaviRCPtr<CUnkMissionData> {};

class CUnk0x0043fc80 {
public:
    CUnkMissionRef Unk0x0043fc80(int p_id);
};

class CUnkScriptSpm {
public:
    char m_unk0x00[0x24];
    CUnk0x0043fc80* m_unk0x24; // 0x24
    char m_unk0x28[0x90 - 0x28];
    int m_unk0x90; // 0x90: the difficulty

    CUnkMissionData* Mission(int p_id) const { return m_unk0x24->Unk0x0043fc80(p_id).Get(); }
};

class CUnkScriptCar {
public:
    char m_unk0x00[0x3ac];
    CUnkScriptSpm* m_unk0x3ac; // 0x3ac
};

struct CUnkScriptContext {
    char m_unk0x00[0x8];
    CUnkScriptCar* m_unk0x08; // 0x08
};

class CUnkScriptWorld {
public:
    char m_unk0x00[0xb8];
    int m_unk0xb8; // 0xb8: the mission
};

static inline CUnkScriptWorld* World()
{
    return reinterpret_cast<CUnkScriptWorld*>(g_unk0x00659464);
}

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004665b0
float CUnkScriptValueFormula::Unk0x004665b0()
{
    return 0.0f;
}
#pragma auto_inline(on)

#pragma inline_depth(2)
// Does not match yet: two registers are swapped.
// FUNCTION: KNIGHTRIDER 0x00438490
Daemon::CArgument* MissionCommand0x00438490(CUnkScriptContext* p_context, int p_unused, CUnkScriptArguments& p_arguments)
{
    CUnkScriptValue* first = p_arguments.m_items[0];
    const DaviString& name = first->Unk0x00556bf0();
    CUnkScriptCar* car = p_context->m_unk0x08;
    CUnkScriptSpm* spm = car->m_unk0x3ac;
    CUnkMissionData* mission = spm->Mission(World()->m_unk0xb8);
    float value = 0.0f;
    for (int i = 0; i < static_cast<int>(reinterpret_cast<CFixedPropIntList*>(mission->m_unk0x48)->Unk0x00556ea0()); i++) {
        CUnkScriptDifficulty* entry = reinterpret_cast<CUnkScriptDifficulty*>(mission->m_unk0x48->Unk0x0043f7e0(i));
        if (!_strcmpi(static_cast<DaviString*>(entry->m_unk0x24->Unk0x0043fcc0())->Text(), name.Text())) {
            switch (spm->m_unk0x90) {
            case 0:
                value = entry->m_unk0x18->Unk0x004665b0();
                break;
            case 1:
                value = entry->m_unk0x1c->Unk0x004665b0();
                break;
            case 2:
                value = entry->m_unk0x20->Unk0x004665b0();
                break;
            }
            break;
        }
    }
    return new Daemon::CArgument(value);
}
