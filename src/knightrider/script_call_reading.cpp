// Reads a row of calls of a mission script. The names are ours, except those that script_compiler.h calls the game's.

#define DAVI_RC_CALLS_BASE_CONSTRUCTOR
#include "script_compiler.h"

// The row is a chain: a call, and the rest of the row.
// FUNCTION: KNIGHTRIDER 0x005559b0
bool Daemon::CCompiler::Unk0x005559b0(CUnkScriptScopes* p_scopes, CExpression* p_node, CExecute* p_block)
{
    switch (p_node->m_argumentCount) {
    case 0:
        return true;
    case 2: {
        CExpression* first = p_node->m_arguments[0];
        CFunctionCall* call = new CFunctionCall;
        p_block->m_calls.Add(CDaviRCPtr<CFunctionCall>(call));
        if (!Unk0x00555900(p_scopes, first, call)) {
            return false;
        }
        return Unk0x005559b0(p_scopes, p_node->m_arguments[1], p_block) ? true : false;
    }
    }
    return false;
}
