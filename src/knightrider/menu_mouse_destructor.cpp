// The destructor of the menu's mouse. CDaviMenuMouse, CDaviMenuNode and CDaviGameObject are the program's names;
// the member names are ours.

#include "davi_array.h"
#include "davi_string.h"

// Counted like CDaviRC, with the count marked before the object goes.
class CDaviRC {
public:
    virtual ~CDaviRC();

    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs; // 0x04
};

// Counted, and it does not mark its count when it goes.
class CUnkShown {
public:
    virtual ~CUnkShown();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

template <class T>
class CDaviRCPtr {
public:
    ~CDaviRCPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    T* m_object; // 0x00
};

class CFixedProperty;

template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr();

    CFixedProperty* m_object; // 0x00
};

class CDaviGameObject {
public:
    CDaviGameObject();
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc0];
};

class CDaviMenuNode : public CDaviGameObject {
public:
    virtual ~CDaviMenuNode() {}

    CDaviRCPtr<CDaviRC> m_unk0xc4; // 0xc4
};

// VTABLE: KNIGHTRIDER 0x00612370
class CDaviMenuMouse : public CDaviMenuNode {
public:
    CDaviMenuMouse();
    virtual ~CDaviMenuMouse() {}

    int m_unk0xc8[2];
    DaviArray<CDaviRCPtr<CFixedProperty> > m_unk0xd0; // 0xd0
    DaviString m_unk0xdc;                             // 0xdc
    CDaviRCPtr<CUnkShown> m_unk0xe0;                  // 0xe0
    int m_unk0xe4[3];
    CDaviRCPtr<CUnkShown> m_unk0xf0; // 0xf0
    CDaviRCPtr<CUnkShown> m_unk0xf4; // 0xf4
};

// SYNTHETIC: KNIGHTRIDER 0x004a0420
// CDaviMenuMouse::`scalar deleting destructor'

CDaviMenuMouse::CDaviMenuMouse()
{
}
