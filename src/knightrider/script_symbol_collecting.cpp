// Collecting the names that a part of a mission script declares. The names are ours, except those that
// script_compiler.h calls the game's.

#define DAVI_RC_CALLS_BASE_CONSTRUCTOR
#include "davi_setting.h"
#include "script_compiler.h"

// Puts the names of the nodes of kind 1 and 3 in the innermost table, and fails on a name that is there already. Does not
// look below a node of the given kind.
// 0x004b9a60 is empty (`ret 4`) and gets the whole token here. Its name and type come from another function: LIKELY the
// linker kept one copy of several empty ones.
// FUNCTION: KNIGHTRIDER 0x00555740
bool Daemon::CCompiler::Unk0x00555740(CUnkScriptScopes* p_scopes, CExpression* p_node, int p_kind)
{
    if (!p_node) {
        return true;
    }
    switch (p_node->m_kind) {
    case 1:
    case 3: {
        const DaviString& name = p_node->m_name->m_text;
        CUnkSearch* symbols = p_scopes->m_items[p_scopes->m_count - 1];
        if (symbols->IndexOf(name) >= 0) {
            m_error = 0x243d;
            m_message = "semantic error : duplicate symbol found";
            reinterpret_cast<CDaviSettingInfo*>(this)->Unk0x004b9a60(
                *reinterpret_cast<const DaviString*>(p_node->m_name));
            return false;
        }
        CDaviRCPtr<CSymbol> symbol(new CSymbol(name, p_node));
        symbols->Add(reinterpret_cast<const CDaviRCPtr<CDaviIniRawTextEntry>&>(symbol), name);
    }
    }
    if (p_kind != p_node->m_kind) {
        for (int i = 0; i < p_node->m_argumentCount; i++) {
            if (!Unk0x00555740(p_scopes, p_node->Argument(i), p_kind)) {
                return false;
            }
        }
    }
    return true;
}
