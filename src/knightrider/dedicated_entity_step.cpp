// The step of an entity: its node follows its body, and its sound follows the node. CDaviGameObjectEntity is the game's
// name (from its RTTI); the other names are ours.

#include "dedicated_object_parts.h"

// FUNCTION: KNIGHTRIDER 0x004b9d60
void CDaviGameObjectEntity::Step(const CUnkEntityStep* p_step)
{
    if (m_active) {
        if (m_physics && p_step->m_world->m_simulated) {
            CUnkFollowedBody* body = m_physics->m_body;
            if (body && body->m_active && m_hasNode && m_node) {
                Node()->m_place = body->Place();
                Node()->m_turn = m_physics->m_body->Turn();
                Node()->Update(-1.0f, 1);
                if (m_sink && m_node && m_kind == 1) {
                    m_sink->Moved(this);
                }
            }
        }
        if (m_sound) {
            if (m_sound->NeedsPlace()) {
                CUnkEntityPoint place = Node()->m_worldPlace;
                ToSoundPlace(place);
                m_sound->SetPlace(&place);
            }
            m_sound->Step(p_step);
        }
    }
    SetListed(WantsSteps());
}
