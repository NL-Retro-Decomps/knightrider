#ifndef NI_TEXTURING_PROPERTY_H
#define NI_TEXTURING_PROPERTY_H

class CUnkNiObject { // name guessed
public:
    virtual ~CUnkNiObject();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// NetImmerse's smart pointer; only what the program shows of it.
class CUnkNiPointer { // name guessed
public:
    CUnkNiPointer(CUnkNiObject* p_object) : m_object(p_object) {}
    ~CUnkNiPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    void operator=(CUnkNiObject* p_object)
    {
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }

    CUnkNiObject* m_object;
};

// VTABLE: KNIGHTRIDER 0x0060e550
class NiTexturingProperty {
public:
    NiTexturingProperty();
    virtual ~NiTexturingProperty() {}

    CUnkNiPointer m_unk0x04; // name guessed
    int m_unk0x08;           // 0x08
    int m_unk0x0c;           // 0x0c
    int m_unk0x10;           // 0x10
    short m_unk0x14;         // 0x14
    short m_unk0x16;         // 0x16
};

// SYNTHETIC: KNIGHTRIDER 0x00403e60
// NiTexturingProperty::`scalar deleting destructor'

#endif
