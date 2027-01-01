// A table of names with the items that belong to them, and a time that lets something through now and then.
// The names are ours.

#include <string.h>

#include "davi_string.h"

#pragma auto_inline(off)

struct CUnkTableItem {
    char m_unk0x00[0x14];
    int m_value; // 0x14
    int m_name;  // 0x18
};

class CUnk0x0048d0d0 {
public:
    void Unk0x0048d0d0(int p_unk); // trivial_methods.cpp: sets a value of the item
};

class CUnkNameTable {
public:
    void Unk0x00517ca0(int p_value, const DaviString& p_name);
    int Unk0x00517d10(const DaviString& p_name);

    int Seek(const DaviString& p_name) const
    {
        for (int i = 0; i < m_nameCount; i++) {
            if (p_name.CompareNoCase(m_names[i]) == 0) {
                return i;
            }
        }
        return -1;
    }

    char m_unk0x00[0x0c];
    CUnkTableItem** m_items; // 0x0c
    int m_itemCount;         // 0x10
    char m_unk0x14[4];
    DaviString* m_names;     // 0x18
    int m_nameCount;         // 0x1c
};

// Hands p_value to every item with this name. Capitals do not count in a name.
// The comparison is written out here: with CompareNoCase, as in Seek, the function does not match.
// FUNCTION: KNIGHTRIDER 0x00517ca0
void CUnkNameTable::Unk0x00517ca0(int p_value, const DaviString& p_name)
{
    for (int name = 0; name < m_nameCount; name++) {
        if (!_strcmpi(m_names[name].Text(), p_name.Text())) {
            for (int i = 0; i < m_itemCount; i++) {
                if (m_items[i]->m_name == name) {
                    reinterpret_cast<CUnk0x0048d0d0*>(m_items[i])->Unk0x0048d0d0(p_value);
                }
            }
            return;
        }
    }
}

// The value of the first item with this name, or 3 without one. CompareNoCase in Seek was found by trying.
// FUNCTION: KNIGHTRIDER 0x00517d10
int CUnkNameTable::Unk0x00517d10(const DaviString& p_name)
{
    int name = Seek(p_name);
    if (name != -1) {
        for (int i = 0; i < m_itemCount; i++) {
            if (m_items[i]->m_name == name) {
                return m_items[i]->m_value;
            }
        }
    }
    return 3;
}

class CUnk0x00502af0 { // twin_copies.cpp
public:
    CUnk0x00502af0();

    char m_unk0x00[0x14];
    float m_interval; // 0x14
    float m_last;     // 0x18
};

extern CUnk0x00502af0* g_unk0x0065bcc8;

inline CUnk0x00502af0* Unk0x0065bcc8Settings()
{
    if (g_unk0x0065bcc8) {
        return g_unk0x0065bcc8;
    }
    return g_unk0x0065bcc8 = new CUnk0x00502af0;
}

// FUNCTION: KNIGHTRIDER 0x00512b90
bool Unk0x00512b90(float p_time)
{
    CUnk0x00502af0* settings = Unk0x0065bcc8Settings();
    if (settings->m_interval > 0.0f && p_time != -1.0f) {
        float passed = p_time - settings->m_last;
        if (passed < 0.0f) {
            settings->m_last = p_time;
            return true;
        }
        if (passed > settings->m_interval) {
            settings->m_last = p_time;
            return true;
        }
        return false;
    }
    return true;
}

struct CUnkMeshData {
    char m_unk0x00[0x24];
    void* m_points; // 0x24
};

struct CUnkMesh {
    char m_unk0x00[0xe8];
    CUnkMeshData* m_data; // 0xe8
};

class CUnkMeshSet {
public:
    bool Unk0x00511bf0();

    bool m_ready; // 0x00
    char m_unk0x01[0x0f];
    CUnkMesh* m_first;  // 0x10
    CUnkMesh* m_second; // 0x14
    CUnkMesh* m_third;  // 0x18
};

struct CUnkBothSetting {
    char m_unk0x00[9];
    bool m_both; // 0x09
};

// FUNCTION: KNIGHTRIDER 0x00511bf0
bool CUnkMeshSet::Unk0x00511bf0()
{
    m_ready = false;
    if (!m_first->m_data->m_points) {
        return false;
    }
    if (reinterpret_cast<CUnkBothSetting*>(Unk0x0065bcc8Settings())->m_both && !m_second->m_data->m_points) {
        return false;
    }
    if (!m_third->m_data->m_points) {
        return false;
    }
    m_ready = true;
    return true;
}
