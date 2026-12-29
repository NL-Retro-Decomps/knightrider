// A copy of CDaviGameObjectPhantom with its destructor written in the class, so that the
// compiler puts the destructor in the deleting destructor (0x4bb0d0). The out-of-line copy
// of the destructor is in held_member_destructors.cpp (0x4bb160).

#include "game_object_phantom_deleting.h"

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc0];
};

class CUnkPhantomPhysicsShape {
public:
    virtual ~CUnkPhantomPhysicsShape();
};

class CUnkPhantomPhysicsBody {
public:
    virtual void Unk0x00();
    virtual ~CUnkPhantomPhysicsBody();

    char m_unk0x04[0x2c];
    int m_unk0x30;
};

class CDaviGameObjectPhysics {
public:
    virtual ~CDaviGameObjectPhysics()
    {
        if (m_shape) {
            delete m_shape;
            m_shape = 0;
        }
        m_body->m_unk0x30 = 0;
        delete m_body;
    }

    int m_unk0x04;
    int m_unk0x08;
    CUnkPhantomPhysicsShape* m_shape; // 0x0c
    int m_unk0x10;
    CUnkPhantomPhysicsBody* m_body; // 0x14
};

struct CUnkPhantomLink {
    int m_unk0x00;
    int m_unk0x04;
};

struct CUnkPhantomData {
    int m_unk0x00;
};

class CDaviGameObjectPhantom : public CDaviGameObject {
public:
    CDaviGameObjectPhantom();
    virtual ~CDaviGameObjectPhantom()
    {
        m_unk0xdc->m_unk0x04 = 0;
        if (m_unk0xe4) {
            delete m_unk0xe4;
        }
    }

    CDaviGameObjectPhysics m_physics; // 0xc4
    CUnkPhantomLink* m_unk0xdc;
    int m_unk0xe0;
    CUnkPhantomData* m_unk0xe4;
};

// Only here so that the compiler writes the table and the deleting destructor.
CDaviGameObjectPhantom::CDaviGameObjectPhantom()
{
}

