// Sets one of the six influences on a corona (CUnkInfluence in corona_object.h). The names are ours, and older than what
// is known now: these are no colours but three floats each, of which the ints here only copy the bits. p_which is 0 for
// the influence of the distance and 1 for that of the view angle; p_kind is 0 for the size, 1 for the opacity and 2 for
// the angle of the corona (CONFIRMED by the names of the settings that 0x004b8eb0 passes on).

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
    CUnkSetColour m_second[3]; // 0x114: of the view angle, on size, angle and opacity
    CUnkSetColour m_first[3];  // 0x138: of the distance, in the same order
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
