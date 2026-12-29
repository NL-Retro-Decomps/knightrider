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

// DaviMem::CAllocator is the game's name; the namespace is how its RTTI writes it.
namespace DaviMem {

// VTABLE: KNIGHTRIDER 0x00613c0c
class CAllocator {
public:
    CAllocator(unsigned char p_unk);
    virtual ~CAllocator() { }

    unsigned char m_unk0x04;
};

// FUNCTION: KNIGHTRIDER 0x004e15c0
CAllocator::CAllocator(unsigned char p_unk) : m_unk0x04(p_unk)
{
}

// SYNTHETIC: KNIGHTRIDER 0x004e15e0
// DaviMem::CAllocator::`scalar deleting destructor'

} // namespace DaviMem
