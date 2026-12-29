// The one object of CListenerObject. The class names are the game's (from its RTTI).

class IVP_Listener_Object {
public:
    virtual ~IVP_Listener_Object();
};

// VTABLE: KNIGHTRIDER 0x006135cc
class CListenerObject : public IVP_Listener_Object {
public:
    CListenerObject();
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004cbb00
CListenerObject::CListenerObject()
{
}

// GLOBAL: KNIGHTRIDER 0x0065b52c
// g_listenerObject
CListenerObject g_listenerObject; // name guessed
#pragma auto_inline(on)
