// Making room in two lists of rows that hold counted pointers. The names are ours.

#define DAVI_RC_CALLS_DELETE_THIS

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

// A counted object with its own Release.
class CUnkOwnCounted {
public:
    virtual ~CUnkOwnCounted();

    void Unk0x00403d90(); // node_iterators.cpp

    int m_refs; // 0x04
};

class CUnkOwnRef {
public:
    CUnkOwnRef(const CUnkOwnRef& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->m_refs++;
        }
    }
    ~CUnkOwnRef()
    {
        if (m_object) {
            m_object->Unk0x00403d90();
        }
    }

    CUnkOwnCounted* m_object;
};

// The rows start from an empty base, which their copies copy along.
class CUnkRowTag {
};

struct CUnkModifierRow : public CUnkRowTag {
    CUnkOwnRef m_first;  // 0x00
    CUnkOwnRef m_second; // 0x04
    char m_flag;         // 0x08
};

// A counted pointer that lets go through a call of Release (0x00401c40). The pointer to the member LIKELY only serves the
// match: it keeps the compiler from putting the function in place.
struct CUnkCalledRef {
    CUnkCalledRef(const CUnkCalledRef& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkCalledRef()
    {
        if (m_object) {
            (m_object->*(&CDaviRC::Release))();
        }
    }

    CDaviRC* m_object;
};

struct CUnkChunkRow : public CUnkRowTag {
    CUnkCalledRef m_first;        // 0x00
    CDaviRCPtr<CDaviRC> m_second; // 0x04
};

class CUnkModifierRows {
public:
    void Unk0x00490340(int p_capacity);

    CUnkModifierRow* m_items; // 0x00
    int m_count;            // 0x04
    int m_capacity; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x00490340
void CUnkModifierRows::Unk0x00490340(int p_capacity)
{
    CUnkModifierRow* items = (CUnkModifierRow*) operator new(p_capacity * sizeof(CUnkModifierRow));
    CUnkModifierRow* to = items;
    CUnkModifierRow* end = m_items + m_count;
    for (CUnkModifierRow* from = m_items; from != end; from++) {
        new (to) CUnkModifierRow(*from);
        DestroyItem(from);
        to++;
    }
    operator delete(m_items);
    m_items = items;
    m_capacity = p_capacity;
}

class CUnkChunkRows {
public:
    void Unk0x004b4030(int p_capacity);

    CUnkChunkRow* m_items; // 0x00
    int m_count;            // 0x04
    int m_capacity; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x004b4030
void CUnkChunkRows::Unk0x004b4030(int p_capacity)
{
    CUnkChunkRow* items = (CUnkChunkRow*) operator new(p_capacity * sizeof(CUnkChunkRow));
    CUnkChunkRow* to = items;
    CUnkChunkRow* end = m_items + m_count;
    for (CUnkChunkRow* from = m_items; from != end; from++) {
        new (to) CUnkChunkRow(*from);
        DestroyItem(from);
        to++;
    }
    operator delete(m_items);
    m_items = items;
    m_capacity = p_capacity;
}
