// Looking a name of a mission script up in the tables of symbols, the last added first. The names are ours, except those
// that script_compiler.h calls the game's.

#include "script_compiler.h"

// Gives the second node below a symbol of kind 1, LIKELY what an alias stands for, or the node itself for kind 3, LIKELY
// a monitor (0x00555260 makes one for each symbol of that kind). Another kind gives nothing.
// FUNCTION: KNIGHTRIDER 0x00555f70
Daemon::CExpression* Daemon::CCompiler::Unk0x00555f70(const CUnkScriptScopes& p_scopes, const DaviString& p_key)
{
    for (int i = p_scopes.m_count - 1; i >= 0; i--) {
        CUnkSearch* symbols = p_scopes.m_items[i];
        bool found;
        int index = symbols->Search(p_key, found);
        if (found && index >= 0) {
            CExpression* node = reinterpret_cast<CSymbol**>(symbols->m_items)[index]->m_unk0x0c.Get();
            switch (node->m_kind) {
            case 1:
                return node->m_arguments[1];
            case 3:
                return node;
            }
            return 0;
        }
    }
    return 0;
}
