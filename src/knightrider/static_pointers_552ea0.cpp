// The two arguments of the mission scripts that are always the same: static members of Daemon::CArgument that
// hold true and false. Daemon::CArgument and CDaviRC are the game's class names (from their RTTI). The names of
// the members are ours, and so is what the number is for.

#include "davi_memory.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// As in static_pointers_408320.cpp: the initializer and the call of atexit are two functions in the original.
#pragma auto_inline(off)

namespace Daemon {

// VTABLE: KNIGHTRIDER 0x0060f08c
class CArgument : public CDaviRC {
public:
    CArgument(bool p_value) : m_unk0x08(1) { m_unk0x10 = p_value; }

    virtual ~CArgument();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }
    void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }

    static CDaviRCPtr<CArgument> s_unk0x0065c4ac;
    static CDaviRCPtr<CArgument> s_unk0x0065c4a8;

    int m_unk0x08;        // 0x08
    DaviString m_unk0x0c; // 0x0c
    bool m_unk0x10;       // 0x10
};

} // namespace Daemon

// SYNTHETIC: KNIGHTRIDER 0x00422340
// Daemon::CArgument::`scalar deleting destructor'

// GLOBAL: KNIGHTRIDER 0x0065c4ac
// Daemon::CArgument::s_unk0x0065c4ac
CDaviRCPtr<Daemon::CArgument> Daemon::CArgument::s_unk0x0065c4ac(new Daemon::CArgument(true));

// GLOBAL: KNIGHTRIDER 0x0065c4a8
// Daemon::CArgument::s_unk0x0065c4a8
CDaviRCPtr<Daemon::CArgument> Daemon::CArgument::s_unk0x0065c4a8(new Daemon::CArgument(false));

// The guard byte that the destructors test. The compiler gives it this name.
// GLOBAL: KNIGHTRIDER 0x0065c4a4
// $S8
