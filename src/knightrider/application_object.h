#ifndef APPLICATION_OBJECT_H
#define APPLICATION_OBJECT_H

// The application with the members that it adds to its base, for its constructor (application_constructor.cpp), its
// destructor (application_end.cpp) and its file paths (application_file_paths.cpp). CApplication, CDaviNiApplication and
// CDaviGameClock are the game's names (from its RTTI); the other names are ours.

#include "ni_application.h"

struct CUnkPlaySetup;
class CDaviSettingList;

// A counted object that is ended in place.
class CUnkEnded : public CDaviRC {
public:
    void End()
    {
        m_refs = -1;
        delete this;
    }
    __forceinline void ReleaseInPlace()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }
};

struct CUnkEndedPointer {
    CUnkEndedPointer() : m_object(0) {}
    ~CUnkEndedPointer()
    {
        if (m_object) {
            m_object->ReleaseInPlace();
        }
    }
    void End()
    {
        if (m_object) {
            m_object->End();
            m_object = 0;
        }
    }

    CUnkEnded* m_object; // 0x00
};

// base_derived_constructors.cpp has the constructor and the bases. Its virtual destructor is left out here, because
// 0x00419c40 does not call it.
class CDaviGameClock {
public:
    CDaviGameClock(float p_maxStep);

    void* m_vtable; // 0x00
    char m_unk0x04[0x34 - 0x04];
};

class CApplication;

// The step of a frame: 0x0041a5b0 sets the two times and gives the address of this (game_state_forwards.cpp). LIKELY the same
// three members as the CUnkPlayStep that the states of the game get.
struct CUnkFrameStep {
    CUnkFrameStep() : m_time(0.0f), m_delta(0.0f), m_application(0) {}
    // A function for the match: with the three assignments in its place 0x00419820 differs.
    void Set(float p_time, float p_delta, CApplication* p_application)
    {
        m_time = p_time;
        m_delta = p_delta;
        m_application = p_application;
    }

    float m_time;                // 0x00
    float m_delta;               // 0x04
    CApplication* m_application; // 0x08
};

// small_passers.cpp has the constructor; render_options.cpp, which reads the two from the settings, calls the class
// CUnk0x004322b0.
class CUnkTwoFlags {
public:
    CUnkTwoFlags();

    char m_unk0x00;
    bool m_first;  // 0x01
    bool m_second; // 0x02
};

// application_end.cpp has the annotation of the table, 0x0060eae4.
class CApplication : public CDaviNiApplication {
public:
    CApplication();
    virtual ~CApplication();
    DaviString Unk0x0041a920(const DaviString& p_name, const DaviString& p_kind); // application_file_paths.cpp

    char m_unk0x398[0x3a8 - 0x398]; // whether these are of this class or of its base is not known
    CUnkEndedPointer m_state;       // 0x3a8: a CAppGameStateMain (game_state_forwards.cpp)
    CUnkPlaySetup* m_setup;         // 0x3ac
    CUnkEndedPointer m_compiler;    // 0x3b0: a CAppMissionCompiler (submission_part_end.cpp)
    CDaviGameClock m_clock;         // 0x3b4
    CUnkFrameStep m_step;           // 0x3e8
    // 0x0041a5b0 clears it when it sets the step. game_state_forwards.cpp has it as 0x0c of the step instead; which of the
    // two is right is not proven.
    bool m_unk0x3f4;                // 0x3f4
    bool m_disableSound;            // 0x3f5: "DisableSound"
    bool m_tweakCarSound;           // 0x3f6: "TweakCarSound"
    bool m_screenShotMode;          // 0x3f7: "ScreenShotMode"
    unsigned short m_frames;        // 0x3f8: ini_file_openers.cpp
    CUnkTwoFlags m_renderFlags;     // 0x3fa
};

#endif
