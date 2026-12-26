#ifndef DAVI_RC_H
#define DAVI_RC_H

// The class names are the game's (from its RTTI). Members and functions are ours.

// VTABLE: KNIGHTRIDER 0x0060e610
class CDaviObjectVirtual {
public:
    virtual ~CDaviObjectVirtual() {} // vtable+0x00
};

// SYNTHETIC: KNIGHTRIDER 0x005166b0
// CDaviObjectVirtual::`scalar deleting destructor'

// An object that counts the pointers to it.
// VTABLE: KNIGHTRIDER 0x0060e608
class CDaviRC : public CDaviObjectVirtual {
public:
    CDaviRC() : m_refs(0) {}

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }
    void DeleteThis()
    {
        m_refs = -1;
        delete this;
    }
    int Refs() const { return m_refs; }

protected:
    int m_refs; // 0x04
};

#endif
