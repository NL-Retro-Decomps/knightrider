// The destructor of CSecrets (the game's name, from its RTTI); the other names are ours.

#include "davi_array.h"

struct CUnkSecret;

class CSecrets {
public:
    virtual bool Unk0x0053a720(int p_unk);
    ~CSecrets();

    int m_unk0x04;
    DaviArray<CUnkSecret*> m_secrets; // 0x08
};

// Frees only the entries that are not there, as in the original; the rest stay allocated.
// FUNCTION: KNIGHTRIDER 0x00532170
CSecrets::~CSecrets()
{
    for (int i = 0; i < m_secrets.Count(); i++) {
        if (!m_secrets[i]) {
            operator delete(m_secrets[i]);
        }
        m_secrets[i] = 0;
    }
}
