// Making a particle event and keeping it when it could be set up. CEffectParticleSystemEvent and
// CEffectParticleSystemSettings are the game's names (from its RTTI), the others are ours.

#include <new.h>

#include "davi_rc.h"
#include "davi_rc_ptr.h"

CDaviRCPtr<CDaviRC>* Unk0x004c9460(
    CDaviRCPtr<CDaviRC>* p_first,
    CDaviRCPtr<CDaviRC>* p_last,
    CDaviRCPtr<CDaviRC>* p_to); // leaf_methods_twelve.cpp

// As DaviArray of counted pointers, with everything put in place.
template <class T>
struct CUnkCountedRow {
    void Add(const CDaviRCPtr<T>& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CDaviRCPtr<CDaviRC>* items = (CDaviRCPtr<CDaviRC>*) operator new(capacity * 4);
            Unk0x004c9460(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CDaviRCPtr<T>(p_item);
        m_count++;
    }

    CDaviRCPtr<CDaviRC>* m_items; // 0x00
    int m_count;                  // 0x04
    int m_capacity;               // 0x08
};

struct IniSection; // ini_file.h
class CEffectParticleSystemSettings;

class CEffectParticleSystemEvent : public CDaviRC {
public:
    CEffectParticleSystemEvent(); // held_row_destructors.cpp
    // particle_event_reading.cpp
    void Unk0x004f5bb0(IniSection* p_section, CEffectParticleSystemSettings* p_parent, void* p_level);

    char m_unk0x08[0x24 - 0x08];
};

class CUnkReady {
public:
    int Unk0x004f5e60() const; // tiny_methods2.cpp
};

class CEffectParticleSystemSettings {
public:
    void Unk0x004f6f50(IniSection* p_section, void* p_level);

    char m_unk0x00[0x64];
    CUnkCountedRow<CEffectParticleSystemEvent> m_events; // 0x64
};

// FUNCTION: KNIGHTRIDER 0x004f6f50
void CEffectParticleSystemSettings::Unk0x004f6f50(IniSection* p_section, void* p_level)
{
    CDaviRCPtr<CEffectParticleSystemEvent> event = new CEffectParticleSystemEvent;
    event->Unk0x004f5bb0(p_section, this, p_level);
    if (static_cast<char>(reinterpret_cast<CUnkReady*>(event.Get())->Unk0x004f5e60())) {
        m_events.Add(event);
    }
}
