// Clearing a row of rows of counted pointers. CFixedProperty is the game's name; the rows are declared as in
// davi_array.h, but releasing a pointer is left as a call here.

class CFixedProperty;

template <class T>
class CDaviRCPtr {
public:
    ~CDaviRCPtr();

    T* m_object;
};

template <class T>
class DaviArray {
public:
    ~DaviArray() { Clear(true); }

    void Clear(bool p_free);

    T* m_items;
    int m_count;
    int m_capacity;
};

template <class T>
inline void DestroyItems(T* p_from, T* p_end)
{
    for (; p_from != p_end; p_from++) {
        p_from->~T();
    }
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

// TEMPLATE: KNIGHTRIDER 0x005499f0
// DaviArray<DaviArray<CDaviRCPtr<CFixedProperty> > >::Clear

template class DaviArray<DaviArray<CDaviRCPtr<CFixedProperty> > >;
