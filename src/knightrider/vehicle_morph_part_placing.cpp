// Puts the turn and the place of a part's shape in its points, so that the shapes of the part can be compared and mixed
// point by point. All names are ours.

#include "vehicle_morph_part.h"

struct CUnkMatrix33;
extern CUnkMatrix33 g_unk0x0065cee0; // small_vectors.cpp: LIKELY the turn that changes nothing

struct CUnkShapePoint;

class CUnkBound {
public:
    void Unk0x005b5e60(int p_count, const CUnkShapePoint* p_points); // the engine's
};

// This body is not the engine's, which multiplies (see the header): it only gives the call a name. Without it, this call
// and the ones that turn a point cannot be told apart.
#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x005b32d0
// CUnkTurn::Unk0x005b32d0

CUnkTurn CUnkTurn::Unk0x005b32d0(const CUnkTurn& p_other) const
{
    return p_other;
}
#pragma auto_inline(on)

// The shape and its parent are left without a turn and a place of their own. The points get the turn of the shape and then
// that of its parent. The normals get both too, and after them the shape's own turn once more, backwards (0x005b32d0). That
// is the same only when the shape has no turn of its own; it is so in the original (0x00511d7f to 0x00511da0).
// FUNCTION: KNIGHTRIDER 0x00511d50
void CUnkTextured::Unk0x00511d50(CDaviRCPtr<CUnkMorphShape> p_shape)
{
    CUnkThree* points = p_shape->m_data->m_points;
    int count = p_shape->m_data->m_count;
    CUnkTurn turn = p_shape->Turn().Unk0x005b32d0(p_shape->Parent()->Turn().Unk0x005b2c70(p_shape->Turn()));
    for (int i = 0; i < count; i++) {
        CUnkThree point = p_shape->Placed(points[i]);
        points[i] = p_shape->Parent()->Placed(point);
    }
    CUnkThree* normals = p_shape->m_data->m_normals;
    if (normals) {
        for (int i = 0; i < count; i++) {
            normals[i] = turn.Unk0x005b2e00(normals[i]);
        }
    }
    p_shape->SetTurn(reinterpret_cast<const CUnkTurn&>(g_unk0x0065cee0));
    p_shape->SetPlace(CUnkThreeInPlace(0.0f, 0.0f, 0.0f));
    p_shape->m_parent->SetTurn(reinterpret_cast<const CUnkTurn&>(g_unk0x0065cee0));
    p_shape->m_parent->SetPlace(CUnkThreeInPlace(0.0f, 0.0f, 0.0f));
    reinterpret_cast<CUnkBound*>(p_shape->m_data->m_bound)
        ->Unk0x005b5e60(count, reinterpret_cast<const CUnkShapePoint*>(points));
    p_shape->m_data->m_changed = 0xffff;
    p_shape->Unk0x60(-1.0f, true);
}
