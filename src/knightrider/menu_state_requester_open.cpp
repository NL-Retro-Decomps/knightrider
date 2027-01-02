// Opening the requester of a menu state. All names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CDaviGameState : public CDaviRC {};

// The pointer to a state, its copy being a call in the original (game_state_tree.cpp).
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);
    ~CDaviRCPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }
    CDaviGameState* Get() const { return m_object; }

    CDaviGameState* m_object; // 0x00
};

struct CUnkNamed0x0051c700;
class CRaceMenuRequester;

class CUnk0x0051c700 {
public:
    CUnkNamed0x0051c700* Unk0x0051c700(int p_key); // leaf_methods_searches.cpp
};

class CUnkCarPick {
public:
    void Unk0x0051de70(); // leaf_methods_three.cpp
};

class CUnkRequesterOpener {
public:
    CRaceMenuRequester* Unk0x0051c8c0(void* p_unk); // cast_getters.cpp
};

struct CUnkStateLink {
    char m_unk0x00[0x04];
    CDaviRCPtr<CDaviGameState> m_state; // 0x04
};

struct CUnkStateOwner {
    char m_unk0x00[0x28];
    CUnk0x0051c700* m_named; // 0x28
};

struct CUnkStateOuter {
    char m_unk0x00[0x28];
    CUnkStateLink* m_link; // 0x28
};

struct CUnkStateManager {
    char m_unk0x00[0x28];
    CUnkStateOwner* m_owner; // 0x28
    void* m_unk0x2c;         // 0x2c
};

struct CUnkStateMiddle {
    char m_unk0x00[0x28];
    CUnk0x0051c700* m_named; // 0x28
    CDaviGameState* m_state; // 0x2c
};

struct CUnkStateTop {
    char m_unk0x00[0x28];
    CUnkStateMiddle* m_middle; // 0x28
    CDaviRC* m_parent;         // 0x2c
};

class CUnkOpenedWindow {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void Attach(void* p_parent); // 0xa4

    char m_unk0x04[0x44 - 0x04];
};

struct CUnkNamedState {
    char m_unk0x00[0x44];
    CUnkOpenedWindow* m_window; // 0x44
};

struct CUnkOpenPlace {
    float X() const { return x; }
    float Y() const { return y; }

    float x;
    float y;
    int z;
};

struct CUnkOpenInfo {
    CUnkOpenPlace m_place;          // 0x00
    CDaviGameState* m_state;        // 0x0c
    class CRaceMenuStateRequester* m_from; // 0x10
};

class CRaceMenuStateRequester {
public:
    void Unk0x0051d310(const CUnkOpenPlace& p_place);

    char m_unk0x00[0x28];
    CUnkStateTop* m_top;        // 0x28
    CUnkOpenedWindow* m_window; // 0x2c
    int m_key;                  // 0x30
};

// FUNCTION: KNIGHTRIDER 0x0051d310
void CRaceMenuStateRequester::Unk0x0051d310(const CUnkOpenPlace& p_place)
{
    CUnk0x0051c700* row = m_top->m_middle->m_named;
    CUnkNamedState* named =
        reinterpret_cast<CUnkNamedState*>(row->Unk0x0051c700(m_key));
    m_window = named->m_window;
    if (!m_window) {
        reinterpret_cast<CUnkCarPick*>(named)->Unk0x0051de70();
        CUnkOpenInfo info;
        {
            CDaviRCPtr<CDaviGameState> state(
                reinterpret_cast<CUnkStateLink*>(m_top->m_middle->m_named)->m_state);
            info.m_from = this;
            info.m_place.x = p_place.X();
            info.m_place.y = p_place.Y();
            info.m_place.z = p_place.z;
            info.m_state = state.Get();
        }
        m_window = reinterpret_cast<CUnkOpenedWindow*>(
            reinterpret_cast<CUnkRequesterOpener*>(named)->Unk0x0051c8c0(&info));
    }
    m_window->Attach(m_top->m_parent);
}
