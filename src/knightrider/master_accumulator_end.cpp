// The destructor of MasterPropertyAccumulator. The class name is the game's (from its RTTI); the other names are
// ours.

class CUnkAccumulatorShared {
public:
    virtual ~CUnkAccumulatorShared();

    __forceinline void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkAccumulatorPointer {
    ~CUnkAccumulatorPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkAccumulatorShared* m_object;
};

// The base, whose destructor is put in place.
// VTABLE: KNIGHTRIDER 0x0061bca0
class CUnkAccumulatorBase {
public:
    virtual ~CUnkAccumulatorBase() { Unk0x0058be30(); }

    void Unk0x0058be30();

    char m_unk0x04[0x8];
};

// VTABLE: KNIGHTRIDER 0x0061bc64
class MasterPropertyAccumulator : public CUnkAccumulatorBase {
public:
    virtual ~MasterPropertyAccumulator();

    CUnkAccumulatorPointer m_shared; // 0x0c
};

#pragma auto_inline(off)

// FUNCTION: KNIGHTRIDER 0x0060a110
MasterPropertyAccumulator::~MasterPropertyAccumulator()
{
}

#pragma auto_inline(on)

// SYNTHETIC: KNIGHTRIDER 0x0060a0f0
// MasterPropertyAccumulator::`scalar deleting destructor'
