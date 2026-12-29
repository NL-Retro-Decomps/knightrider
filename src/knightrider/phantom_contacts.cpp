// The two contact callbacks of CDaviGamePhantomListener (the game's name, from its RTTI); the other names are
// ours.

struct CUnkContactBody {
    char m_unk0x00[0xa4];
    void* m_object; // 0xa4
};

struct CUnkContact {
    char m_unk0x00[0x28];
    CUnkContactBody* m_first; // 0x28
    char m_unk0x2c[0x44 - 0x2c];
    CUnkContactBody* m_second; // 0x44
};

struct CUnkPhantomOwner {
    char m_unk0x00[0xc];
    CUnkContactBody* m_body; // 0x0c
};

class CUnkPhantomHandler {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void Unk0x3c(void* p_object, int p_unk);
    virtual void Unk0x40(void* p_object, int p_unk);

    char m_unk0x04[0xd8 - 4];
    CUnkPhantomOwner* m_owner; // 0xd8
};

class CDaviGamePhantomListener {
public:
    void Unk0x004bac90(int p_unk, const CUnkContact* p_contact);
    void Unk0x004bad00(int p_unk, const CUnkContact* p_contact);

    int m_unk0x00;
    CUnkPhantomHandler* m_handler; // 0x04
};

// FUNCTION: KNIGHTRIDER 0x004bac90
void CDaviGamePhantomListener::Unk0x004bac90(int p_unk, const CUnkContact* p_contact)
{
    CUnkPhantomHandler* handler = m_handler;
    if (!handler) {
        return;
    }
    if (p_contact->m_first && handler->m_owner->m_body != p_contact->m_first) {
        if (p_contact->m_first->m_object) {
            handler->Unk0x3c(p_contact->m_first->m_object, p_unk);
        }
    }
    else if (p_contact->m_second && handler->m_owner->m_body != p_contact->m_second) {
        if (p_contact->m_second->m_object) {
            handler->Unk0x3c(p_contact->m_second->m_object, p_unk);
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x004bad00
void CDaviGamePhantomListener::Unk0x004bad00(int p_unk, const CUnkContact* p_contact)
{
    CUnkPhantomHandler* handler = m_handler;
    if (!handler) {
        return;
    }
    if (p_contact->m_first && handler->m_owner->m_body != p_contact->m_first) {
        if (p_contact->m_first->m_object) {
            handler->Unk0x40(p_contact->m_first->m_object, p_unk);
        }
    }
    else if (p_contact->m_second && handler->m_owner->m_body != p_contact->m_second) {
        if (p_contact->m_second->m_object) {
            handler->Unk0x40(p_contact->m_second->m_object, p_unk);
        }
    }
}
