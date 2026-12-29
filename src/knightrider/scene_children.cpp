// Walking the pointers that a scene object keeps to others: finding one by name, passing a message on and
// switching them. The class names are the game's where they are written in full (from its RTTI); names with
// Unk in them, the members and the functions are ours.

#include "davi_rc.h"
#include "davi_string.h"

#include <string.h>

// A counted pointer to an object of the scene, which empties when the object goes.
struct CUnkSceneProxy {
    char m_unk0x00[0x8];
    void* m_object; // 0x08
};

template <class T>
class CUnkScenePtr {
public:
    T* Object() const { return static_cast<T*>(m_proxy->m_object); }
    // two methods: with one, the compiler jumps past the test that follows, and the original does not
    T* Get() const { return !m_proxy ? 0 : Object(); }

    CUnkSceneProxy* m_proxy;
};

class CDaviGameObject {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38(void* p_from, const DaviString& p_text); // vtable+0x38: a message
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual bool Unk0x4c(void* p_contact);

    void Unk0x004b7570(void* p_from, const DaviString& p_text);

    char m_unk0x04[0x70 - 0x04];
    DaviString m_unk0x70; // 0x70: the name
    char m_unk0x74[0x84 - 0x74];
    CUnkScenePtr<CDaviGameObject>* m_unk0x84; // 0x84: the children
    int m_unk0x88;                            // 0x88
};

// FUNCTION: KNIGHTRIDER 0x004b7570
void CDaviGameObject::Unk0x004b7570(void* p_from, const DaviString& p_text)
{
    for (int i = 0; i < m_unk0x88; i++) {
        CDaviGameObject* child = m_unk0x84[i].Get();
        if (child) {
            child->Unk0x38(p_from, p_text);
        }
    }
}

class CUnkScriptPlayer {
public:
    CDaviGameObject* Unk0x004b56b0(const DaviString& p_name);

    char m_unk0x00[0x8];
    CUnkScenePtr<CDaviGameObject>* m_unk0x08; // 0x08
    int m_unk0x0c;                            // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x004b56b0
CDaviGameObject* CUnkScriptPlayer::Unk0x004b56b0(const DaviString& p_name)
{
    for (int i = 0; i < m_unk0x0c; i++) {
        CDaviGameObject* object = m_unk0x08[i].Get();
        if (object) {
            const char* key = p_name.Text(); // read here, as the original does
            if (!_strcmpi(object->m_unk0x70.Text(), key)) {
                return object;
            }
        }
    }
    return 0;
}

struct CUnkCoronaLight {
    char m_unk0x00[0x16c];
    bool m_unk0x16c; // 0x16c
};

class CDaviGameObjectCorona : public CDaviGameObject {
public:
    void Unk0x004b9620(void* p_from, const DaviString& p_text);

    char m_unk0x8c[0xc4 - 0x8c];
    CUnkCoronaLight* m_unk0xc4; // 0xc4
};

// FUNCTION: KNIGHTRIDER 0x004b9620
void CDaviGameObjectCorona::Unk0x004b9620(void* p_from, const DaviString& p_text)
{
    if (m_unk0xc4) {
        bool on = m_unk0xc4->m_unk0x16c;
        bool toggle;
        if (!_strcmpi(p_text.Text(), "Collide")) {
            toggle = on;
        }
        else if (!_strcmpi(p_text.Text(), "on")) {
            toggle = !on;
        }
        else if (!_strcmpi(p_text.Text(), "off")) {
            toggle = on;
        }
        else if (!_strcmpi(p_text.Text(), "toggle")) {
            toggle = true;
        }
        else {
            toggle = false;
        }
        if (toggle) {
            m_unk0xc4->m_unk0x16c = !m_unk0xc4->m_unk0x16c;
        }
    }
    for (int i = 0; i < m_unk0x88; i++) {
        CDaviGameObject* child = m_unk0x84[i].Get();
        if (child) {
            child->Unk0x38(p_from, p_text);
        }
    }
}

struct CUnkTriggerContact {
    char m_unk0x00[0x0c];
    int m_unk0x0c; // 0x0c
};

CDaviGameObject* Unk0x004bb470(int p_unk);

class CDaviGameObjectTrigger : public CDaviGameObject {
public:
    void Unk0x0052bd90(CUnkTriggerContact* p_contact, int p_unk);
    void Unk0x0052ea40();

    char m_unk0x8c[0xfc - 0x8c];
    CUnkScenePtr<CDaviGameObject>* m_unk0xfc; // 0xfc: what the trigger tells
    int m_unk0x100;                           // 0x100
    char m_unk0x104[0x108 - 0x104];
    DaviString m_unk0x108; // 0x108: what it tells them
    char m_unk0x10c[0x118 - 0x10c];
    CUnkTriggerContact* m_unk0x118; // 0x118
};

// Does not match yet: the compiler picks other registers (an effective match).
// FUNCTION: KNIGHTRIDER 0x0052bd90
void CDaviGameObjectTrigger::Unk0x0052bd90(CUnkTriggerContact* p_contact, int p_unk)
{
    if (Unk0x4c(p_contact)) {
        for (int i = 0; i < m_unk0x100; i++) {
            CDaviGameObject* object = m_unk0xfc[i].Get();
            if (object && object != Unk0x004bb470(p_contact->m_unk0x0c)) {
                object->Unk0x38(p_contact, m_unk0x108);
            }
        }
    }
}

// Does not match yet: the compiler picks other registers (an effective match).
// FUNCTION: KNIGHTRIDER 0x0052ea40
void CDaviGameObjectTrigger::Unk0x0052ea40()
{
    for (int i = 0; i < m_unk0x100; i++) {
        CDaviGameObject* object = m_unk0xfc[i].Get();
        if (object && object != Unk0x004bb470(m_unk0x118->m_unk0x0c)) {
            object->Unk0x38(m_unk0x118, m_unk0x108);
        }
    }
}

struct CUnkScriptTrack {
    void Unk0x0052d750();
};

class CUnk0x0052d740 {
public:
    void Unk0x0052d740();
};

struct CUnkChopperBody {
    char m_unk0x00[0x100];
    CUnkScenePtr<CUnk0x0052d740> m_unk0x100; // 0x100
};

class CUnkFormSound {
public:
    void Unk0x004d3680(int p_unk);
    void Unk0x004d36b0();
};

struct CUnkChopperSounds {
    char m_unk0x00[0x1c];
    CUnkFormSound** m_sounds; // 0x1c
};

class CUnk0x004d2870;
extern CUnk0x004d2870* g_unk0x0065b5f4;

class CGOControllerChopper {
public:
    void Unk0x00436030(bool p_on);

    char m_unk0x00[0xc8];
    CUnkScenePtr<CUnkChopperBody> m_unk0xc8; // 0xc8
    char m_unk0xcc[0xd0 - 0xcc];
    int m_unk0xd0; // 0xd0: its sound
};

// FUNCTION: KNIGHTRIDER 0x00436030
void CGOControllerChopper::Unk0x00436030(bool p_on)
{
    CUnkFormSound* sound = reinterpret_cast<CUnkChopperSounds*>(g_unk0x0065b5f4)->m_sounds[m_unk0xd0];
    CUnkChopperBody* body = m_unk0xc8.Get();
    if (p_on) {
        sound->Unk0x004d3680(1);
        if (body->m_unk0x100.Get()) {
            body->m_unk0x100.Get()->Unk0x0052d740();
        }
    }
    else {
        sound->Unk0x004d36b0();
        if (body->m_unk0x100.Get()) {
            reinterpret_cast<CUnkScriptTrack*>(body->m_unk0x100.Get())->Unk0x0052d750();
        }
    }
}

struct CUnkShownScale {
    char m_unk0x00[0x28];
    float m_unk0x28; // 0x28

    float Scale() const { return m_unk0x28; }
};

struct CUnkShownObject {
    char m_unk0x00[0x40];
    int m_unk0x40; // 0x40
    char m_unk0x44[0x98 - 0x44];
    CUnkShownScale* m_unk0x98; // 0x98
};

class CUnk0x006021d0 {
public:
    int Unk0x006021d0(float* p_scale);

    char m_unk0x00[0x48];
    CUnkScenePtr<CUnkShownObject> m_unk0x48; // 0x48
};

// FUNCTION: KNIGHTRIDER 0x006021d0
int CUnk0x006021d0::Unk0x006021d0(float* p_scale)
{
    CUnkShownObject* object = m_unk0x48.Get();
    if (object) {
        int result = object->m_unk0x40;
        *p_scale = object->m_unk0x98->Scale();
        return result;
    }
    *p_scale = 0.0f;
    return 0;
}

// Flags of a node of the engine; only the first is used here.
struct CUnkSceneNode {
    char m_unk0x00[0x14];
    unsigned short m_unk0x14; // 0x14

    void Show(bool p_on)
    {
        if (p_on) {
            m_unk0x14 |= 1;
        }
        else {
            m_unk0x14 &= ~1;
        }
    }
};

struct CUnkScenePart {
    char m_unk0x00[0x98];
    CUnkSceneNode* m_unk0x98; // 0x98
};

class CUnkPartNode : public CUnkSceneNode {
public:
    virtual void Unk0x00();
};

class CUnkGroupRoot {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual void Unk0x5c();
    virtual void Unk0x60(float p_time, int p_unk);

    char m_unk0x04[0x14 - 0x04];
    unsigned short m_unk0x14; // 0x14

    void Show(bool p_on)
    {
        if (p_on) {
            m_unk0x14 |= 1;
        }
        else {
            m_unk0x14 &= ~1;
        }
    }
};

void Unk0x004bdf50(CUnkScenePart* p_part, char p_unk);

class CUnk0x004ad330 {
public:
    void Unk0x004ad330();

    char m_unk0x00[0x18];
    bool m_unk0x18; // 0x18: shown
    bool m_unk0x19; // 0x19: to be applied
    char m_unk0x1a[0x20 - 0x1a];
    CUnkGroupRoot* m_unk0x20; // 0x20
    bool m_unk0x24;           // 0x24
    char m_unk0x25[0x34 - 0x25];
    CUnkScenePtr<CUnkScenePart>* m_unk0x34; // 0x34
    int m_unk0x38;                          // 0x38
};

// FUNCTION: KNIGHTRIDER 0x004ad330
void CUnk0x004ad330::Unk0x004ad330()
{
    if (m_unk0x24) {
        m_unk0x20->Unk0x60(0.0f, 1);
        m_unk0x24 = false;
    }
    if (m_unk0x19 == true) {
        m_unk0x20->Show(m_unk0x18);
        for (int i = 0; i < m_unk0x38; i++) {
            CUnkScenePart* part = m_unk0x34[i].Get();
            part->m_unk0x98->Show(m_unk0x18);
            if (!m_unk0x18) {
                Unk0x004bdf50(part, 1);
            }
        }
        m_unk0x19 = false;
    }
}

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004bdf50
void Unk0x004bdf50(CUnkScenePart* p_part, char p_unk)
{
    void* p_target = *(void**)((char*)p_part + 0x44);
    if (p_target && p_unk) {
        *(char*)((char*)p_target + 0xc) = p_unk;
    }
}
#pragma auto_inline(on)
