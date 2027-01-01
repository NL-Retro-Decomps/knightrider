// The last shape below the node with a name. All the names here are ours, except CDaviRCPtr, DaviString and NiNode.

#include "vehicle_morph_part.h"
#include "davi_array.h"
#include "davi_string.h"

extern CUnkRtti g_unk0x0065cd78; // leaf_methods_eleven.cpp: the type NiGeometry

// FUNCTION: KNIGHTRIDER 0x00512070
CDaviRCPtr<NiNode> CUnkRepeated::Unk0x00512070(CDaviRCPtr<NiNode> p_root, const DaviString& p_name)
{
    CDaviRCPtr<NiNode> group(p_root->V50(p_name.Text()));
    CDaviRCPtr<NiNode> found;
    for (unsigned int i = 0; i < group->m_size; i++) {
        NiNode* child = group->m_children[i];
        if (child && child->IsKindOf(&g_unk0x0065cd78)) {
            found = group->m_children[i];
        }
    }
    return found;
}
