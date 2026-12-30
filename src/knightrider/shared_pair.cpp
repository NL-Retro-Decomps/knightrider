// Dropping a pair of shared objects with its last user. All names are ours.

class CUnkPairObject {
public:
    virtual ~CUnkPairObject();
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

struct CUnkPairPtr {
    ~CUnkPairPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    void Empty()
    {
        if (m_object) {
            m_object->Release();
        }
        m_object = 0;
    }

    CUnkPairObject* m_object;
};

struct CUnkSharedPair {
    CUnkPairPtr m_first;
    CUnkPairPtr m_second;
};

// GLOBAL: KNIGHTRIDER 0x00675754
CUnkSharedPair* g_unk0x00675754;

// GLOBAL: KNIGHTRIDER 0x00675758
int g_unk0x00675758;

// FUNCTION: KNIGHTRIDER 0x00606be0
void Unk0x00606be0()
{
    if (--g_unk0x00675758 == 0) {
        g_unk0x00675754->m_first.Empty();
        g_unk0x00675754->m_second.Empty();
        delete g_unk0x00675754;
        g_unk0x00675754 = 0;
    }
}
