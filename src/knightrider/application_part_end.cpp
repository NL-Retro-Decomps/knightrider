// The end of the display of the frame rate, which is a part of the application (rate_display.cpp). All names are ours.

// Counted in the engine's own way: it goes when the last pointer goes.
class CUnkPlain {
public:
    virtual ~CUnkPlain();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: lets go of it
};

class CUnkStopped {
public:
    void Unk0x0058ff70(); // leaf_methods_three.cpp
};

class CUnkScreenObject : public CUnkPlain {
public:
    CUnkStopped* m_stopped; // 0x08
};

struct CUnkScreenPointer {
    ~CUnkScreenPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }
    void Clear()
    {
        if (m_object) {
            m_object->Release();
        }
        m_object = 0;
    }

    CUnkScreenObject* m_object;
};

struct CUnkPlainPointer {
    ~CUnkPlainPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }
    // The same release, but as a call.
    void Clear()
    {
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
        m_object = 0;
    }

    CUnkPlain* m_object;
};

class CUnk0x00517f80 {
public:
    void Unk0x00517f80(CUnkPlain* p_value); // leaf_methods_assignments.cpp: takes another object

    ~CUnk0x00517f80()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkPlain* m_object;
};

class CUnkApplicationPart {
public:
    ~CUnkApplicationPart();

    char m_unk0x00[0x90];
    CUnkScreenPointer m_quads[3];  // 0x90
    CUnkPlainPointer m_digits[11];  // 0x9c
    CUnk0x00517f80 m_alpha;          // 0xc8
    CUnk0x00517f80 m_colouring;         // 0xcc
    CUnk0x00517f80 m_depth;          // 0xd0
    char m_unk0xd4[0x1c4 - 0xd4];
    void* m_memory; // 0x1c4
    char m_unk0x1c8[0x1f0 - 0x1c8];
};

// FUNCTION: KNIGHTRIDER 0x0047fe90
CUnkApplicationPart::~CUnkApplicationPart()
{
    if (m_memory) {
        operator delete(m_memory);
    }
    int i;
    for (i = 0; i < 3; i++) {
        if (m_quads[i].m_object) {
            m_quads[i].m_object->m_stopped->Unk0x0058ff70();
        }
        m_quads[i].Clear();
    }
    for (i = 0; i < 11; i++) {
        m_digits[i].Clear();
    }
    m_alpha.Unk0x00517f80(0);
    m_colouring.Unk0x00517f80(0);
    m_depth.Unk0x00517f80(0);
}
