#ifndef INT_PROPERTY_H
#define INT_PROPERTY_H

// A number that a menu control holds, with the hooks around a change. The names are ours.

struct CUnkSliderOwnerData {
    char m_unk0x00[0x8c];
    bool m_unk0x8c;
};

struct CUnkSliderOwner {
    char m_unk0x00[0x34];
    CUnkSliderOwnerData* m_data; // 0x34
};

class CUnkIntProperty {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual bool Accepts(int p_value);
    virtual void Changed(int p_value);
    virtual void Refused(int p_value);

    void Unk0x0043bd60(int p_value);
    void Unk0x004a6ff0(int p_value);

    void Set(int p_value)
    {
        if (p_value != m_shown) {
            if (m_locked && !m_owner->m_data->m_unk0x8c) {
                Refused(p_value);
                Changed(p_value);
            }
            else {
                Unk0x0043bd60(p_value);
                Changed(p_value);
            }
            m_shown = p_value;
        }
    }

    // Set with the body of 0x0043bd60 in place, as some callers have it.
    void SetHere(int p_value)
    {
        if (p_value != m_shown) {
            if (m_locked && !m_owner->m_data->m_unk0x8c) {
                Refused(p_value);
                Changed(p_value);
            }
            else {
                if (Accepts(p_value)) {
                    m_previous = m_value;
                    m_value = p_value;
                }
                Changed(p_value);
            }
            m_shown = p_value;
        }
    }

    char m_unk0x04[0x08 - 0x04];
    CUnkSliderOwner* m_owner; // 0x08
    char m_unk0x0c[0x10 - 0x0c];
    bool m_locked; // 0x10
    char m_unk0x11[0x2c - 0x11];
    int m_previous; // 0x2c
    int m_value;    // 0x30
    int m_shown;    // 0x34
};

#endif
