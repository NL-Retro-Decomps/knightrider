// The constructor of the base of game objects. CDaviGameObject and CDaviObjectWithRefProp are the game's names
// (from its RTTI); the member names are ours. It is apart from the files that call it so that they keep calling it.

#include "davi_array.h"
#include "davi_string.h"

class CDaviObjectWithRefProp {
public:
    CDaviObjectWithRefProp();
    virtual ~CDaviObjectWithRefProp();

    int m_unk0x04;
};

// What the type of an object counts, as far as used here.
struct CUnkTypeCount {
    char m_unk0x00[0xc];
    int m_objects; // 0x0c
};

class CDaviGameObject;

// Three words of which only the first, the object itself, is set here.
struct CUnkOwnerLink {
    CUnkOwnerLink(CDaviGameObject* p_owner) : m_owner(p_owner) {}

    CDaviGameObject* m_owner;
    int m_unk0x04;
    int m_unk0x08;
};

// VTABLE: KNIGHTRIDER 0x00612df8
class CDaviGameObject : public CDaviObjectWithRefProp {
public:
    CDaviGameObject(void* p_name, void* p_type);
    virtual ~CDaviGameObject();

    bool m_unk0x08;
    DaviArray<void*> m_unk0x0c[3];
    DaviArray<void*> m_unk0x30;
    int m_unk0x3c;
    int m_unk0x40;
    int m_unk0x44;
    CUnkOwnerLink m_unk0x48;
    CUnkOwnerLink m_unk0x54;
    CUnkOwnerLink m_unk0x60;
    CUnkTypeCount* m_type; // 0x6c
    DaviString m_name;     // 0x70
    bool m_unk0x74;
    int m_unk0x78;
    int m_unk0x7c;
    int m_unk0x80;
    int m_unk0x84;
    int m_unk0x88;
    int m_unk0x8c;
    int m_unk0x90;
    bool m_unk0x94;
    int m_unk0x98;
    int m_unk0x9c;
    int m_unk0xa0;
    bool m_unk0xa4;
    int m_unk0xa8;
    bool m_unk0xac;
    int m_unk0xb0;
    bool m_unk0xb4[2];
    int m_unk0xb8[2];
    bool m_unk0xc0;
    bool m_unk0xc1;
};

// FUNCTION: KNIGHTRIDER 0x004b6ee0
CDaviGameObject::CDaviGameObject(void* p_name, void* p_type)
    : m_unk0x08(false), m_unk0x3c(2), m_unk0x40(0), m_unk0x44(0), m_unk0x48(this), m_unk0x54(this), m_unk0x60(this),
      m_type(static_cast<CUnkTypeCount*>(p_type)), m_name(*static_cast<const DaviString*>(p_name)), m_unk0x74(true),
      m_unk0x78(0), m_unk0x7c(0), m_unk0x80(0), m_unk0x84(0), m_unk0x88(0), m_unk0x8c(0), m_unk0x90(0),
      m_unk0x94(false), m_unk0x98(0), m_unk0x9c(0), m_unk0xa0(0), m_unk0xa4(true), m_unk0xa8(-1), m_unk0xac(true),
      m_unk0xb0(0), m_unk0xc0(false), m_unk0xc1(false)
{
    m_type->m_objects++;
    for (int i = 0; i < 2; i++) {
        m_unk0xb4[i] = true;
        m_unk0xb8[i] = -1;
    }
}
