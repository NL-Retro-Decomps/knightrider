// The end of a part of a mission. Which classes are the game's and which are ours is in submission_state.h.

#define DAVI_RC_CALLS_RELEASE
#define SUBMISSION_ENDS_POINTERS

// At this depth the end of an item in the row stays a call of the deleting destructor, as in the original. The
// depth was found by trying.
#pragma inline_depth(2)

#include "submission_state.h"

#include "davi_array.h"
#include "davi_setting.h"

class CLeaf0x00436d10 {
public:
    void Unk0x00436d10(); // leaf_getters_100.cpp
};

class CUnkScriptDisplay {
public:
    void Unk0x00435a20(float p_first, float p_second, int p_third); // mission_compiler.cpp
};

class CUnk0x00435a60 {
public:
    void Unk0x00435a60(int p_unk); // trivial_methods.cpp
};

class CUnkSessionHolder {
public:
    void Unk0x005534e0(); // leaf_methods_three.cpp
};

class CUnk0x00483ec0 {
public:
    CDaviSettingList* Unk0x00483ec0(); // hundred_byte_methods.cpp: the settings file
};

struct CUnkShownItem {
    char m_unk0x00[0x0c];
    CLeaf0x00436d10* m_lamp; // 0x0c
};

struct CUnkShownList {
    int m_unk0x00[2];
    DaviArray<CDaviRCPtr<CFixedProperty> > m_items; // 0x08
    int m_first;                                   // 0x14
    int m_second;                                  // 0x18
};

// Ends the part when it is done or failed: makes the compiler of the missions when there is none, lets that drop its
// session and its row (0x005534e0) either way, clears what KITT shows, and goes on to what is said or to the fade.
// FUNCTION: KNIGHTRIDER 0x00418400
void CAppGameStateSubmission::Unk0x00418400(void* p_unk)
{
    CUnkPlayApp* app = static_cast<CUnkPlayStep*>(p_unk)->m_app;
    CUnkPlayResult* result = &app->m_setup->m_result;
    bool done = result->m_done;
    if (!done && !result->m_failed) {
        return;
    }
    if (!app->m_compiler.Get()) {
        app->m_compiler = new CAppMissionCompiler;
        if (reinterpret_cast<CUnk0x00483ec0*>(app)
                ->Unk0x00483ec0()
                ->Unk0x004dc210("DaemonCompiler")
                ->Unk0x004dca10("GenerateEventMessages", "0")
                ->Unk0x004dd850()
                .ToBool()) {
            app->m_compiler->m_generateMessages = true;
        }
        else {
            app->m_compiler->m_generateMessages = false;
        }
    }
    reinterpret_cast<CUnkSessionHolder*>(app->m_compiler.Get())->Unk0x005534e0();
    CKittVehicle* kitt = Kitt();
    CUnkShownList* shown = kitt->m_shown;
    for (int i = 0; i < shown->m_items.Count(); i++) {
        CLeaf0x00436d10* lamp = reinterpret_cast<CUnkShownItem*>(shown->m_items[i].Get())->m_lamp;
        if (lamp) {
            lamp->Unk0x00436d10();
        }
    }
    shown->m_items.Clear(true);
    shown->m_first = -1;
    shown->m_second = -1;
    kitt->m_display->Unk0x00435a20(1.0f, 0.0f, 20);
    reinterpret_cast<CUnk0x00435a60*>(kitt->m_display)->Unk0x00435a60(0);
    if (done) {
        Unk0x004185e0(p_unk);
    }
    else {
        reinterpret_cast<CUnkFadeStarter*>(this)->Unk0x00418bc0(reinterpret_cast<int>(p_unk));
    }
}
