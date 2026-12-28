#ifndef DAVI_RC_H
#define DAVI_RC_H

// The class names are the game's (from its RTTI). Members and functions are ours.

// The classes below CDaviRC are those of the RTTI. That CDaviObject has an empty destructor is ours: without
// it, or without these classes, the compiler puts one destructor more in place than the original does.
class CDaviObject {
public:
    ~CDaviObject() {}
};

// VTABLE: KNIGHTRIDER 0x0060e610
class CDaviObjectVirtual : public CDaviObject {
public:
    // FUNCTION: KNIGHTRIDER 0x00419d50
    virtual ~CDaviObjectVirtual() {} // vtable+0x00
};

// SYNTHETIC: KNIGHTRIDER 0x005166b0
// CDaviObjectVirtual::`scalar deleting destructor'

class CDaviObjectVirtualNoCopy : public CDaviObjectVirtual {
};

// An object that counts the pointers to it.
// VTABLE: KNIGHTRIDER 0x0060e608
class CDaviRC : public CDaviObjectVirtualNoCopy {
public:
    // FUNCTION: KNIGHTRIDER 0x00422330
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
