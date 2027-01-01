// The constructor of the sounds of a vehicle.
// The list of the collisions and the numbers that begin as -1 set themselves: found by trying, it gives the original
// order of the stores.

#include "audible_vehicle.h"

// FUNCTION: KNIGHTRIDER 0x004fb970
CAudibleVehicle::CAudibleVehicle(CDaviObjectWithRefProp* p_vehicle)
    : m_heard(false), m_vehicle(p_vehicle), m_impactCount(0), m_firstWanted(false), m_secondWanted(false),
      m_firstPlaying(false), m_secondPlaying(false), m_slide(0.2f), m_impacts(0), m_interval(0.5f),
      m_grouped(false), m_on(true), m_paused(false), m_noTurbo(false), m_noSkid(false), m_hasDamage(false), m_hasRoad(false), m_hasEngine(false),
      m_hasSkid(false), m_hasHorn(false), m_unk0x1a1(false), m_hasFire(false), m_hasTurbo(false),
      m_always(false), m_elapsed(0.0f)
{
}
