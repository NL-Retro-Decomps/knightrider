// CAdventure, a record of the fixed database, in a file of its own because its deleting destructor
// (0x00535a00) needs another inline depth than those in fixed_record_types.cpp. The class name is the game's
// (from its RTTI), as are the names of the properties. The names of the functions and members are ours.

#include "fixed_record.h"

// SPECULATIVE that the original was built with this; it gives the same code.
#pragma inline_depth(6)

// VTABLE: KNIGHTRIDER 0x00616928
class CAdventure : public CFixedRecord {
public:
    CAdventure()
    {
        {
            CFixedPropFKListType type;
            m_unk0x18 = Add("MissionIds", type);
        }
        static_cast<CFixedPropFKList*>(m_unk0x18.Get())->SetTarget("Mission");
    }

private:
    CDaviRCPtr<CFixedProperty> m_unk0x18; // 0x18
};

// FUNCTION: KNIGHTRIDER 0x00535910
CFixedRecord* NewCAdventure()
{
    return new CAdventure;
}

// SYNTHETIC: KNIGHTRIDER 0x00535a00
// CAdventure::`scalar deleting destructor'
