#ifndef DAVI_ARRAY_H
#define DAVI_ARRAY_H

inline void* operator new(unsigned int, void* p_where)
{
    return p_where;
}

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

    // Not written yet (0x4ddb50 is one).
    void Insert(T* p_where, int p_count, const T& p_item);
    void Add(const T& p_item)
    {
        MakeRoom(1);
        new (m_items + m_count) T(p_item);
        m_count++;
    }

    void MakeRoom(int p_count)
    {
        if (m_count + p_count > m_capacity) {
            Reserve(NextCapacity(m_count + p_count));
        }
    }

    void Reserve(int p_capacity);
    int NextCapacity(int p_needed) const;
    void Clear(bool p_free);
    void Remove(int p_index, int p_count);

    T& operator[](int p_index) { return m_items[p_index]; }
    const T& operator[](int p_index) const { return m_items[p_index]; }
    int Count() const { return m_count; }

protected:
    T* m_items;     // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

// At least twice the current count.
template <class T>
int DaviArray<T>::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    if (extra < m_count) {
        extra = m_count;
    }
    int capacity = m_count + extra;
    if (capacity > 0x1fffffff) {
        capacity = 0x1fffffff;
    }
    return capacity;
}

template <class T>
void DaviArray<T>::Reserve(int p_capacity)
{
    T* items = (T*) operator new(p_capacity * sizeof(T));
    T* to = items;
    T* end = m_items + m_count;
    for (T* from = m_items; from != end; from++) {
        new (to) T(*from);
        DestroyItem(from);
        to++;
    }
    operator delete(m_items);
    m_items = items;
    m_capacity = p_capacity;
}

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
