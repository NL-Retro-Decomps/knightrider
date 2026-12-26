#ifndef DAVI_ARRAY_H
#define DAVI_ARRAY_H

template <class T>
inline void DestroyItem(T* p_item)
{
    p_item->~T();
}

template <class T>
inline void DestroyItems(T* p_from, T* p_end)
{
    for (; p_from != p_end; p_from++) {
        DestroyItem(p_from);
    }
}

// A growing row of values. The names are ours.
template <class T>
class DaviArray {
public:
    DaviArray() : m_items(0), m_count(0), m_capacity(0) {}
    ~DaviArray() { Clear(true); }

    void Clear(bool p_free);
    void Remove(int p_index, int p_count);

    T& operator[](int p_index) { return m_items[p_index]; }
    const T& operator[](int p_index) const { return m_items[p_index]; }
    int Count() const { return m_count; }

private:
    T* m_items;     // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

template <class T>
void DaviArray<T>::Clear(bool p_free)
{
    DestroyItems(m_items, m_items + m_count);
    if (p_free) {
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }
    else {
        m_count = 0;
    }
}

template <class T>
void DaviArray<T>::Remove(int p_index, int p_count)
{
    if (p_count) {
        T* to = m_items + p_index;
        T* end = m_items + m_count;
        for (T* from = m_items + p_index + p_count; from != end; from++) {
            *to = *from;
            to++;
        }
        DestroyItems(m_items + m_count - p_count, end);
        m_count -= p_count;
    }
}

#endif
