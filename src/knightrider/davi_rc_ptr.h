#ifndef DAVI_RC_PTR_H
#define DAVI_RC_PTR_H

// A counted pointer to a CDaviRC. The class name is the game's (from the names of its templates).
template <class T>
class CDaviRCPtr {
public:
    CDaviRCPtr() : m_object(0) {}
    CDaviRCPtr(T* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    CDaviRCPtr(const CDaviRCPtr<T>& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CDaviRCPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    void operator=(T* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }

    void operator=(const CDaviRCPtr<T>& p_other)
    {
        if (p_other.m_object) {
            p_other.m_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_other.m_object;
    }

    // name guessed: drop the pointer without releasing it
    void Clear() { m_object = 0; }

    bool operator!=(const T* p_other) const { return m_object != p_other; }
    T* operator->() const { return m_object; }
    T* Get() const { return m_object; }

private:
    T* m_object; // 0x00
};

#endif
