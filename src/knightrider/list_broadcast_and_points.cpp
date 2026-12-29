// Passes a message on to a list, The names are ours.


#pragma auto_inline(off)

class CUnk0x0043fcc0 {
public:
    void* Unk0x0043fcc0();
};

class CUnkListener {
public:
    virtual void V0();
    virtual void V1();
    virtual void Unk0x08(void* p_message);
};

struct CUnkListeners {
    CUnkListener*& operator[](int p_index) { return m_items[p_index]; }

    CUnkListener** m_items;
    int m_count;
};

class CUnkBroadcaster : public CUnk0x0043fcc0 {
public:
    void Unk0x0043fb00(void* p_message);

    CUnkListeners* List() { return static_cast<CUnkListeners*>(Unk0x0043fcc0()); }
};

// FUNCTION: KNIGHTRIDER 0x0043fb00
void CUnkBroadcaster::Unk0x0043fb00(void* p_message)
{
    for (int i = 0; i < List()->m_count; i++) {
        (*List())[i]->Unk0x08(p_message);
    }
}
