// Putting an entry into an array that counts how many of its places are filled. The text of the check and the path
// of its file come from the program, the names of the classes, their functions and their members are ours.

// The runtime's _assert, under the name of ours that matrix_columns.cpp explains.
void Unk0x00557ae7(const char* p_text, const char* p_file, unsigned int p_line);

// A counted object of the library, as far as these arrays use it.
class CUnkSlotObject {
public:
    virtual ~CUnkSlotObject();
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// A counted pointer to such an object.
class CUnkSlotPtr {
public:
    CUnkSlotPtr(CUnkSlotObject* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->m_refs++;
        }
    }
    ~CUnkSlotPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }
    bool operator!=(const CUnkSlotPtr& p_other) const { return m_object != p_other.m_object; }
    bool operator==(const CUnkSlotPtr& p_other) const { return m_object == p_other.m_object; }
    void operator=(const CUnkSlotPtr& p_other)
    {
        if (p_other.m_object) {
            p_other.m_object->m_refs++;
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_other.m_object;
    }

    CUnkSlotObject* m_object; // 0x00
};

template <class T>
class CUnkSlotArray {
public:
    virtual ~CUnkSlotArray();
    void SetAt(unsigned int p_index, const T& p_element);

    T* m_base;              // 0x04
    unsigned int m_maxSize; // 0x08
    unsigned int m_size;    // 0x0c
    unsigned int m_used;    // 0x10
    unsigned int m_growBy;  // 0x14: added to an index that does not fit (0x0059f4d0, which starts it at 1)
};

template <class T>
void CUnkSlotArray<T>::SetAt(unsigned int p_index, const T& p_element)
{
    if (!(p_index < m_maxSize)) {
        Unk0x00557ae7("uiIndex < m_uiMaxSize",
                      "..\\..\\..\\..\\..\\Release\\Libraries\\NiSdk\\Win32\\NiTArray.inl", 0x92);
    }
    if (p_index >= m_maxSize) {
        return;
    }
    if (p_index >= m_size) {
        m_size = p_index + 1;
        if (p_element != T(0)) {
            m_used++;
        }
    }
    else if (p_element != T(0)) {
        if (m_base[p_index] == T(0)) {
            m_used++;
        }
    }
    else if (m_base[p_index] != T(0)) {
        m_used--;
    }
    m_base[p_index] = p_element;
}

// TEMPLATE: KNIGHTRIDER 0x0043b350
// CUnkSlotArray<int>::SetAt
void (CUnkSlotArray<int>::*g_setNumber)(unsigned int, const int&) = &CUnkSlotArray<int>::SetAt;

// TEMPLATE: KNIGHTRIDER 0x0043c480
// CUnkSlotArray<CUnkSlotPtr>::SetAt
void (CUnkSlotArray<CUnkSlotPtr>::*g_setObject)(unsigned int, const CUnkSlotPtr&) = &CUnkSlotArray<CUnkSlotPtr>::SetAt;
