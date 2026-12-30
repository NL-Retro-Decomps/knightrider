// The constructor of the director of a cinematic. CDaviGameObject and CDaviGameObjectCinematicDirector are the
// game's names (from its RTTI); members and the other names are ours.

#include "davi_string.h"

class CDaviGameObject {
public:
    CDaviGameObject(void* p_name, void* p_type);
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc4 - 4];
};

class CUnk0x004cbf90 {
public:
    CUnk0x004cbf90(void* p_value); // table_lookups.cpp

    void* m_unk0x00;
};

struct CUnkDirectorPoint {
    CUnkDirectorPoint() {}
    CUnkDirectorPoint(float p_x, float p_y, float p_z) : x(p_x), y(p_y), z(p_z) {}

    float x;
    float y;
    float z;
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x005564d0
void Unk0x005564d0()
{
}
#pragma auto_inline(on)

struct CUnkDirectorState {
    CUnkDirectorState() : m_call(Unk0x005564d0), m_on(true), m_first(-1), m_last(-1) {}

    void (*m_call)(); // 0xd4
    bool m_on;        // 0xd8
    int m_first;      // 0xdc
    int m_last;       // 0xe0
};

class CDaviGameObjectCinematicDirector : public CDaviGameObject {
public:
    CDaviGameObjectCinematicDirector(const DaviString& p_name, void* p_maker);
    virtual ~CDaviGameObjectCinematicDirector();

    int m_unk0xc4;
    int m_unk0xc8;
    int m_unk0xcc;
    int m_unk0xd0;
    CUnkDirectorState m_unk0xd4;
    CUnk0x004cbf90 m_unk0xe4;
    CUnkDirectorPoint m_unk0xe8;
};

// FUNCTION: KNIGHTRIDER 0x004200d0
CDaviGameObjectCinematicDirector::CDaviGameObjectCinematicDirector(const DaviString& p_name, void* p_maker)
    : CDaviGameObject((void*) &p_name, p_maker), m_unk0xc4(0), m_unk0xc8(0), m_unk0xcc(0), m_unk0xd0(0),
      m_unk0xe4(0)
{
    m_unk0xe8 = CUnkDirectorPoint(0.0f, 0.0f, 0.0f);
}
