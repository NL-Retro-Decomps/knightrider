// Parts are shown and moved as two curves tell. The names are ours.

class CUnkCurve;

struct CUnkCurveKey {
    short m_index;  // 0x00
    short m_next;   // 0x02
    float m_weight; // 0x04
};

struct CUnkCurveRef {
    char m_unk0x00[8];
    CUnkCurve* m_curve; // 0x08
    CUnkCurveKey m_key; // 0x0c
};

class CUnkCurve {
public:
    float ValueAt(const CUnkCurveRef& p_ref) const { return Unk0x004fae90(&p_ref.m_key); }

    float Unk0x004fae90(const CUnkCurveKey* p_key) const; // leaf_methods_four.cpp

    float Value(const CUnkCurveKey* p_key) const
    {
        short next = p_key->m_next;
        if (next < 0) {
            return m_values[p_key->m_index];
        }
        return (m_values[next] - m_values[p_key->m_index]) * p_key->m_weight + m_values[p_key->m_index];
    }

    char m_unk0x00[0x20];
    float* m_values; // 0x20
};

struct CUnkCurvePart {
    void SetValue(float p_value)
    {
        m_value = p_value;
        m_changes++;
    }

    char m_unk0x00[0xe0];
    bool m_shown; // 0xe0
    char m_unk0xe1[0xec - 0xe1];
    int m_changes; // 0xec
    char m_unk0xf0[0xfc - 0xf0];
    float m_value; // 0xfc
};

struct CUnkCurvePartRow {
    CUnkCurvePart** m_items; // 0x00
    int m_count;             // 0x04
};

class CUnkCurveDriven {
public:
    void Unk0x004eb7d0();

    void Show(const CUnkCurvePartRow& p_row)
    {
        for (int i = 0; i < p_row.m_count; i++) {
            if (p_row.m_items[i]) {
                p_row.m_items[i]->m_shown = m_shownKey->m_curve->ValueAt(*m_shownKey) > 0.001f;
            }
        }
    }

    char m_unk0x00[0xd4];
    CUnkCurveRef* m_shownKey; // 0xd4
    CUnkCurveRef* m_valueKey; // 0xd8
    CUnkCurvePartRow m_first;  // 0xdc
    char m_unk0xe4[0xe8 - 0xe4];
    CUnkCurvePartRow m_second; // 0xe8
};

// FUNCTION: KNIGHTRIDER 0x004eb7d0
void CUnkCurveDriven::Unk0x004eb7d0()
{
    if (m_shownKey) {
        Show(m_first);
        Show(m_second);
    }
    if (m_valueKey) {
        for (int i = 0; i < m_first.m_count; i++) {
            CUnkCurvePart* part = m_first.m_items[i];
            if (part) {
                part->SetValue(m_valueKey->m_curve->Value(&m_valueKey->m_key));
            }
        }
    }
}
