// The menu property that shows progress. CDaviMenuPropertyProgress is the game's name (from its RTTI); the
// rest is ours.

class CDaviMenuControl {
public:
    virtual ~CDaviMenuControl();
};

struct CUnkProgressHost {
    char m_unk0x00[0x34];
    struct CUnkProgressFlags* m_flags; // 0x34
};

struct CUnkProgressFlags {
    char m_unk0x00[0x8c];
    bool m_still; // 0x8c
};

class CUnkProgressBar {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10();
    virtual bool V14(bool p_on);
    virtual void V18(bool p_on);
    virtual void V1c(bool p_on);

    void Show(bool p_on)
    {
        if (p_on != m_shown) {
            if (m_animates && !m_host->m_flags->m_still) {
                V1c(p_on);
            }
            else if (V14(p_on)) {
                m_before = m_after;
                m_after = p_on;
            }
            V18(p_on);
            m_shown = p_on;
        }
    }

    char m_unk0x04[4];
    CUnkProgressHost* m_host; // 0x08
    char m_unk0x0c[4];
    bool m_animates; // 0x10
    char m_unk0x11[0x2c - 0x11];
    bool m_before; // 0x2c
    bool m_after;  // 0x2d
    bool m_shown;  // 0x2e
};

struct CUnkProgressItem {
    char m_unk0x00[0x21c];
    CUnkProgressBar m_bar; // 0x21c
    char m_unk0x24c[0x2e8 - 0x21c - sizeof(CUnkProgressBar)];
    int m_at; // 0x2e8
};

class CDaviMenuControlProgress : public CDaviMenuControl {
public:
    char m_unk0x04[0x21c - 0x04];
    CUnkProgressItem** m_items; // 0x21c
    int m_count;                // 0x220
};

class CDaviMenuPropertyProgress {
public:
    bool Unk0x0049c200(int p_value);

    char m_unk0x00[0x08];
    CDaviMenuControl* m_owner; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x0049c200
bool CDaviMenuPropertyProgress::Unk0x0049c200(int p_value)
{
    CDaviMenuControlProgress* form = dynamic_cast<CDaviMenuControlProgress*>(m_owner);
    if (form) {
        for (int i = 0; i < form->m_count; i++) {
            CUnkProgressItem* item = form->m_items[i];
            item->m_bar.Show(item->m_at < p_value);
        }
    }
    return true;
}
