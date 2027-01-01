#ifndef NI_SCENE_H
#define NI_SCENE_H

// A scene that is read from a file, with its cameras. CDaviNiScene and CDaviNiCamera are the game's names (from its
// RTTI), the others are ours. That the two functions below belong to CDaviNiScene is STRONGLY SUPPORTED: they use the
// members that its constructor 0x00489f40 and its destructor 0x00489f90 (counted_constructors_two.cpp) have.
// CUnkNodeOwner of kind_and_state_steps.cpp is the same class.

#include "davi_array.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

class CDaviNiCamera;
class CUnkSceneGroup;
class CUnkPlainCounted;

class CUnkNodeUser {
public:
    int m_unk0x00;
    bool m_used;                                     // 0x04
    DaviArray<CDaviRCPtr<CDaviNiCamera> > m_cameras; // 0x08
};

// It is a CDaviRC. The base is left out here, because scene_camera_making.cpp needs its own description of CDaviRC.
class CDaviNiScene {
public:
    bool Unk0x0048a290(const DaviString& p_path, DaviString& p_error, void* p_owner); // scene_file_loading.cpp
    CDaviRCPtr<CDaviNiCamera> Unk0x0048a4b0();                                        // scene_camera_making.cpp

    void SetScene(CUnkSceneGroup* p_scene); // scene_file_loading.cpp

    char m_unk0x00[8];                  // the vtable and the count of CDaviRC
    CDaviRCPtr<CUnkSceneGroup> m_scene; // 0x08
    CUnkNodeUser m_user;                // 0x0c
    CUnkPlainCounted* m_carried;        // 0x20, counted
    bool m_unk0x24;
    bool m_unk0x25;
    float m_unk0x28;
    DaviString m_path; // 0x2c
};

#endif
