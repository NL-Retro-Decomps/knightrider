// The listener to the objects of the physics engine. The class name is the program's (from its RTTI), the names of its
// functions are ours.

struct CUnkListenerArgument;

// VTABLE: KNIGHTRIDER 0x006135e4
class IVP_Listener_Object {
public:
    virtual void Unk0x00(CUnkListenerArgument* p_unk) = 0;
    virtual void Unk0x04(CUnkListenerArgument* p_unk) = 0;
    virtual void Unk0x08(CUnkListenerArgument* p_unk) = 0;
    virtual void Unk0x0c(CUnkListenerArgument* p_unk) = 0;
    virtual ~IVP_Listener_Object();
};

// The deleting destructor has it put in place.
// FUNCTION: KNIGHTRIDER 0x004cbb30
IVP_Listener_Object::~IVP_Listener_Object()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004cbb40
// IVP_Listener_Object::`scalar deleting destructor'
