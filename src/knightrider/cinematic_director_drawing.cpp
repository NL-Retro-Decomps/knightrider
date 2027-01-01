// What the director of a cinematic does for each of its kinds of drawing. CDaviGameObjectCinematicDirector and the
// classes of its type are the game's names (from its RTTI), all other names are ours. The surface is DirectDraw's, as
// far as used here.

#include "node_pointer.h"
#include "read_value.h"

#include <string.h>

// DirectDraw's DDBLTFX, of which only the size is set here.
struct CUnkBltEffects {
    CUnkBltEffects()
    {
        memset(this, 0, sizeof(*this));
        m_size = sizeof(*this);
    }

    unsigned int m_size; // 0x00
    char m_unk0x04[0x64 - 0x04];
};

struct CUnkSurface {
    virtual long __stdcall QueryInterface() = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall V0c() = 0;
    virtual long __stdcall V10() = 0;
    virtual long __stdcall Blt(
        void* p_to, CUnkSurface* p_source, void* p_from, unsigned long p_flags, CUnkBltEffects* p_effects) = 0; // 0x14
};

class CDaviGameObjectType {
public:
    virtual ~CDaviGameObjectType();

    char m_unk0x04[0x34 - 0x04];
};

// camera_director_type_constructor.cpp has the constructor.
class CDaviGameObjectCinematicDirectorType : public CDaviGameObjectType {
public:
    virtual ~CDaviGameObjectCinematicDirectorType();

    bool m_usable;          // 0x34
    void* m_picture;        // 0x38
    CUnkSurface* m_screen;  // 0x3c
    CUnkSurface* m_surface; // 0x40
};

// GLOBAL: KNIGHTRIDER 0x006335f8
// ??_R0?AVCDaviGameObjectCinematicDirectorType@@@8

class CDaviGameState;

// What a cinematic is drawn with (state_forwarders.cpp).
class CUnkPasser {
public:
    void Unk0x004b6c80(CDaviRCPtr<CDaviGameState> p_passed, int p_first, int p_second);
    void Unk0x004b6ce0(CDaviRCPtr<CDaviGameState> p_passed, int p_first);
    void Unk0x004b6d30(CDaviRCPtr<CDaviGameState> p_passed, int p_first);
};

// The same functions with a pointer whose constructor is a call (0x00490050), as in effect_fade_steps.cpp. What is
// passed is no game state but a node (STRONGLY SUPPORTED: 0x00490050 is the constructor of CDaviRCPtr<NiNode>; that it
// is exactly an NiNode is LIKELY). CDaviGameState only stands in for it in the declarations: the linker folded the
// functions of such pointers into one each, and game_state_tree.cpp gave them that type.
typedef void (CUnkPasser::*CUnkPassTwo)(CDaviRCPtr<NiNode> p_passed, int p_first, int p_second);
typedef void (CUnkPasser::*CUnkPassOne)(CDaviRCPtr<NiNode> p_passed, int p_first);

class CUnk0x0056f730 {
public:
    void Unk0x0056f730(); // leaf_methods_three.cpp
};

// The camera that draws (0x00659448). Its node comes from 0x00406bf0, the member at 0x08.
class CUnk0x00406bf0 {
public:
    int Unk0x00406bf0(); // trivial_methods.cpp

    char m_unk0x00[0x08];
    CUnk0x0056f730* m_drawer; // 0x08
};

extern int g_unk0x00659448; // leaf_methods_elements.cpp

class CUnk0x004203e0 {
public:
    int Unk0x004203e0(); // trivial_methods.cpp: the member at 0x64
};

class CUnk0x004d18a0 {
public:
    int Unk0x004d18a0(); // trivial_methods.cpp: the member at 0x0c
};

struct CUnkOwnerData {
    char m_unk0x00[0x64];
    CUnkPasser* m_passer; // 0x64
};

struct CUnkOwner {
    char m_unk0x00[0x0c];
    CUnkOwnerData* m_data; // 0x0c
};

class CUnkListeners {
public:
    void Unk0x0041df40(CUnkOwner* p_owner, int p_unk); // leaf_methods_elements.cpp
};

class CUnk0x00430770 {
public:
    void Unk0x004b7740(int p_value, int p_on); // leaf_methods_three.cpp
};

class CDaviGameObjectCinematicDirector {
public:
    void Unk0x004202a0(CUnkOwner* p_owner, int p_kind); // vtable+0x08

    char m_unk0x00[0x40];
    int m_unk0x40; // 0x40
    char m_unk0x44[0x6c - 0x44];
    CDaviGameObjectType* m_type; // 0x6c
    char m_unk0x70[0xc4 - 0x70];
    CUnkListeners** m_shots; // 0xc4
    int m_shotCount;         // 0xc8
    char m_unk0xcc[0xdc - 0xcc];
    int m_shot; // 0xdc: the one that plays (0x00420210, director_and_property_steps.cpp)
};

// Only for kind 0, first: what the level has at 0x64 is called three times with the node of the camera (LIKELY three
// passes of the drawing), or 0x0056f730 when the level has nothing there; then the same is done for what is below this
// object. After that, for every kind: the picture of the screen is copied to the surface of the film, where the type
// has one, and the current shot gets the call too.
// The variable `unk` and the ReadValue were found by trying variants: they give the registers of the original.
// FUNCTION: KNIGHTRIDER 0x004202a0
void CDaviGameObjectCinematicDirector::Unk0x004202a0(CUnkOwner* p_owner, int p_kind)
{
    CUnk0x00406bf0* camera = reinterpret_cast<CUnk0x00406bf0*>(g_unk0x00659448);
    if (p_kind == 0) {
        if (p_owner->m_data->m_passer) {
            int unk = m_unk0x40;
            (reinterpret_cast<CUnkPasser*>(
                 reinterpret_cast<CUnk0x004203e0*>(reinterpret_cast<CUnk0x004d18a0*>(p_owner)->Unk0x004d18a0())
                     ->Unk0x004203e0())
                 ->*reinterpret_cast<CUnkPassTwo>(&CUnkPasser::Unk0x004b6c80))(
                reinterpret_cast<NiNode*>(camera->Unk0x00406bf0()), unk, reinterpret_cast<int>(p_owner));
            (reinterpret_cast<CUnkPasser*>(
                 reinterpret_cast<CUnk0x004203e0*>(reinterpret_cast<CUnk0x004d18a0*>(p_owner)->Unk0x004d18a0())
                     ->Unk0x004203e0())
                 ->*reinterpret_cast<CUnkPassOne>(&CUnkPasser::Unk0x004b6ce0))(
                reinterpret_cast<NiNode*>(camera->Unk0x00406bf0()), reinterpret_cast<int>(p_owner));
            (reinterpret_cast<CUnkPasser*>(
                 reinterpret_cast<CUnk0x004203e0*>(reinterpret_cast<CUnk0x004d18a0*>(p_owner)->Unk0x004d18a0())
                     ->Unk0x004203e0())
                 ->*reinterpret_cast<CUnkPassOne>(&CUnkPasser::Unk0x004b6d30))(
                reinterpret_cast<NiNode*>(camera->Unk0x00406bf0()), reinterpret_cast<int>(p_owner));
        }
        else {
            camera->m_drawer->Unk0x0056f730();
        }
        reinterpret_cast<CUnk0x00430770*>(this)->Unk0x004b7740(reinterpret_cast<int>(p_owner), 0);
    }
    CDaviGameObjectCinematicDirectorType* type = dynamic_cast<CDaviGameObjectCinematicDirectorType*>(ReadValue(m_type));
    if (type->m_usable) {
        CUnkBltEffects effects;
        type->m_surface->Blt(0, type->m_screen, 0, 0x1000000, &effects); // DDBLT_WAIT
    }
    if (m_shot >= 0 && m_shot < m_shotCount) {
        m_shots[m_shot]->Unk0x0041df40(p_owner, p_kind);
    }
}
