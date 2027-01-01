#ifndef DAVI_GAME_OBJECT_SKIDMARK_H
#define DAVI_GAME_OBJECT_SKIDMARK_H

// The deleting destructor of CDaviGameObjectSkidMark. The class name is the game's (from its RTTI);
// the member names are ours. The class declares no destructor of its own: the compiler's
// deleting destructor stores no table of its own, as in the original.

// A counted object: the reference count is at 0x04 and the last release deletes it. The name is ours.
class CUnkCountedSkidMark { // name guessed
public:
    virtual ~CUnkCountedSkidMark() {}

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// A pointer to a counted object, released when the pointer goes. The name is ours.
class CUnkCountedSkidMarkPtr { // name guessed
public:
    CUnkCountedSkidMarkPtr() : m_object(0) {}
    ~CUnkCountedSkidMarkPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    void operator=(CUnkCountedSkidMark* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }

    CUnkCountedSkidMark* m_object; // 0x00
};

class CDaviGameObject {
public:
    CDaviGameObject(void* p_name, void* p_type); // game_object_constructor.cpp
    virtual ~CDaviGameObject();

    void Unk0x004b9740(void* p_node, bool p_value); // not written yet
};

extern const float g_unk0x00613b5c; // float_constants.cpp: -1.0

// A value on its way, with its start.
struct CUnkMarkFade {
    CUnkMarkFade(float p_value) : m_value(p_value), m_from(g_unk0x00613b5c), m_speed(1.0f), m_running(true) {}

    float m_value;  // 0x00
    float m_from;   // 0x04
    float m_speed;  // 0x08
    bool m_running; // 0x0c
};

struct CUnkMarkPlace {
    float m_x;
    float m_y;
    float m_z;
};

class CUnk0x0050a290 {
public:
    CUnk0x0050a290(); // small_methods2.cpp

    int m_unk0x00[2];
};

class DaviString;
class CTriStrip;
class CUnkKeyedStore;

// VTABLE: KNIGHTRIDER 0x00614d0c
class CDaviGameObjectSkidMark : public CDaviGameObject {
public:
    CDaviGameObjectSkidMark(const DaviString& p_name, CTriStrip* p_strip, int p_place, CUnkKeyedStore* p_type);

    char m_unk0x004[0xc4 - 4];
    CUnkCountedSkidMarkPtr m_strip; // 0xc4: what is drawn
    CUnkCountedSkidMarkPtr m_node;  // 0xc8
    int m_unk0xcc;                  // 0xcc
    CUnkMarkFade m_unk0xd0;         // 0xd0
    CUnkMarkFade m_unk0xe0;         // 0xe0
    float m_unk0xf0;                // 0xf0
    float m_unk0xf4;                // 0xf4
    bool m_unk0xf8;                 // 0xf8
    CUnkMarkPlace m_unk0xfc;        // 0xfc
    CUnk0x0050a290 m_unk0x108;      // 0x108
};

// SYNTHETIC: KNIGHTRIDER 0x00500a30
// CDaviGameObjectSkidMark::`scalar deleting destructor'

#endif
