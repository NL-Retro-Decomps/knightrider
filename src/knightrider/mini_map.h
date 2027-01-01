#ifndef MINI_MAP_H
#define MINI_MAP_H

// The small map in the corner of the screen, with a mark for the vehicle and for each target. The class names
// CAppCameraPropertyStaticMiniMap and CTargetVisual are the game's (from its RTTI), the others are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

struct CUnkPosition {
    float m_x;
    float m_y;
    float m_z;
};

struct CUnkRotation {
    float m_entries[9];
};

struct CUnkColour {
    CUnkColour() {}

    float m_r;
    float m_g;
    float m_b;
    float m_a;
};

class CUnkCounted;
class CUnkPlain;
class CUnkSceneParent;
class CUnkSceneNode;
struct CUnkMapStep;

// Only what the two files of the mini map need. CONFIRMED: 0x00433fb0 is slot 3 of its vtable (0x0060f988), and its
// destructor (0x004336c0) releases 0x10 and 0x14 as counted pointers. camera_static_constructors.cpp and
// deleting_destructors.cpp describe the class with its base, CDaviCameraPropertyStatic. Here the function is not
// virtual, there is no base, and the two pointers are plain.
class CAppCameraPropertyStaticMiniMap {
public:
    // The mark of one target.
    class CTargetVisual : public CDaviRC {
    public:
        CTargetVisual(CUnkCounted* p_object); // tiny_methods.cpp

        CUnkCounted* m_object; // 0x08
    };

    // The marks. It grows and shrinks by calls.
    class Visuals {
    public:
        inline void Add(const CDaviRCPtr<CTargetVisual>& p_item);
        inline void Remove(int p_index, int p_count);

        CDaviRCPtr<CTargetVisual>* m_items; // 0x00
        int m_count;                        // 0x04
        int m_capacity;                     // 0x08
    };

    void Unk0x00433fb0(CUnkMapStep* p_step);
    CUnkCounted* Unk0x00434330();

    char m_unk0x00[0x10];
    void* m_car;                // 0x10: camera_target_of_kitt.cpp looks it up
    CTargetVisual* m_ownVisual; // 0x14: the mark of the vehicle
    char m_unk0x18[0x20 - 0x18];
    CUnkSceneParent* m_root; // 0x20: of the scene at 0x18
    char m_unk0x24[0x4c - 0x24];
    // 0x4c: STRONGLY SUPPORTED, the node that holds the camera. 0x00433810 makes it and attaches the object at 0x48 to
    // it, in which it writes a viewport and a frustum. It gets the x and y of the vehicle and its turn, at height zero.
    CUnkSceneNode* m_cameraNode;
    char m_unk0x50[0x54 - 0x50];
    Visuals m_visuals; // 0x54
    float m_size;      // 0x60: of a mark

    // 0x00433810 reads these from section "HUD_MiniMap" of the settings.
    CUnkColour m_chosen;  // 0x64: "TargetColorSelected", of the target that is chosen
    CUnkColour m_colour;  // 0x74: "TargetColorNotSelected", of the others and of the vehicle
    CUnkPlain* m_picture; // 0x84: "TargetTexture", of a mark
};

#endif
