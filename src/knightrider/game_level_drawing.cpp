// What a level does for each frame, in two turns: LIKELY before and after its scene is drawn, because the first turn
// settles what is shown and moves the object at +0x5c on. "Before" and "after" in the names rest on that.
// CDaviMenuLevel is the game's name (from its RTTI); the function belongs to its base, CDaviGameLevel (vtable
// 0x00612cc8), but the callers name it this way. The other names are ours.

struct CUnkDrawLevel {
    char m_unk0x00[0x4c];
    int m_frame; // 0x4c
};

struct CUnkDrawEvent {
    float Delta() const { return m_delta; }

    float m_time;           // 0x00
    float m_delta;          // 0x04
    int m_unk0x08;          // 0x08
    CUnkDrawLevel* m_level; // 0x0c
};

// An object that wants to be told of the drawing.
class CUnkDrawnObject {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08(CUnkDrawEvent* p_event, int p_after);

    char m_unk0x04[0xa4 - 0x04];
    bool m_unk0xa4; // 0xa4
    char m_unk0xa5[0xb0 - 0xa5];
    int m_unk0xb0;      // 0xb0
    bool m_dirtyBefore; // 0xb4
    bool m_dirtyAfter;  // 0xb5
    char m_unk0xb6[2];
    int m_frameBefore; // 0xb8
    int m_frameAfter;  // 0xbc
    bool m_unk0xc0;    // 0xc0
    bool m_unk0xc1;    // 0xc1
};

struct CUnkDrawnNode {
    CUnkDrawnObject* m_object; // 0x00
    CUnkDrawnNode* m_next;     // 0x04
};

struct CUnkShownNode;

// A game object that is shown or not.
class CUnkShownItem {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();

    char m_unk0x04[0x44 - 0x04];
    CUnkShownNode* m_node; // 0x44: its own node in the list m_shown, which 0x004b5560 puts there
};

// The object hears of a change only, not of every frame.
struct CUnkShownNode {
    CUnkShownItem* Item() const { return m_item; }
    void Update()
    {
        if (m_on != m_was) {
            m_was = m_on;
            Item()->V14();
        }
    }

    CUnkShownItem* m_item;     // 0x00
    CUnkShownNode* m_next;     // 0x04
    CUnkShownNode* m_previous; // 0x08
    bool m_on;                 // 0x0c
    bool m_was;                // 0x0d
};

// The same object as CUnkPageWindow in game_level_constructor.cpp and CUnkShadow in game_level_destructor.cpp:
// forwards_by_member.cpp names these functions so, and light_updating.cpp calls it CUnkTexturePool.
class CUnkShadowLayers {
public:
    void Unk0x00605aa0(); // forwards_by_member.cpp
    void Unk0x00605a70(float p_delta);
};

class CUnkTexturePool {
public:
    void Unk0x00605a10(); // light_updating.cpp
};

void __fastcall Unk0x00605ac0(void* p_this); // small_stubs.cpp

// The same object as CDaviGameLevel in game_level_constructor.cpp.
class CDaviMenuLevel {
public:
    void Unk0x004b5060(int p_first, int p_second);

    char m_unk0x00[0x34];
    CUnkDrawnNode* m_drawn; // 0x34
    CUnkShownNode* m_shown; // 0x38
    char m_unk0x3c[0x5c - 0x3c];
    CUnkShadowLayers* m_unk0x5c; // 0x5c
    int m_unk0x60;
    void* m_vizMgr; // 0x64: STRONGLY SUPPORTED, see game_level_constructor.cpp
};

// The first argument is a CUnkDrawEvent, the second the turn: 0 comes LIKELY before the drawing, 1 after it. Every object
// is told at most once in each turn of a frame. Without a manager every object of the list is shown.
// FUNCTION: KNIGHTRIDER 0x004b5060
void CDaviMenuLevel::Unk0x004b5060(int p_first, int p_second)
{
    CUnkDrawEvent* event = reinterpret_cast<CUnkDrawEvent*>(p_first);
    switch (p_second) {
    case 1: {
        for (CUnkDrawnNode* node = m_drawn; node; node = node->m_next) {
            CUnkDrawnObject* object = node->m_object;
            if (!object->m_unk0xb0 && !object->m_unk0xa4 && object->m_unk0xc0 && !object->m_unk0xc1
                && object->m_frameAfter != event->m_level->m_frame) {
                object->V08(event, 1);
                object->m_dirtyAfter = false;
                object->m_frameAfter = event->m_level->m_frame;
            }
        }
        break;
    }
    case 0: {
        for (CUnkShownNode* hidden = m_shown; hidden; hidden = hidden->m_next) {
            hidden->m_item->m_node->m_on = false;
        }
        for (CUnkDrawnNode* node = m_drawn; node; node = node->m_next) {
            CUnkDrawnObject* object = node->m_object;
            if (!object->m_unk0xb0 && !object->m_unk0xa4 && object->m_unk0xc0 && !object->m_unk0xc1
                && object->m_frameBefore != event->m_level->m_frame) {
                object->V08(event, 0);
                object->m_dirtyBefore = false;
                object->m_frameBefore = event->m_level->m_frame;
            }
        }
        bool all = m_vizMgr == 0;
        for (CUnkShownNode* shown = m_shown; shown; shown = shown->m_next) {
            CUnkShownItem* item = shown->m_item;
            if (all) {
                item->m_node->m_on = true;
            }
            item->m_node->Update();
        }
        m_unk0x5c->Unk0x00605a70(event->Delta());
        m_unk0x5c->Unk0x00605aa0();
        Unk0x00605ac0(m_unk0x5c);
        reinterpret_cast<CUnkTexturePool*>(m_unk0x5c)->Unk0x00605a10();
        break;
    }
    }
}
