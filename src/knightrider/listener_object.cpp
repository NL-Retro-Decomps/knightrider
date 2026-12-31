// The one object of CListenerObject. The class names are the game's (from its RTTI).

class IVP_Listener_Object {
public:
    virtual ~IVP_Listener_Object();
};

class CUnkPhysicalObject { // name guessed
public:
    void Unk0x004cd160(char p_unk);

    char m_unk0x00[0x2c];
    char m_unk0x2c;
};

struct CUnkListenerMiddle { // name guessed
    char m_unk0x00[0xa4];
    CUnkPhysicalObject* m_unk0xa4;
};

struct CUnkListenerArgument { // name guessed
    char m_unk0x00[4];
    CUnkListenerMiddle* m_unk0x04;
};

// VTABLE: KNIGHTRIDER 0x006135cc
class CListenerObject : public IVP_Listener_Object {
public:
    CListenerObject();

    virtual void Unk0x004cbb80(CUnkListenerArgument* p_unk); // name guessed
    virtual void Unk0x004cbb60(CUnkListenerArgument* p_unk); // name guessed
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004cbb00
CListenerObject::CListenerObject()
{
}

// FUNCTION: KNIGHTRIDER 0x004cbb60
void CListenerObject::Unk0x004cbb60(CUnkListenerArgument* p_unk) // name guessed
{
    CUnkPhysicalObject* object = p_unk->m_unk0x04->m_unk0xa4;
    if (object) {
        object->Unk0x004cd160(0);
    }
}

// FUNCTION: KNIGHTRIDER 0x004cbb80
void CListenerObject::Unk0x004cbb80(CUnkListenerArgument* p_unk) // name guessed
{
    CUnkPhysicalObject* object = p_unk->m_unk0x04->m_unk0xa4;
    if (object) {
        object->Unk0x004cd160(1);
    }
}

class CUnkHandlers {
public:
    void Unk0x004cc750(int p_index); // tiny_calls2.cpp
};

// FUNCTION: KNIGHTRIDER 0x004cd160
void CUnkPhysicalObject::Unk0x004cd160(char p_unk)
{
    m_unk0x2c = p_unk;
    reinterpret_cast<CUnkHandlers*>(this)->Unk0x004cc750(0);
}

// GLOBAL: KNIGHTRIDER 0x0065b52c
// g_listenerObject
CListenerObject g_listenerObject; // name guessed
#pragma auto_inline(on)
