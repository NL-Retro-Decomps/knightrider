// The constructor of the level that shows the mouse in the menus. The class names are the game's (from its RTTI),
// except CUnkItemSink, which is ours, and so are the names of the members.

#define NODE_POINTER_IS_PASSED_ON

#include "davi_rc.h"
#include "node_pointer.h"
#include "shared_bases.h"

class CDaviNiScene : public CDaviRC {
public:
    CDaviNiScene(); // counted_constructors_two.cpp
    virtual ~CDaviNiScene();

    char m_unk0x08[0x30 - 0x08];
};

// VTABLE: KNIGHTRIDER 0x00612338
class CDaviMenuMouseType : public CDaviMenuNodeType {
public:
    CDaviMenuMouseType()
        : CDaviMenuNodeType("Mouse")
    {
    }
};

class CUnkItemSink {
public:
    void Unk0x004b5470(int p_item); // game_level_type_adding.cpp
};

class CDaviGameLevel {
public:
    CDaviGameLevel(bool p_physics, CDaviRCPtr<NiNode> p_vizMgr, int p_unused); // game_level_constructor.cpp
    virtual ~CDaviGameLevel();

    char m_unk0x04[0x60 - 0x04];
    CDaviRCPtr<CDaviNiScene> m_scene; // 0x60
    char m_unk0x64[0x80 - 0x64];
};

// The table is annotated in level_destructors.cpp.
class CDaviMenuMouseLevel : public CDaviGameLevel {
public:
    CDaviMenuMouseLevel();
    virtual ~CDaviMenuMouseLevel();

    CDaviRCPtr<CDaviRC> m_unk0x80; // 0x80
};

// FUNCTION: KNIGHTRIDER 0x004a0da0
CDaviMenuMouseLevel::CDaviMenuMouseLevel()
    : CDaviGameLevel(false, CDaviRCPtr<NiNode>(0), 0)
{
    m_scene = CDaviRCPtr<CDaviNiScene>(new CDaviNiScene);
    reinterpret_cast<CUnkItemSink*>(this)->Unk0x004b5470(reinterpret_cast<int>(new CDaviMenuMouseType));
}
