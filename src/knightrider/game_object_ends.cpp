// Destructors of game objects and of small holders, as far as the program has them on their own. CDaviGameObject,
// CDaviGameObjectPhysics, CRaceMenuRequesterType, CDaviGameObjectSPOStartEnd and CDaviObjectNoCopy are the game's
// names (from its RTTI); the other names are ours.

// Counts its references itself. Its release marks the count first.
class CUnkEndMarked {
public:
    virtual ~CUnkEndMarked();

    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkEndMarkedPointer {
    ~CUnkEndMarkedPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkEndMarked* m_object;
};

// The same without the mark.
class CUnkEndPlain {
public:
    virtual ~CUnkEndPlain();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkEndPointer {
    ~CUnkEndPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    void Empty()
    {
        if (m_object) {
            m_object->Release();
        }
        m_object = 0;
    }

    CUnkEndPlain* m_object;
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject(); // game_object_forward.cpp

    char m_unk0x04[0xc4 - 0x04];
};

// Its destructor does not set the table, so the program's source LIKELY has none and the compiler wrote it.
class __declspec(novtable) CUnkBase0x005294a0 : public CDaviGameObject {
public:
    virtual ~CUnkBase0x005294a0();

    int m_unk0xc4;
    CUnkEndMarkedPointer m_held; // 0xc8
};

// FUNCTION: KNIGHTRIDER 0x005294a0
CUnkBase0x005294a0::~CUnkBase0x005294a0()
{
}

class CDaviGameObjectPhysics {
public:
    virtual ~CDaviGameObjectPhysics(); // deleting_destructors3.cpp

    char m_unk0x04[0xdc - 0xc8];
};

class CDaviGameObjectWithPhysics : public CDaviGameObject {
public:
    CDaviGameObjectPhysics m_physics; // 0xc4
};

// What the start or end deletes: its destructor is in the seventh slot.
class CUnkEndSwitch {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual ~CUnkEndSwitch();
};

class CDaviGameObjectSPOStartEnd : public CDaviGameObjectWithPhysics {
public:
    virtual ~CDaviGameObjectSPOStartEnd();

    char m_unk0xdc[0x100 - 0xdc];
    CUnkEndSwitch* m_switch; // 0x100
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0052b130
CDaviGameObjectSPOStartEnd::~CDaviGameObjectSPOStartEnd()
{
    if (m_switch) {
        delete m_switch;
        m_switch = 0;
    }
}
#pragma auto_inline(on)

class CDaviObjectNoCopy {
public:
    virtual ~CDaviObjectNoCopy(); // deleting_destructors.cpp
};

class CRaceMenuRequesterType {
public:
    void Unk0x0051dd30();

    char m_unk0x00[0x44];
    void* m_object; // 0x44
};

// FUNCTION: KNIGHTRIDER 0x0051dd30
void CRaceMenuRequesterType::Unk0x0051dd30()
{
    if (m_object) {
        m_object = 0;
    }
    reinterpret_cast<CDaviObjectNoCopy*>(this)->CDaviObjectNoCopy::~CDaviObjectNoCopy();
}

class CUnkShadowOwner {
public:
    void Unk0x004b51e0(); // level_node_and_log_methods.cpp
};

class CDaviMenuLevel {
public:
    void Unk0x0049f720();

    char m_unk0x00[0x94];
    CUnkShadowOwner* m_level; // 0x94
};

// FUNCTION: KNIGHTRIDER 0x0049f720
void CDaviMenuLevel::Unk0x0049f720()
{
    if (m_level) {
        m_level->Unk0x004b51e0();
    }
    reinterpret_cast<CDaviObjectNoCopy*>(this)->CDaviObjectNoCopy::~CDaviObjectNoCopy();
}

class CUnkTarget0x004bc0c0 {
public:
    int Unk0x004bc0c0(); // small_forwards.cpp

    int m_unk0x00;
};

class CUnkPhysicsForward {
public:
    int Unk0x004be590();

    char m_unk0x00[0xc4];
    CUnkTarget0x004bc0c0 m_physics; // 0xc4
};

// FUNCTION: KNIGHTRIDER 0x004be590
int CUnkPhysicsForward::Unk0x004be590()
{
    return m_physics.Unk0x004bc0c0();
}

// Four pointers, three of which are dropped before the members go.
class CUnkEndHolder {
public:
    ~CUnkEndHolder();

    int m_unk0x00;
    CUnkEndPointer m_owner;  // 0x04
    CUnkEndPointer m_first;  // 0x08
    CUnkEndPointer m_second; // 0x0c
    CUnkEndPointer m_third;  // 0x10
};

// FUNCTION: KNIGHTRIDER 0x00482f20
CUnkEndHolder::~CUnkEndHolder()
{
    m_first.Empty();
    m_second.Empty();
    m_third.Empty();
}
