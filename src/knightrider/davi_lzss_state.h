#ifndef DAVI_LZSS_STATE_H
#define DAVI_LZSS_STATE_H

// The class names are the game's (from its RTTI, data/classes.tsv); members and function
// names are ours. The NiTArray append at 0x00569670 is still a STUB: its body is not
// matched yet.

class CDaviObjectNoCopy {
public:
    ~CDaviObjectNoCopy() {} // name guessed: not virtual here, so the deleting destructor neither calls it nor stores its table
};

// name guessed: a counted NiTArray-like row; 0x00569670 appends an item to it.
class CUnkLZSSArray {
public:
    virtual ~CUnkLZSSArray();
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }
    void Unk0x00569670(void* p_item); // name guessed

    int m_refs; // 0x04
};

// SYNTHETIC: KNIGHTRIDER 0x0060a890
// CDaviLZSSState::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x0061bcdc
class CDaviLZSSState : public CDaviObjectNoCopy {
public:
    CDaviLZSSState();
    // FUNCTION: KNIGHTRIDER 0x0060a900
    virtual ~CDaviLZSSState()
    {
        m_unk0x2c->Unk0x00569670(m_unk0x08);
        m_unk0x30->Unk0x00569670(m_unk0x1c);
        if (m_unk0x30) {
            m_unk0x30->Release();
        }
        if (m_unk0x2c) {
            m_unk0x2c->Release();
        }
    }

    char m_unk0x04[0x08 - 0x04];
    void* m_unk0x08;
    char m_unk0x0c[0x1c - 0x0c];
    void* m_unk0x1c;
    char m_unk0x20[0x2c - 0x20];
    CUnkLZSSArray* m_unk0x2c;
    CUnkLZSSArray* m_unk0x30;
};

#endif
