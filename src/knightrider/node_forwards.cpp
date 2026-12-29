// A small forward. The names are ours.

class CUnkFoundNode {
public:
    CUnkFoundNode* Unk0x0051bd60(int p_first, int p_second);
};

class CUnkNodeOwner0x0051c780 {
public:
    CUnkFoundNode* Unk0x0051c780(int p_first, int p_second);

    int m_unk0x00[2];
    CUnkFoundNode* m_root; // 0x08
};

class CUnkFoundData {
public:
    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
};

struct CUnkFoundEntry {
    char m_unk0x00[0x10];
    CUnkFoundData* m_data; // 0x10
};

struct CUnkLookup {
    int m_unk0x00;
    int m_first;   // 0x04
    int m_second;  // 0x08
    int m_value0;  // 0x0c
    int m_value1;  // 0x10
};

class CUnkNodeUser {
public:
    void Unk0x0051c830(CUnkLookup* p_lookup);

    int m_unk0x00;
    CUnkNodeOwner0x0051c780* m_owner; // 0x04
};

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x0051c780
CUnkFoundNode* CUnkNodeOwner0x0051c780::Unk0x0051c780(int p_first, int p_second)
{
    if (m_root) {
        return m_root->Unk0x0051bd60(p_first, p_second);
    }
    return 0;
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0051c830
void CUnkNodeUser::Unk0x0051c830(CUnkLookup* p_lookup)
{
    CUnkFoundEntry* found =
        reinterpret_cast<CUnkFoundEntry*>(m_owner->Unk0x0051c780(p_lookup->m_first, p_lookup->m_second));
    CUnkFoundData* data = found->m_data;
    p_lookup->m_value0 = data->m_unk0x04;
    p_lookup->m_value1 = data->m_unk0x08;
}

class CUnkTagged {
public:
    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
};

class CUnkTaggedList {
public:
    CUnkTagged* Unk0x0051bdb0(int p_tag) const; // tiny_methods3.cpp
};

struct CUnkTaggedLookup {
    CUnkLookup m_lookup;
    int m_tag; // 0x14
};

class CUnkTaggedNodeUser {
public:
    void Unk0x0051c800(CUnkTaggedLookup* p_lookup);

    int m_unk0x00;
    CUnkNodeOwner0x0051c780* m_owner; // 0x04
};

// FUNCTION: KNIGHTRIDER 0x0051c800
void CUnkTaggedNodeUser::Unk0x0051c800(CUnkTaggedLookup* p_lookup)
{
    CUnkTaggedList* list = reinterpret_cast<CUnkTaggedList*>(
        m_owner->Unk0x0051c780(p_lookup->m_lookup.m_first, p_lookup->m_lookup.m_second));
    CUnkTagged* found = list->Unk0x0051bdb0(p_lookup->m_tag);
    p_lookup->m_lookup.m_value0 = found->m_unk0x04;
    p_lookup->m_lookup.m_value1 = found->m_unk0x08;
}
