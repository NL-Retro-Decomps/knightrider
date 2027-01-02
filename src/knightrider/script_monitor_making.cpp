// Making the monitors of a mission script. The names are ours, except those that script_compiler.h calls the game's.

#define DAVI_RC_CALLS_DELETE_THIS

// script_compiler.h only has the Reserve of this row, and here its Clear is called too.
#define IniEntry IniEntryApart
#include "script_compiler.h"
#undef IniEntry

struct IniEntry;

template <>
class DaviArray<IniEntry*> {
public:
    void Reserve(int p_capacity); // 0x0043bd00
    void Clear(bool p_free);      // 0x004b3c10
};

// What the original puts in place, and what it calls, follows from the depth, as in script_monitor_compiling.cpp.
#pragma inline_depth(2)

void Unk0x004a8fc0(const int* p_first, const int* p_last, int* p_to); // tiny_methods.cpp

// Daemon::CMonitor as it is made: script_compiler.h does not have the constructor.
class CUnkNewMonitor : public CDaviRC {
public:
    CUnkNewMonitor(const DaviString& p_name); // 0x00557070

    char m_unk0x08[0x1c - 0x08];
};

// The scopes as the one who makes them holds them.
struct CUnkOwnedScopes : public CUnkScriptScopes {
    CUnkOwnedScopes()
    {
        m_items = 0;
        m_count = 0;
        m_capacity = 0;
    }

    void Add(CUnkSearch* const& p_symbols)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<IniEntry*>*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count) CUnkSearch*(p_symbols);
        m_count++;
    }

    void Remove(int p_index, int p_count)
    {
        Unk0x004a8fc0(reinterpret_cast<const int*>(m_items + p_index + p_count),
            reinterpret_cast<const int*>(m_items + m_count), reinterpret_cast<int*>(m_items + p_index));
        DestroyItems(m_items + m_count - p_count, m_items + m_count);
        m_count -= p_count;
    }
};

static inline CUnkSearch* NewSymbols()
{
    return new CUnkSearch(Unk0x005531b0);
}

// LIKELY Daemon::CCompiler (script_compiler.h); loop_sounds_and_steps.cpp has the same class.
class CUnkStepLoader : public Daemon::CCompiler {
public:
    bool Unk0x00555260();
};

// Collects the symbols of the script, makes a monitor for each of that kind and fills them.
// FUNCTION: KNIGHTRIDER 0x00555260
bool CUnkStepLoader::Unk0x00555260()
{
    CUnkSearch* symbols = NewSymbols();
    CUnkOwnedScopes scopes;
    scopes.Add(symbols);
    if (!Unk0x00555740(&scopes, reinterpret_cast<Daemon::CExpression*>(m_session.Get()), 3)) {
        reinterpret_cast<DaviArray<IniEntry*>*>(&scopes)->Clear(true);
        return false;
    }
    CUnkSearch* monitors = reinterpret_cast<CUnkSearch*>(&m_monitors);
    reinterpret_cast<DaviArray<CUnkMenuValue>*>(monitors)->Clear(false);
    for (int i = 0; i < symbols->m_count; i++) {
        Daemon::CSymbol* symbol = reinterpret_cast<Daemon::CSymbol**>(symbols->m_items)[i];
        if (symbol->m_unk0x0c->m_kind == 3) {
            CDaviRCPtr<CUnkNewMonitor> monitor(new CUnkNewMonitor(symbol->m_unk0x08));
            monitors->Add(reinterpret_cast<const CDaviRCPtr<CDaviIniRawTextEntry>&>(monitor), symbol->m_unk0x08);
        }
    }
    if (!Unk0x00555450(monitors, &scopes, reinterpret_cast<Daemon::CExpression*>(m_session.Get()))) {
        operator delete(scopes.m_items);
        return false;
    }
    delete reinterpret_cast<CUnkHeldRow*>(symbols);
    scopes.Remove(scopes.m_count - 1, 1);
    operator delete(scopes.m_items);
    return true;
}