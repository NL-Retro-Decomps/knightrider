// The menu's mouse lets go of what it holds. The names are ours, except the class names the program holds.

#include "davi_array.h"
#include "davi_rc.h"

// As in davi_rc_ptr.h; the original calls the destructor here.
template <class T>
class CDaviRCPtr {
public:
    ~CDaviRCPtr();

    T* m_object;
};

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp
};

struct CUnkEngineObject;

// The counted picture of cast_getters.cpp.
class CUnkEnginePointer {
public:
    CUnkEnginePointer(const CUnkEnginePointer& p_other);

    CUnkEngineObject* m_object; // 0x00
};

class CUnkPictureHolder {
public:
    void Unk0x00493920(CUnkEnginePointer p_picture); // cast_getters.cpp
};

class CUnk0x004a6b10 {
public:
    int Unk0x004a6b10(); // trivial_methods.cpp: gives the object a counted pointer holds
};

class CLeaf0x004a0650 {
public:
    CDaviRCPtr<CDaviRC> Unk0x004a0650() const; // leaf_getters_100b.cpp
};

class CUnkRows0x00485bf0 {
public:
    void Unk0x00485bf0(); // row_clearers.cpp

    int m_unk0x00;
    int m_unk0x04;
    struct CUnkMouseItem** m_items; // 0x08
    int m_count;                    // 0x0c
    int m_capacity;                 // 0x10
};

// Counted, and it does not mark its count when it goes.
class CUnkShown {
public:
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    virtual ~CUnkShown();

    int m_refs; // 0x04
};

struct CUnkShownPointer {
    void Empty()
    {
        if (m_object) {
            m_object->Release();
        }
        m_object = 0;
    }

    CUnkShown* m_object; // 0x00
};

struct CUnkMouseItemBody {
    char m_unk0x00[0x17c];
    CUnkShownPointer m_shown; // 0x17c
};

struct CUnkMouseItem {
    char m_unk0x00[8];
    CUnkMouseItemBody* m_body; // 0x08
};

class CDaviGameObject {
public:
    void Unk0x004b7330(); // davi_menu_node.cpp
};

class CDaviMenuMouse : public CDaviGameObject {
public:
    void Unk0x004a0530();

    char m_unk0x00[0xc4];
    CDaviRC* m_unk0xc4;        // 0xc4
    CUnkRows0x00485bf0 m_rows; // 0xc8
    char m_unk0xdc[4];
    CUnkOwnCounted* m_unk0xe0; // 0xe0
    char m_unk0xe4[0x0c];
    CUnkOwnCounted* m_unk0xf0; // 0xf0
    CUnkOwnCounted* m_unk0xf4; // 0xf4
};

// Does not match yet: the original builds the picture argument with a copy it shares with another class.
// FUNCTION: KNIGHTRIDER 0x004a0530
void CDaviMenuMouse::Unk0x004a0530()
{
    if (m_unk0xe0) {
        m_unk0xe0->Unk0x00403d90();
        m_unk0xe0 = 0;
    }
    if (m_unk0xe0) {
        reinterpret_cast<CUnkPictureHolder*>(
            reinterpret_cast<CUnk0x004a6b10*>(&reinterpret_cast<CLeaf0x004a0650*>(this)->Unk0x004a0650())
                ->Unk0x004a6b10())
            ->Unk0x00493920(*reinterpret_cast<CUnkEnginePointer*>(&m_unk0xe0));
    }
    if (m_unk0xf0) {
        m_unk0xf0->Unk0x00403d90();
    }
    m_unk0xf0 = 0;
    if (m_unk0xf4) {
        m_unk0xf4->Unk0x00403d90();
    }
    m_unk0xf4 = 0;
    for (int i = 0; i < m_rows.m_count; i++) {
        m_rows.m_items[i]->m_body->m_shown.Empty();
    }
    m_rows.Unk0x00485bf0();
    if (m_unk0xc4) {
        m_unk0xc4->Release();
    }
    m_unk0xc4 = 0;
    Unk0x004b7330();
}
