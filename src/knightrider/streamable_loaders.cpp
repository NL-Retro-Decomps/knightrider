// The loaders of the game's own scene objects make an empty one. The class names are the game's (from its RTTI); the
// base only stands for the engine's class, and its name and those of all members are ours.

#include "davi_array.h"
#include "zeroed.h"

class CUnkSceneBase0x0056aab0 {
public:
    CUnkSceneBase0x0056aab0();
    virtual ~CUnkSceneBase0x0056aab0();

    char m_unk0x04[0xe0 - 0x04];
};

// VTABLE: KNIGHTRIDER 0x006128e8
class NiDaviShadowSkinStreamable : public CUnkSceneBase0x0056aab0 {
public:
    NiDaviShadowSkinStreamable() {}
    virtual ~NiDaviShadowSkinStreamable();

    DaviArray<int> m_unk0xe0;
    DaviArray<int> m_unk0xec;
    DaviArray<int> m_unk0xf8;
};

class NiDaviChunkListStreamable : public CUnkSceneBase0x0056aab0 {
public:
    NiDaviChunkListStreamable() : m_unk0xec(-1) {}
    virtual ~NiDaviChunkListStreamable();

    DaviArray<int> m_unk0xe0;
    CUnkPreset<int> m_unk0xec;
};

class NiDaviWaypointsStreamable : public CUnkSceneBase0x0056aab0 {
public:
    NiDaviWaypointsStreamable() {}
    virtual ~NiDaviWaypointsStreamable();

    CUnkZeroed<void*> m_unk0xe0;
};

class NiDaviPhysicsStreamable : public CUnkSceneBase0x0056aab0 {
public:
    NiDaviPhysicsStreamable(); // engine_and_menu_constructors.cpp
    virtual ~NiDaviPhysicsStreamable();

    void* m_unk0xe0;
};

// FUNCTION: KNIGHTRIDER 0x004a97c0
extern "C" void* CreateObject0x004a97c0()
{
    return new NiDaviShadowSkinStreamable;
}

// FUNCTION: KNIGHTRIDER 0x004b1f30
extern "C" void* CreateObject0x004b1f30()
{
    return new NiDaviChunkListStreamable;
}

// FUNCTION: KNIGHTRIDER 0x004b25e0
extern "C" void* CreateObject0x004b25e0()
{
    return new NiDaviWaypointsStreamable;
}

// FUNCTION: KNIGHTRIDER 0x004d2120
extern "C" void* CreateObject0x004d2120()
{
    return new NiDaviPhysicsStreamable;
}
