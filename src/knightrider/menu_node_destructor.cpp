// The destructor of CDaviMenuNode. The class names are the game's (from its RTTI); the member name is ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

// As far as this destructor needs it (game_object_forward.cpp).
class CDaviGameObject {
public:
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc4 - 4];
};

class CDaviMenuNode : public CDaviGameObject {
public:
    virtual ~CDaviMenuNode();

    CDaviRCPtr<CDaviRC> m_unk0xc4; // 0xc4
};

// FUNCTION: KNIGHTRIDER 0x004a1080
CDaviMenuNode::~CDaviMenuNode()
{
}
