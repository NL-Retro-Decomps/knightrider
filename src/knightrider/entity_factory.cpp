// What makes an entity and gives it physics and sound where the settings have them. The class names are the game's
// (from its RTTI); the other names are ours.

#include "davi_rc_ptr.h"
#include "davi_string.h"

DaviString Unk0x0048dda0(void* p_node); // small_forwards.cpp: the name of the node

struct IniSection;

class CDaviIniFile {
public:
    IniSection* FindSection(const char* p_name) const; // ini_file.cpp
};

class CDaviGameState {
public:
    virtual ~CDaviGameState();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// The linker kept one copy of equal copy constructors, the one of game_state_tree.cpp: it is declared here.
template <>
CDaviRCPtr<CDaviGameState>::CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

bool Unk0x004c01a0(CDaviRCPtr<CDaviGameState> p_node, bool p_unk); // node_iterators.cpp

class CDaviObjectVirtualNoCopy {
public:
    CDaviObjectVirtualNoCopy(); // vehicle_of_cheap_traffic_state.cpp
    virtual ~CDaviObjectVirtualNoCopy();
};

class CDaviRC : public CDaviObjectVirtualNoCopy {
public:
    CDaviRC() : m_refs(0) {}

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CDaviSoundProperty : public CDaviRC {
public:
    CDaviSoundProperty()
        : m_unk0x08(false), m_unk0x09(false), m_unk0x0a(true), m_unk0x0b(true), m_unk0x0c(""), m_unk0x10(-1)
    {
    }

    bool m_unk0x08;
    bool m_unk0x09;
    bool m_unk0x0a;
    bool m_unk0x0b;
    DaviString m_unk0x0c;
    int m_unk0x10;
};

class CDaviGameObjectPhysics {
public:
    CDaviGameObjectPhysics() : m_unk0x04(0), m_unk0x08(false), m_unk0x0c(0), m_unk0x10(0), m_unk0x14(0) {}
    virtual ~CDaviGameObjectPhysics();

    int m_unk0x04;
    bool m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
};

// The virtual functions of the two parts that are called here.
class CUnkReadPart {
public:
    virtual void V00();
    virtual void Read(CDaviIniFile* p_file); // vtable+0x04
};

class CUnkPhysicsPart {
public:
    virtual void V00();
    virtual void V01();
    virtual void Unk0x08(void* p_object, CDaviIniFile* p_file, int p_a, int p_b, int p_c); // vtable+0x08
};

class CDaviGameObjectSPOSimWait {
public:
    void Unk0x004b7820(CDaviGameState* p_node, int p_unk); // effect_factory_methods.cpp
};

class CDaviGameObjectEntity {
public:
    char m_unk0x00[0x3c];
    int m_unk0x3c; // 0x3c
    char m_unk0x40[0xc4 - 0x40];
    CDaviGameObjectPhysics* m_physics;        // 0xc4
    CDaviRCPtr<CDaviSoundProperty> m_sound;   // 0xc8
};

class CDaviGameObjectEntityType {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual CDaviGameObjectEntity* Unk0x14(DaviString* p_name); // vtable+0x14
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual int Unk0x30();                                     // vtable+0x30

    CDaviGameObjectEntity* Unk0x004b9ad0(CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b);

    int Number() const { return m_number; }

    char m_unk0x04[0x0c - 0x04];
    int m_number; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x004b9ad0
CDaviGameObjectEntity* CDaviGameObjectEntityType::Unk0x004b9ad0(
    CDaviRCPtr<CDaviGameState> p_state, CDaviIniFile* p_file, int p_a, int p_b)
{
    DaviString name = DaviString::Format("%s_%d", Unk0x0048dda0(p_state.Get()).Text(), Number());
    CDaviGameObjectEntity* object = Unk0x14(&name);
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(object)->Unk0x004b7820(p_state.Get(), 2);
    if (p_file->FindSection("Physics")) {
        object->m_physics = new CDaviGameObjectPhysics;
        reinterpret_cast<CUnkPhysicsPart*>(object->m_physics)->Unk0x08(object, p_file, p_a, p_b, Unk0x30());
    }
    if (p_file->FindSection("Sound")) {
        object->m_sound = new CDaviSoundProperty;
        reinterpret_cast<CUnkReadPart*>(object->m_sound.Get())->Read(p_file);
    }
    if (Unk0x004c01a0(p_state, false)) {
        reinterpret_cast<CDaviGameObjectSPOSimWait*>(object)->Unk0x004b7820(0, object->m_unk0x3c);
    }
    return object;
}
