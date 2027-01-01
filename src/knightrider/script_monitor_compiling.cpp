// Filling the monitors of a mission script. The names are ours, except those that script_compiler.h calls the game's.

#include "davi_setting.h"
#include "script_compiler.h"

// What the original puts in place, and what it calls, follows from the depth. Found by trying: the two functions below are
// there to add one to it.
#pragma inline_depth(2)

static inline CUnkSearch* NewSymbols()
{
    return new CUnkSearch(Unk0x005531b0);
}

static inline Daemon::CFunctionCall* NewFunctionCall()
{
    return new Daemon::CFunctionCall;
}

// Looks for the monitors below a node, and makes the condition and the calls of each. When that fails, the table of
// symbols stays behind in the scopes, as in the original. Also as in the original, a monitor that is not found gives
// index -1, and what is before the first item is read.
// 0x004b9a60 is empty (`ret 4`) and gets the whole token here. Its name and type come from another function: LIKELY the
// linker kept one copy of several empty ones.
// The one `return true` after the if and else was found by trying.
// FUNCTION: KNIGHTRIDER 0x00555450
bool Daemon::CCompiler::Unk0x00555450(CUnkSearch* p_monitors, CUnkScriptScopes* p_scopes, CExpression* p_node)
{
    if (p_node->m_kind == 3) {
        int index = p_monitors->IndexOf(p_node->m_name->m_text);
        CMonitor* monitor = reinterpret_cast<CMonitor**>(p_monitors->m_items)[index];
        CUnkSearch* symbols = NewSymbols();
        p_scopes->Add(symbols);
        if (!Unk0x00555740(p_scopes, p_node, 0xd)) {
            return false;
        }

        // The last child of kind 4 is the condition. Without one, 0x00555900 gets a null pointer and reads from it.
        CExpression* condition = 0;
        int i;
        for (i = 0; i < p_node->m_argumentCount; i++) {
            if (p_node->m_arguments[i]->m_kind == 4) {
                condition = p_node->m_arguments[i];
            }
        }
        monitor->m_condition = NewFunctionCall();
        if (!Unk0x00555900(p_scopes, condition, monitor->m_condition.Get())) {
            reinterpret_cast<CDaviSettingInfo*>(this)->Unk0x004b9a60(
                *reinterpret_cast<const DaviString*>(p_node->m_name));
            return false;
        }

        // The last child of kind 7 has the calls. There has to be one: it is not tested.
        CExpression* execute = 0;
        for (i = 0; i < p_node->m_argumentCount; i++) {
            if (p_node->m_arguments[i]->m_kind == 7) {
                execute = p_node->m_arguments[i];
            }
        }
        CExpression* calls = execute->m_arguments[0];
        monitor->m_execute = new CExecute;
        if (!Unk0x005559b0(p_scopes, calls, monitor->m_execute.Get())) {
            reinterpret_cast<CDaviSettingInfo*>(this)->Unk0x004b9a60(
                *reinterpret_cast<const DaviString*>(p_node->m_name));
            return false;
        }

        delete symbols;
        p_scopes->RemoveLast();
    }
    else {
        for (int i = 0; i < p_node->m_argumentCount; i++) {
            if (!Unk0x00555450(p_monitors, p_scopes, p_node->Argument(i))) {
                return false;
            }
        }
    }
    return true;
}
