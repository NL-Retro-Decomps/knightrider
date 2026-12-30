// Taking the two things that go with a number. The names are ours.

#include "davi_string.h"

// A thing that counts the pointers to it and deletes itself without marking the count first.
class CUnkShared {
public:
    virtual ~CUnkShared();

    void AddRef() { m_refs++; }
    __forceinline void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs;         // 0x04
    CUnkShared* m_held; // 0x08
};

class CUnkSharedPtr {
public:
    void operator=(CUnkShared* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }

    void operator=(const CUnkSharedPtr& p_other)
    {
        if (p_other.m_object) {
            p_other.m_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_other.m_object;
    }

    CUnkShared* m_object; // 0x00
};

struct CUnkNumberedPair {
    int m_number;           // 0x00
    CUnkSharedPtr m_first;  // 0x04
    CUnkSharedPtr m_second; // 0x08
};

template <class T, class K>
class DaviSortedArray;

// Only declared: the search is made elsewhere.
template <>
class DaviSortedArray<CUnkNumberedPair, DaviString> {
public:
    int Search(const DaviString& p_key, bool& p_found) const;

    CUnkNumberedPair* m_items; // 0x00
    int m_count;               // 0x04
};

class CUnkPairChoice {
public:
    void Unk0x0040adc0(int p_number);

    void Drop()
    {
        m_chosenFirst = 0;
        m_chosenSecond = 0;
    }

    char m_unk0x00[0x24];
    CUnkSharedPtr m_chosenFirst;  // 0x24
    CUnkSharedPtr m_chosenSecond; // 0x28
    char m_unk0x2c[0x30 - 0x2c];
    DaviSortedArray<CUnkNumberedPair, DaviString> m_pairs; // 0x30
};

// The search is the one that was made for another kind of key: the linker kept a single copy.
// FUNCTION: KNIGHTRIDER 0x0040adc0
void CUnkPairChoice::Unk0x0040adc0(int p_number)
{
    if (p_number < 0) {
        Drop();
        return;
    }
    bool found;
    int index = m_pairs.Search(*reinterpret_cast<const DaviString*>(&p_number), found);
    if (found && index >= 0) {
        m_chosenFirst = m_pairs.m_items[index].m_first.m_object->m_held;
        m_chosenSecond = m_pairs.m_items[index].m_second;
    }
    else {
        Drop();
    }
}
