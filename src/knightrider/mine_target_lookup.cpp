// A mine looks up the objects it has to watch by their names. CGOMine, CDaviGameObject and CVehicle are the game's names
// (from its RTTI), the others are ours.

#include "named_object_lookup.h"

struct CUnkMineContact {
    char m_unk0x00[0x08];
    CUnkMinePtr* m_objects; // 0x08
    int m_count;            // 0x0c
};

class CGOMine {
public:
    void Unk0x00424280(CUnkMineContact* p_contact);
    void Unk0x004244d0(CUnkMineContact* p_contact);

    char m_unk0x00[0x94];
    CUnkMineNodeRef m_node; // 0x94
    char m_unk0x9c[0x104 - 0x9c];
    CUnkNameRow m_explodeNames;  // 0x104: from "ExplodeList" (number_lists.cpp)
    CUnkNameRow m_activateNames; // 0x110: from "ActivateList"
    CUnkFoundRow m_activators;   // 0x11c: one of these near enough along the road: state 1 (0x00424720)
    CUnkFoundRow m_exploders;    // 0x128: one of these near enough: state 2 (0x004247c0), in which the mine bursts
};

// Looks up the objects whose names are in the row, and empties the row. A vehicle goes by its own name, any other object
// by that of its node. The first string and the counted node are not used for anything; the original has them too. Only
// one of the two ways to add an object has the step of the capacity in place.
// FUNCTION: KNIGHTRIDER 0x00424280
void CGOMine::Unk0x00424280(CUnkMineContact* p_contact)
{
    DaviString unused;
    CDaviRCPtr<CUnkMineNode> node(m_node.Get());
    for (int i = 0; i < m_activateNames.m_count; i++) {
        for (int j = 0; j < p_contact->m_count; j++) {
            CDaviGameObject* object = p_contact->m_objects[j].Get();
            if (object && IsNamed(object->Node())) {
                CVehicle* vehicle = dynamic_cast<CVehicle*>(object);
                if (!vehicle) {
                    if (!CompareText(m_activateNames[i], object->Node()->Name())) {
                        m_activators.AddCalling(object);
                        break;
                    }
                }
                else {
                    DaviString name;
                    name = vehicle->m_name;
                    if (!m_activateNames[i].CompareNoCase(name)) {
                        m_activators.Add(object);
                        break;
                    }
                }
            }
        }
    }
    m_activateNames.Empty();
}

// The same for the other row.
// FUNCTION: KNIGHTRIDER 0x004244d0
void CGOMine::Unk0x004244d0(CUnkMineContact* p_contact)
{
    DaviString unused;
    CDaviRCPtr<CUnkMineNode> node(m_node.Get());
    for (int i = 0; i < m_explodeNames.m_count; i++) {
        for (int j = 0; j < p_contact->m_count; j++) {
            CDaviGameObject* object = p_contact->m_objects[j].Get();
            if (object && IsNamed(object->Node())) {
                CVehicle* vehicle = dynamic_cast<CVehicle*>(object);
                if (!vehicle) {
                    if (!CompareText(m_explodeNames[i], object->Node()->Name())) {
                        m_exploders.AddCalling(object);
                        break;
                    }
                }
                else {
                    DaviString name;
                    name = vehicle->m_name;
                    if (!m_explodeNames[i].CompareNoCase(name)) {
                        m_exploders.Add(object);
                        break;
                    }
                }
            }
        }
    }
    m_explodeNames.Empty();
}
