// Puts a material in the row of materials, which is sorted by name. CPhysicalMaterial is the game's name, the others are
// ours.

#include "davi_string.h"
#include "physics_sorted_row.h"

class CPhysicalMaterial {
public:
    char m_unk0x00[0x1c];
    DaviString m_name; // 0x1c
};

// The physics of a level, as far as it holds the materials. LIKELY the same object as CPhysicalWorldManager of
// physical_world_shapes.cpp, whose row of solids ends where this one begins.
class CUnkMaterialShelf {
public:
    void Unk0x004d1070(CPhysicalMaterial* p_material);

    char m_unk0x00[0x60];
    CUnkPhysicsRow<CPhysicalMaterial> m_materials; // 0x60
};

// When the row holds each name once and has this one already, the material does not go in.
// FUNCTION: KNIGHTRIDER 0x004d1070
void CUnkMaterialShelf::Unk0x004d1070(CPhysicalMaterial* p_material)
{
    m_materials.Add(p_material, p_material->m_name);
}
