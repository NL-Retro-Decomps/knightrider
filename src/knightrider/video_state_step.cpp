// The steps of the game state that shows a video. CDaviVideoGameState and CDaviVideoPlayerPC are the game's names (from its
// RTTI), the others are ours.

#define DAVI_RC_CALLS_RELEASE
#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "node_pointer.h"
#include "video_player.h"

class CUnkHeld : public CDaviRC {};

class CUnkCallee0x004be8a0 {
public:
    void Unk0x004be8a0(int p_unk, CDaviRCPtr<CUnkHeld> p_held); // small_methods2.cpp: goes to another step
};

// The same function with a pointer whose constructor is a call (0x00490050). The NiNode only serves the match: the pointer
// passed is 0, and the linker folded the constructors of such pointers into one (cinematic_director_drawing.cpp), so it does
// not show that a node is meant.
typedef void (CUnkCallee0x004be8a0::*CUnkGoToWithCall)(int p_step, CDaviRCPtr<NiNode> p_held);

// The counted pointer to the player. The original lets go of it in three ways, LIKELY because the compiler put less and
// less in place; here each way has a function of its own. Found by trying: one pointer with one release does not match.
class CUnkPlayerPointer {
public:
    void operator=(CDaviVideoPlayerPC* p_player)
    {
        if (p_player) {
            p_player->AddRef();
        }
        if (m_player) {
            m_player->Drop();
        }
        m_player = p_player;
    }
    void ClearInPlace()
    {
        if (m_player) {
            m_player->DropInPlace();
        }
        m_player = 0;
    }
    void Clear()
    {
        if (m_player) {
            m_player->Release();
        }
        m_player = 0;
    }
    CDaviVideoPlayerPC* operator->() const { return m_player; }

private:
    CDaviVideoPlayerPC* m_player; // 0x00
};

// The application, as application_renderer_start.cpp has it.
struct CUnkRendererApplication {
    char m_unk0x00[0x0c];
    CUnkPixelTexture* m_renderer; // 0x0c
};

// STRONGLY SUPPORTED that 0x08 is the application: main_state_videos.cpp and others have it there in the events of the
// other game states.
struct CUnkVideoEvent {
    CUnkPixelTexture* Renderer() const { return m_application->m_renderer; }

    char m_unk0x00[0x08];
    CUnkRendererApplication* m_application; // 0x08
};

class CDaviVideoGameState {
public:
    virtual ~CDaviVideoGameState();
    virtual void Unk0x004e20f0(CUnkVideoEvent* p_event); // vtable+0x04

    char m_unk0x04[0x10 - 0x04];
    int m_step;  // 0x10
    bool m_done; // 0x14
    char m_unk0x15[0x28 - 0x15];
    DaviString m_video; // 0x28
    int m_unk0x2c;
    CUnkPlayerPointer m_player; // 0x30
};

// Step 0 opens the video, step 1 shows it until it ends, steps 2 and 3 (the video could not be opened) end the state.
// FUNCTION: KNIGHTRIDER 0x004e20f0
void CDaviVideoGameState::Unk0x004e20f0(CUnkVideoEvent* p_event)
{
    switch (m_step) {
    case 0:
        m_player = new CDaviVideoPlayerPC;
        if (!m_player->Open(m_video, p_event->Renderer())) {
            m_player.ClearInPlace();
            reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(3, 0);
        }
        else {
            reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(1, 0);
        }
        break;
    case 1:
        m_player->Update();
        if (!m_player->HasEnded()) {
            break;
        }
        // Falls through: the video has ended.
    case 2:
        m_player.Clear();
        m_done = true;
        reinterpret_cast<CUnkCallee0x004be8a0*>(this)->Unk0x004be8a0(2, 0);
        break;
    case 3:
        m_player.Clear();
        m_done = true;
        (reinterpret_cast<CUnkCallee0x004be8a0*>(this)->*reinterpret_cast<CUnkGoToWithCall>(
            &CUnkCallee0x004be8a0::Unk0x004be8a0))(2, static_cast<NiNode*>(0));
        break;
    }
}
