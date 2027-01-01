// Switching the lamps of a vehicle on and off. All names are ours, but those of the kinds of lamps follow the
// texts of the program.

// One number for each kind of lamp of a vehicle. The numbers in the comments are the kinds that the lamps have:
// 0x0050a850 (effect_names.cpp) gives them for the texts, and CVehicleCoronaAdapter keeps them at 0x10.
// 1 is yes and 0 is no. In m_broken -1 makes 0x00506100 look at the parts again.
struct CUnkLampStates {
    void Clear()
    {
        m_brakelight = 0;
        m_headlight = 0;
        m_rearlight = 0;
        m_reverse = 0;
        m_unk0x00 = 0;
        m_leftIndicator = 0;
        m_rightIndicator = 0;
    }
    bool IsUnknown() const
    {
        return m_unk0x00 == -1 || m_brakelight == -1 || m_headlight == -1 || m_rearlight == -1 || m_reverse == -1
               || m_leftIndicator == -1 || m_rightIndicator == -1;
    }

    int m_unk0x00;        // 0x00: kind 14, for which the program has no text
    int m_brakelight;     // 0x04: kind 11, "brakelight": 0x00506070 sets it while the car brakes
    int m_headlight;      // 0x08: kind 12, "headlight"
    int m_rearlight;      // 0x0c: kind 10, "rearlight": 0x00506070 sets it when m_brakelight or m_headlight is on
    int m_reverse;        // 0x10: kind 13, "nacho": LIKELY the reversing light, 0x00506070 sets it in gear 0
    int m_leftIndicator;  // 0x14: kind 16, "indicator" without "right"
    int m_rightIndicator; // 0x18: kind 15, "indicator" with "right"
};

class CUnkSwitched {
public:
    void Unk0x0050a800(bool p_on); // leaf_methods_elements.cpp

    char m_unk0x00[0x10];
    int m_kind; // 0x10
};

class CUnkSwitchedList {
public:
    void Unk0x00514a50(int p_kind, bool p_on); // lookups_and_marks.cpp: switches all of one kind

    int Count() const { return m_count; }

    CUnkSwitched** m_items; // 0x00
    int m_count;            // 0x04
};

class CUnkSteppedPart {
public:
    void Unk0x00502fe0(bool p_on); // effect_updates.cpp

    char m_unk0x00[0x1c];
    int m_kind; // 0x1c
};

struct CUnkLampCarrier {
    char m_unk0x00[0x38];
    bool m_broken; // 0x38: LIKELY, because 0x00506100 puts out the lamps of this kind when it is set
    char m_unk0x39[0x4c - 0x39];
    int m_kind; // 0x4c
};

struct CUnkLampParts {
    char m_unk0x00[0x08];
    CUnkLampCarrier** m_items; // 0x08
    int m_count;               // 0x0c
    char m_unk0x10[0x15 - 0x10];
    bool m_changed; // 0x15
};

// The same object as the CUnk0x00506070 of leaf_methods_timing.cpp, which fills m_wanted.
class CUnkLampedVehicle {
public:
    void Unk0x00506100();

    char m_unk0x000[0xfc];
    CUnkLampParts* m_parts; // 0xfc
    char m_unk0x100[0x168 - 0x100];
    CUnkSteppedPart** m_textures; // 0x168
    int m_textureCount;           // 0x16c
    char m_unk0x170[0x178 - 0x170];
    CUnkSwitchedList m_lamps; // 0x178
    char m_unk0x180[0x214 - 0x180];
    CUnkLampStates m_broken; // 0x214: a part with a lamp of this kind is broken
    CUnkLampStates m_wanted; // 0x230
    CUnkLampStates m_shown;  // 0x24c
};

// A kind of lamp is on when it is wanted and no part with such a lamp is broken. One broken part with a lamp of kind 10,
// 11 or 13 puts out all three kinds.
// FUNCTION: KNIGHTRIDER 0x00506100
void CUnkLampedVehicle::Unk0x00506100()
{
    CUnkLampStates next = m_wanted;
    CUnkLampParts* parts = m_parts;
    if (parts) {
        if (parts->m_changed || m_broken.IsUnknown()) {
            m_broken.Clear();
            for (int i = 0; i < parts->m_count; i++) {
                CUnkLampCarrier* part = parts->m_items[i];
                if (part->m_broken) {
                    switch (part->m_kind) {
                    case 10:
                    case 11:
                    case 13:
                        m_broken.m_brakelight = 1;
                        m_broken.m_rearlight = 1;
                        m_broken.m_reverse = 1;
                        break;
                    case 12:
                        m_broken.m_headlight = 1;
                        break;
                    case 16:
                        m_broken.m_leftIndicator = 1;
                        break;
                    case 15:
                        m_broken.m_rightIndicator = 1;
                        break;
                    }
                }
            }
            parts->m_changed = false;
        }
    }
    else {
        m_broken.Clear();
    }

    if (m_broken.m_brakelight == 1) {
        next.m_brakelight = 0;
    }
    if (m_broken.m_reverse == 1) {
        next.m_reverse = 0;
    }
    if (m_broken.m_rearlight == 1) {
        next.m_rearlight = 0;
    }
    if (m_broken.m_headlight == 1) {
        next.m_headlight = 0;
    }
    if (m_broken.m_unk0x00 == 1) {
        next.m_unk0x00 = 0;
    }
    if (m_broken.m_leftIndicator == 1) {
        next.m_leftIndicator = 0;
    }
    if (m_broken.m_rightIndicator == 1) {
        next.m_rightIndicator = 0;
    }

    if (m_shown.m_unk0x00 != next.m_unk0x00) {
        m_shown.m_unk0x00 = next.m_unk0x00;
        m_lamps.Unk0x00514a50(14, next.m_unk0x00 == 1);
    }
    if (m_shown.m_brakelight != next.m_brakelight || m_shown.m_rearlight != next.m_rearlight
        || m_shown.m_headlight != next.m_headlight || m_shown.m_reverse != next.m_reverse
        || m_shown.m_leftIndicator != next.m_leftIndicator || m_shown.m_rightIndicator != next.m_rightIndicator) {
        m_shown = next;
        int i;
        for (i = 0; i < m_lamps.Count(); i++) {
            CUnkSwitched* lamp = m_lamps.m_items[i];
            switch (lamp->m_kind) {
            case 11:
                lamp->Unk0x0050a800(m_shown.m_brakelight == 1);
                break;
            case 10:
                lamp->Unk0x0050a800(m_shown.m_rearlight == 1);
                break;
            case 13:
                lamp->Unk0x0050a800(m_shown.m_reverse == 1);
                break;
            case 12:
                lamp->Unk0x0050a800(m_shown.m_headlight == 1);
                break;
            case 16:
                lamp->Unk0x0050a800(m_shown.m_leftIndicator == 1);
                break;
            case 15:
                lamp->Unk0x0050a800(m_shown.m_rightIndicator == 1);
                break;
            }
        }
        for (i = 0; i < m_textureCount; i++) {
            CUnkSteppedPart* texture = m_textures[i];
            switch (texture->m_kind) {
            case 11:
                texture->Unk0x00502fe0(m_shown.m_brakelight == 1);
                break;
            case 10:
                texture->Unk0x00502fe0(m_shown.m_rearlight == 1);
                break;
            case 13:
                texture->Unk0x00502fe0(m_shown.m_reverse == 1);
                break;
            case 12:
                texture->Unk0x00502fe0(m_shown.m_headlight == 1);
                break;
            case 16:
                texture->Unk0x00502fe0(m_shown.m_leftIndicator == 1);
                break;
            case 15:
                texture->Unk0x00502fe0(m_shown.m_rightIndicator == 1);
                break;
            }
        }
    }
}
