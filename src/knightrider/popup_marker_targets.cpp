// A marker looks up the objects it reacts to by their names. CGOPopUpMarker, CDaviGameObject and CVehicle are the game's
// names (from its RTTI), the others are ours.

#include "named_object_lookup.h"

class CUnkPopUpMarkerList {
public:
    char m_unk0x00[0x08];
    CUnkMinePtr* m_objects; // 0x08
    int m_count;            // 0x0c
};

class CGOPopUpMarker {
public:
    void Unk0x4256b0(CUnkPopUpMarkerList* p_contact);

    char m_unk0x00[0x94];
    CUnkMineNodeRef m_node; // 0x94
    char m_unk0x9c[0xe8 - 0x9c];
    CUnkNameRow m_names; // 0xe8: the names of the objects to look for
    CUnkFoundRow m_found; // 0xf4
};

// Looks up the objects whose names are in the row, and empties the row. A vehicle goes by its own name, any other object
// by that of its node. The first string and the counted node are not used for anything; the original has them too. Only
// one of the two ways to add an object has the step of the capacity in place.
// FUNCTION: KNIGHTRIDER 0x004256b0
void CGOPopUpMarker::Unk0x4256b0(CUnkPopUpMarkerList* p_contact)
{
    DaviString unused;
    CDaviRCPtr<CUnkMineNode> node(m_node.Get());
    for (int i = 0; i < m_names.m_count; i++) {
        for (int j = 0; j < p_contact->m_count; j++) {
            CDaviGameObject* object = p_contact->m_objects[j].Get();
            if (object && IsNamed(object->Node())) {
                CVehicle* vehicle = dynamic_cast<CVehicle*>(object);
                if (!vehicle) {
                    if (!CompareText(m_names[i], object->Node()->Name())) {
                        m_found.AddCalling(object);
                        break;
                    }
                }
                else {
                    DaviString name;
                    name = vehicle->m_name;
                    if (!m_names[i].CompareNoCase(name)) {
                        m_found.Add(object);
                        break;
                    }
                }
            }
        }
    }
    m_names.Empty();
}
