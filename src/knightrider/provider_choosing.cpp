// A 3D provider of the sound library is opened, and the one in use is closed. The names are ours.

extern void(__stdcall* g_unk0x006adec0)(void*); // deleting_destructors.cpp

typedef int(__stdcall* CUnkProviderCall)(int p_provider);
typedef void*(__stdcall* CUnkProviderDriver)(int p_provider);

class CUnkFilters {
public:
    void Unk0x004d7140(); // filter_finding.cpp
};

class CUnkProviderChoice {
public:
    bool Unk0x004d70a0(int p_index);

    char m_unk0x00[0x0c];
    bool m_unfiltered; // 0x0c
    char m_unk0x10[0x120 - 0x10];
    int m_providers[0x40]; // 0x120
    int m_open;            // 0x220
    int m_index;           // 0x224
    char m_unk0x228[0x230 - 0x228];
    void* m_listener; // 0x230
};

// FUNCTION: KNIGHTRIDER 0x004d70a0
bool CUnkProviderChoice::Unk0x004d70a0(int p_index)
{
    if (m_open) {
        g_unk0x006adec0(m_listener);
        reinterpret_cast<CUnkProviderCall>(g_unk0x006adec0)(m_open);
    }
    m_open = m_providers[p_index];
    m_index = p_index;
    if (reinterpret_cast<CUnkProviderCall>(g_unk0x006adec0)(m_open)) {
        m_open = 0;
        return false;
    }
    m_unfiltered = reinterpret_cast<CUnkProviderCall>(g_unk0x006adec0)(m_open) != -1;
    if (!m_unfiltered) {
        reinterpret_cast<CUnkFilters*>(this)->Unk0x004d7140();
    }
    m_listener = reinterpret_cast<CUnkProviderDriver>(g_unk0x006adec0)(m_open);
    return true;
}
