// Reading the secrets from the game's data. CSecrets is the game's name (from its RTTI); the other names are ours.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CFixedPropIntList {
public:
    unsigned int Unk0x00556ea0(); // fixed_property.cpp
};

class CFixedPropFKList {
public:
    int Unk0x0043f7e0(int p_index); // fixed_property.cpp
};

class CUnk0x00530cd0 {
public:
    int Unk0x00530cd0(); // trivial_methods.cpp
};

struct CUnkSecretRow {
    char m_unk0x00[8];
    CUnk0x00530cd0* m_id; // 0x08
    char m_unk0x0c[0x24 - 0x0c];
    CUnk0x00530cd0* m_open; // 0x24
};

class CFixedProperty : public CDaviRC {
public:
    char m_unk0x08[0x18 - 0x08];
    CFixedPropFKList* m_list; // 0x18
};

class CUnkPropertyRef1 : public CDaviRCPtr<CFixedProperty> {};

class CUnk0x0043fc60 {
public:
    CUnkPropertyRef1 Unk0x0043fc60(int p_index); // form_player_list.cpp
};

struct CUnkSecretSource {
    char m_unk0x00[0x34];
    CUnk0x0043fc60* m_tree; // 0x34

    CFixedProperty* Table() { return m_tree->Unk0x0043fc60(0).Get(); }
};

struct CUnkSecret {
    CUnkSecret() : m_id(0), m_found(false), m_open(true) {}

    int m_id;     // 0x00
    bool m_found; // 0x04
    bool m_open;  // 0x05
};

// At least twice the current count.
template <>
inline int DaviArray<CUnkSecret*>::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (extra < m_count ? m_count : extra);
    if (capacity > 0x1fffffff) {
        capacity = 0x1fffffff;
    }
    return capacity;
}

class CSecrets {
public:
    void Unk0x005321e0(CUnkSecretSource* p_source);

    char m_unk0x00[8];
    DaviArray<CUnkSecret*> m_secrets; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x005321e0
void CSecrets::Unk0x005321e0(CUnkSecretSource* p_source)
{
    CUnk0x0043fc60* tree = p_source->m_tree;
    CFixedProperty* table = tree->Unk0x0043fc60(0).Get();
    for (int i = 0, count = reinterpret_cast<CFixedPropIntList*>(table->m_list)->Unk0x00556ea0(); i < count; i++) {
        CUnkSecretRow* row = reinterpret_cast<CUnkSecretRow*>(table->m_list->Unk0x0043f7e0(i));
        CUnkSecret* secret = new CUnkSecret;
        secret->m_id = row->m_id->Unk0x00530cd0();
        secret->m_open = row->m_open->Unk0x00530cd0() != 0;
        m_secrets.Add(secret);
    }
}
