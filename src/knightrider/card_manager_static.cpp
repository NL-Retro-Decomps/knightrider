// The counted pointer to the memory cards, a static member: set to 0 before main and released when the program ends,
// behind a bit of a guard byte. CDaviMemoryCardManager is the game's name (from its RTTI), the others are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CDaviMemoryCardManager : public CDaviRC {
public:
    virtual ~CDaviMemoryCardManager();
};

class CUnkCardStatics {
public:
    static CDaviRCPtr<CDaviMemoryCardManager> s_manager;
};

// GLOBAL: KNIGHTRIDER 0x0065acc0
// CUnkCardStatics::s_manager
CDaviRCPtr<CDaviMemoryCardManager> CUnkCardStatics::s_manager;

// The guard byte that the destructor tests. The compiler gives it this name.
// GLOBAL: KNIGHTRIDER 0x0065ab28
// $S4
