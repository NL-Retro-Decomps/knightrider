// Reading a value of the physics data, and noting what was read. All names are ours.

#include "davi_string.h"

#include <stdio.h>

extern const bool g_unk0x0065ad65;

// The one of level_node_and_log_methods.cpp.
class CUnkLogFile {
public:
    void Unk0x004c5140();
    void Unk0x004c51a0(const DaviString& p_line);

    // The original puts the two below in place for the second message: there they are written out.
    void SetPath(const DaviString& p_path)
    {
        if (g_unk0x0065ad65 && m_path != p_path) {
            Unk0x004c5140();
            m_path = p_path;
            m_enabled = true;
            m_file = 0;
            m_unk0x08 = 0;
        }
    }
    void SetPathInPlace(const DaviString& p_path)
    {
        if (g_unk0x0065ad65 && m_path != p_path) {
            if (m_file) {
                fclose(m_file);
                m_file = 0;
            }
            m_path = p_path;
            m_file = 0;
            m_enabled = true;
            m_unk0x08 = 0;
        }
    }

    DaviString m_path; // 0x00
    FILE* m_file;      // 0x04
    int m_unk0x08;
    bool m_enabled; // 0x0c
};

struct CUnkFoundValue {
    int m_unk0x00;
    int m_unk0x04;
    char m_unk0x08[0x14 - 0x08];
    float m_value; // 0x14
};

class CUnkValueTable {
public:
    CUnkFoundValue* Unk0x004c4fd0(int p_first, int p_second); // named_pair_lookup.cpp
};

class CUnkPhysicsSet {
public:
    float Unk0x004c36e0(int p_index, const DaviString& p_first, const DaviString& p_second);

    int m_unk0x00;
    CUnkValueTable** m_tables; // 0x04
    int m_last;                // 0x08
    char m_unk0x0c[0x114 - 0x0c];
    DaviString m_name;  // 0x114
    CUnkLogFile m_log;  // 0x118
};

// FUNCTION: KNIGHTRIDER 0x004c36e0
float CUnkPhysicsSet::Unk0x004c36e0(int p_index, const DaviString& p_first, const DaviString& p_second)
{
    CUnkFoundValue* found = 0;
    if (p_index >= 0 && p_index <= m_last) {
        found = m_tables[p_index]->Unk0x004c4fd0(reinterpret_cast<int>(&p_first), reinterpret_cast<int>(&p_second));
        if (found) {
            DaviString line = DaviString::Format("CPhysicsDataSet::GetValue for [%s][%d] %s : %f", p_first.Text(),
                                                 found->m_unk0x04, p_second.Text(), found->m_value);
            m_log.SetPath(DaviString::Format("PhysicsDebug\\%s_out.txt", m_name.Text()));
            m_log.Unk0x004c51a0(line);
            return found->m_value;
        }
    }
    DaviString line = DaviString::Format("Unable to find value or [%s][%d] %s", p_first.Text(), found->m_unk0x04,
                                         p_second.Text());
    m_log.SetPathInPlace(DaviString::Format("PhysicsDebug\\%s_out.txt", m_name.Text()));
    if (g_unk0x0065ad65) {
        if (!m_log.m_file && m_log.m_enabled) {
            m_log.m_unk0x08 = 0;
            m_log.m_file = fopen(m_log.m_path.Text(), "a+");
            if (!m_log.m_file) {
                m_log.m_enabled = false;
            }
        }
        if (m_log.m_file) {
            fprintf(m_log.m_file, "%s\n", line.Text());
            if (m_log.m_unk0x08 > 10) {
                if (m_log.m_file) {
                    fclose(m_log.m_file);
                    m_log.m_file = 0;
                }
                m_log.m_unk0x08 = 0;
            }
        }
    }
    return 0.0f;
}
