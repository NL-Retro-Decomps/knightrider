#ifndef NODE_POINTER_H
#define NODE_POINTER_H

#include "davi_rc_ptr.h"

class NiNode;

// The counted pointer to a node. Its constructor is 0x00490050 (leaf_getters_100c.cpp), which the callers do not
// take in. That it is this template is LIKELY: 0x00494170 and 0x0049d210 take the pointer it builds as the node
// of a property.
template <>
class CDaviRCPtr<NiNode> {
public:
    CDaviRCPtr(NiNode* p_node);
#ifdef NODE_POINTER_IS_PASSED_ON
    // For a file that hands the pointer to a function that owns it. Without these the pointer is built in a
    // temporary and copied.
    CDaviRCPtr(const CDaviRCPtr<NiNode>& p_other);
    ~CDaviRCPtr();
#endif

    NiNode* m_object; // 0x00
};

#endif
