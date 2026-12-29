// The destructor of the voice manager, which keeps three rows in DaviMemory. The class name is the game's (from
// its RTTI); the row and member names are ours.

#include "davi_memory.h"

#pragma auto_inline(off)

// A row in DaviMemory. It is cleared twice on the way out: by itself and by its base.
template <class T>
struct CUnkVoiceRowBase {
    ~CUnkVoiceRowBase() { Clear(); }

    static void Destroy(T* p_first, T* p_last)
    {
        for (; p_first != p_last; p_first++) {
            p_first->~T();
        }
    }

    static void FreeItems(T* p_items, int p_capacity)
    {
        DaviMemory::Get()->Free(p_items, p_capacity * sizeof(T));
    }

    void Clear()
    {
        Destroy(m_items, m_items + m_count);
        FreeItems(m_items, m_capacity);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    T* m_items;      // 0x00
    int m_count;     // 0x04
    int m_capacity;  // 0x08
};

template <class T>
struct CUnkVoiceRow : public CUnkVoiceRowBase<T> {
    ~CUnkVoiceRow() { Clear(); }
};

class CVoiceManager {
public:
    virtual ~CVoiceManager();

    CUnkVoiceRow<void*> m_unk0x04;
    CUnkVoiceRow<void*> m_unk0x10;
    CUnkVoiceRow<void*> m_unk0x1c;
};

// FUNCTION: KNIGHTRIDER 0x004d7470
CVoiceManager::~CVoiceManager()
{
}

// SYNTHETIC: KNIGHTRIDER 0x004d7450
// CVoiceManager::`scalar deleting destructor'
