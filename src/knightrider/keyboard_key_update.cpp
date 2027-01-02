// The keyboard gives each mapped key its value and gathers the ones that changed. The names are ours, except
// CDaviRC.

#include "davi_array.h"
#include "davi_rc.h"

// As in davi_rc_ptr.h, but the copy is always put in place.
template <class T>
class CDaviRCPtr {
public:
    __forceinline CDaviRCPtr(const CDaviRCPtr<T>& p_other) : m_object(p_other.m_object)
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

    T* Get() const { return m_object; }

    T* m_object;
};

class CFixedProperty : public CDaviRC {
};

typedef CDaviRCPtr<CFixedProperty> CUnkKeyPointer;

class CUnkNumberedA {
public:
    float Unk0x004c7780(float p_value); // leaf_methods_three.cpp
};

class CUnkWindowState {
public:
    int Unk0x004c7630() const; // tiny_methods.cpp
    int Unk0x004c7660() const;
};

// One mapped key, of the table of small_tables.cpp.
struct CUnkSetting16 {
    unsigned char m_code; // 0x00
    char m_unk0x01[0x0c - 1];
    CUnkKeyPointer m_item; // 0x0c
};

class CUnkKeyTable {
public:
    static CUnkSetting16 s_keys[106]; // keyboard_keys.cpp
};

// The growth is written here as the original has it in place.
template <>
inline int DaviArray<CUnkKeyPointer>::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (m_count > extra ? m_count : extra);
    if (capacity > 0x1fffffff) {
        capacity = 0x1fffffff;
    }
    return capacity;
}

class CDaviKeyboardDevice {
public:
    void Unk0x004c8920();

    char m_unk0x00[0x3c];
    DaviArray<CUnkKeyPointer> m_changed; // 0x3c
    char m_unk0x48[0x80 - 0x48];
    int m_count;                  // 0x80
    unsigned char m_state[0x100]; // 0x84
    bool m_shift;                 // 0x184
};

// Does not match yet: the original keeps the device in another register.
// FUNCTION: KNIGHTRIDER 0x004c8920
void CDaviKeyboardDevice::Unk0x004c8920()
{
    for (int i = 0; i < m_count; i++) {
        float value = 1.0f;
        CUnkSetting16& key = CUnkKeyTable::s_keys[i];
        if (!(m_state[key.m_code] & 0x80)) {
            value = 0.0f;
        }
        reinterpret_cast<CUnkNumberedA*>(key.m_item.Get())->Unk0x004c7780(value);
        if (static_cast<char>(reinterpret_cast<CUnkWindowState*>(key.m_item.Get())->Unk0x004c7630())
            || static_cast<char>(reinterpret_cast<CUnkWindowState*>(key.m_item.Get())->Unk0x004c7660())) {
            m_changed.Add(key.m_item);
        }
    }
    m_shift = (m_state[0x2a] & 0x80) || (m_state[0x36] & 0x80);
}
