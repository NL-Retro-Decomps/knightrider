// Deleting destructors of classes without a base, whose destructor is put in place. The class names are the
// game's (from its RTTI). The constructors have no address: they are only here so that the compiler writes
// the virtual table.

// VTABLE: KNIGHTRIDER 0x00613690
class IVP_Listener_Collision {
public:
    IVP_Listener_Collision();
    virtual ~IVP_Listener_Collision() { }
};

IVP_Listener_Collision::IVP_Listener_Collision()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004cd3f0
// IVP_Listener_Collision::`scalar deleting destructor'
