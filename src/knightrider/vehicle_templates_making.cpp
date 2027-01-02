// Makes the descriptions of the vehicles for the physics. CPhysicalVehicleTemplate is the game's name (from its RTTI), the
// others are ours.

#include "davi_array.h"
#include "physics_data_sets.h"

class CPhysicalVehicleTemplate {
public:
    CPhysicalVehicleTemplate(); // physical_vehicle_template.cpp
    virtual ~CPhysicalVehicleTemplate();

    char m_unk0x04[0x650 - 0x04];
};

// A growing row with all its steps in place.
class CUnkTemplateRow {
public:
    void Clear()
    {
        DestroyItems(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }
    void Add(CPhysicalVehicleTemplate* const& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CPhysicalVehicleTemplate** items =
                (CPhysicalVehicleTemplate**) operator new(capacity * sizeof(CPhysicalVehicleTemplate*));
            CopyItems(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_capacity = capacity;
            m_items = items;
        }
        new (m_items + m_count) CPhysicalVehicleTemplate*(p_item);
        m_count++;
    }

    CPhysicalVehicleTemplate** m_items; // 0x00
    int m_count;                        // 0x04
    int m_capacity;                     // 0x08
};

class CUnkVehicleTemplates {
public:
    bool Unk0x004c4730();

    char m_unk0x00[0x08];
    int m_count; // 0x08
    char m_unk0x0c[0x100 - 0x0c];
    CUnkTemplateRow m_templates; // 0x100
};

// FUNCTION: KNIGHTRIDER 0x004c4730
bool CUnkVehicleTemplates::Unk0x004c4730()
{
    for (int i = 0; i < m_templates.m_count; i++) {
        delete m_templates.m_items[i];
    }
    m_templates.Clear();
    for (int j = 0; j < m_count; j++) {
        CPhysicalVehicleTemplate* made = new CPhysicalVehicleTemplate;
        // The same class as CUnkPhysicsSet, which fills the template.
        reinterpret_cast<CUnkPhysicsSet*>(this)->Unk0x004c38e0(j, made);
        m_templates.Add(made);
    }
    return true;
}
