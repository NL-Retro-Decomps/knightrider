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
#ifdef DAVI_RC_PUTS_BASE_CONSTRUCTOR_IN_PLACE
    __forceinline CDaviObjectVirtual() {} // in a large function the compiler otherwise calls it
#endif
    // FUNCTION: KNIGHTRIDER 0x00419d50
    virtual ~CDaviObjectVirtual() {} // vtable+0x00
};

// SYNTHETIC: KNIGHTRIDER 0x005166b0
// CDaviObjectVirtual::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x0060e650
class CDaviObjectVirtualNoCopy : public CDaviObjectVirtual {
#ifdef DAVI_RC_CALLS_BASE_CONSTRUCTOR
public:
    CDaviObjectVirtualNoCopy(); // some files of the original call it (camera_collecting.cpp, ni_application_start.cpp)
#endif
};

// An object that counts the pointers to it.
// VTABLE: KNIGHTRIDER 0x0060e608
class CDaviRC : public CDaviObjectVirtualNoCopy {
public:
    // FUNCTION: KNIGHTRIDER 0x00422330
    CDaviRC() : m_refs(0) {}

    void AddRef() { m_refs++; }
#ifdef DAVI_RC_CALLS_RELEASE
    void Release(); // some files of the original call this one too
#else
    void Release()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }
#endif
#ifdef DAVI_RC_CALLS_DELETE_THIS
    void DeleteThis(); // some files of the original call it, not put it in place
#else
    void DeleteThis()
    {
        m_refs = -1;
        delete this;
    }
#endif
    int Refs() const { return m_refs; }

protected:
    int m_refs; // 0x04
};

#endif
