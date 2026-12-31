// One of the nine colours of two lights or materials is set. The names are ours.

struct CUnkSetColour {
    int r;
    int g;
    int b;
};

class CUnkColourHolder {
public:
    void Unk0x005ff410(int p_which, int p_kind, const CUnkSetColour& p_colour);

    void Put(CUnkSetColour& p_to, const CUnkSetColour& p_from)
    {
        p_to.b = p_from.b;
        p_to.g = p_from.g;
        p_to.r = p_from.r;
    }

    char m_unk0x00[0x114];
    CUnkSetColour m_second[3]; // 0x114
    CUnkSetColour m_first[3];  // 0x138
};

// FUNCTION: KNIGHTRIDER 0x005ff410
void CUnkColourHolder::Unk0x005ff410(int p_which, int p_kind, const CUnkSetColour& p_colour)
{
    if (p_which == 0) {
        if (p_kind == 0) {
            Put(m_first[0], p_colour);
        }
        else if (p_kind == 1) {
            Put(m_first[2], p_colour);
        }
        else if (p_kind == 2) {
            Put(m_first[1], p_colour);
        }
    }
    else if (p_which == 1) {
        if (p_kind == 0) {
            Put(m_second[0], p_colour);
        }
        else if (p_kind == 1) {
            Put(m_second[2], p_colour);
        }
        else if (p_kind == 2) {
            Put(m_second[1], p_colour);
        }
    }
}
