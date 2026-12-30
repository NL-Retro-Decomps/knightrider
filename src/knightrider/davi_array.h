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
        p_from->~T();
    }
}

// Copies to memory that holds no items yet, and gives the end of the copy.
template <class T>
inline T* CopyItems(const T* p_from, const T* p_end, T* p_to)
{
    for (; p_from != p_end; p_from++) {
        new (p_to) T(*p_from);
        p_to++;
    }
    return p_to;
}

// The same, with one value.
template <class T>
inline T* FillItems(const T& p_item, int p_count, T* p_to)
{
    while (p_count-- > 0) {
        new (p_to) T(p_item);
        p_to++;
    }
    return p_to;
}

template <class T>
inline void AssignItems(const T& p_item, int p_count, T* p_to)
{
    while (p_count-- > 0) {
        *p_to = p_item;
        p_to++;
    }
}

template <class T>
inline void MoveItemsUp(T* p_from, T* p_end, T* p_to)
{
    while (p_from != p_end) {
        *--p_to = *--p_end;
    }
}

// A growing row of values. The names are ours.
template <class T>
class DaviArray {
public:
    DaviArray() : m_items(0), m_count(0), m_capacity(0) {}
    ~DaviArray() { Clear(true); }

    void Insert(T* p_where, int p_count, const T& p_item);
    void InsertAt(int p_index, const T& p_item) { Insert(m_items + p_index, 1, p_item); }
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

    void operator=(const DaviArray<T>& p_other);
    void Reserve(int p_capacity);
    int NextCapacity(int p_needed) const;
    void Clear(bool p_free);
    void Remove(int p_index, int p_count);

    T& operator[](int p_index) { return m_items[p_index]; }
    const T& operator[](int p_index) const { return m_items[p_index]; }
    int Count() const { return m_count; }
    T* End() { return m_items + m_count; }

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
    const int limit = static_cast<int>(0x7fffffff / sizeof(T));
    if (capacity > limit) {
        capacity = limit;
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
void DaviArray<T>::Insert(T* p_where, int p_count, const T& p_item)
{
    T* end = m_items + m_count;
    if (m_count + p_count > m_capacity) {
        int capacity = NextCapacity(m_count + p_count);
        T* items = (T*) operator new(capacity * sizeof(T));
        T* to = CopyItems(m_items, p_where, items);
        to = FillItems(p_item, p_count, to);
        CopyItems(p_where, end, to);
        DestroyItems(m_items, end);
        operator delete(m_items);
        m_items = items;
        m_capacity = capacity;
    }
    else if (end - p_where < p_count) {
        CopyItems(p_where, end, p_where + p_count);
        FillItems(p_item, p_count - (end - p_where), end);
        AssignItems(p_item, end - p_where, p_where);
    }
    else if (p_count > 0) {
        CopyItems(end - p_count, end, end);
        MoveItemsUp(p_where, end - p_count, end);
        AssignItems(p_item, p_count, p_where);
    }
    m_count += p_count;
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
        DestroyItems(End() - p_count, End());
        m_count -= p_count;
    }
}

// Takes a copy of the items of another row, in memory of exactly their size.
template <class T>
void DaviArray<T>::operator=(const DaviArray<T>& p_other)
{
    if (&p_other != this) {
        Clear(true);
        int count = p_other.m_count;
        if (count) {
            m_items = (T*) operator new(count * sizeof(T));
            m_capacity = count;
            CopyItems(p_other.m_items, p_other.m_items + p_other.m_count, m_items);
            m_count = p_other.m_count;
        }
    }
}

#endif
