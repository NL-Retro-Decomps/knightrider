#include "davi_rc_ptr.h"

// A label hands five of its events to its parent. CDaviMenuControlLabel is the game's name (from its
// RTTI); the other names are ours.

class CDaviGameObject;

// The counted base, as in davi_rc.h but with DeleteThis left out of line: this file calls it.
class CDaviRC {
public:
    virtual ~CDaviRC();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }
    void DeleteThis();
    int Refs() const { return m_refs; }

    int m_refs; // 0x04
};

// What the pointers to a game object count, as in menu_window_focus.cpp.
class CDaviRefProxy : public CDaviRC {
public:
    CDaviGameObject* m_object; // 0x08
    CDaviGameObject* GetObject() const { return m_object; }
};

// A pointer to a game object that empties when the object goes.
template <class T>
class CDaviObjectPtr {
public:
    ~CDaviObjectPtr()
    {
        if (m_proxy.Get() && m_proxy->GetObject()) {
            T* object = m_proxy->GetObject();
            if (object->m_proxy && object->m_proxy->Refs() - 1 == 1) {
                object->Delete(1);
            }
        }
    }

    bool IsNull() const { return !m_proxy.Get() || !m_proxy->GetObject(); }
    T* operator->() const { return m_proxy->m_object; }

    CDaviRCPtr<CDaviRefProxy> m_proxy; // 0x00
};

class CDaviGameObject {
public:
    virtual void* Delete(unsigned int p_flags); // the deleting destructor
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual void Unk0x5c();
    virtual bool Unk0x60(int p_a, int p_b, int p_c);
    virtual bool Unk0x64(int p_a, int p_b, int p_c);
    virtual bool Unk0x68(int p_a, int p_b, int p_c);
    virtual bool Unk0x6c(int p_a, int p_b, int p_c);
    virtual bool Unk0x70(int p_a, int p_b, int p_c);

    CDaviRefProxy* m_proxy; // 0x04
};

class CDaviMenuControlLabel {
public:
    CDaviObjectPtr<CDaviGameObject> GetParent() const { return m_parent; }

    bool Unk0x0049b0f0(int p_a, int p_b, int p_c);
    bool Unk0x0049b1c0(int p_a, int p_b, int p_c);
    bool Unk0x0049b290(int p_a, int p_b, int p_c);
    bool Unk0x0049b360(int p_a, int p_b, int p_c);
    bool Unk0x0049b430(int p_a, int p_b, int p_c);

    char m_unk0x00[0xd4];
    CDaviObjectPtr<CDaviGameObject> m_parent; // 0xd4
};

// FUNCTION: KNIGHTRIDER 0x0049b0f0
bool CDaviMenuControlLabel::Unk0x0049b0f0(int p_a, int p_b, int p_c)
{
    if (!GetParent().IsNull()) {
        return GetParent()->Unk0x60(p_a, p_b, p_c);
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x0049b1c0
bool CDaviMenuControlLabel::Unk0x0049b1c0(int p_a, int p_b, int p_c)
{
    if (!GetParent().IsNull()) {
        return GetParent()->Unk0x64(p_a, p_b, p_c);
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x0049b290
bool CDaviMenuControlLabel::Unk0x0049b290(int p_a, int p_b, int p_c)
{
    if (!GetParent().IsNull()) {
        return GetParent()->Unk0x68(p_a, p_b, p_c);
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x0049b360
bool CDaviMenuControlLabel::Unk0x0049b360(int p_a, int p_b, int p_c)
{
    if (!GetParent().IsNull()) {
        return GetParent()->Unk0x6c(p_a, p_b, p_c);
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x0049b430
bool CDaviMenuControlLabel::Unk0x0049b430(int p_a, int p_b, int p_c)
{
    if (!GetParent().IsNull()) {
        return GetParent()->Unk0x70(p_a, p_b, p_c);
    }
    return false;
}
