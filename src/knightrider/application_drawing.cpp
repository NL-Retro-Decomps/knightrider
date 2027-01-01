// The application draws everything: the cameras, then the screens in front of them. All names are ours.

extern const float g_unk0x0060e420; // float_constants.cpp: 1.0

struct CUnkMenuValue;

template <class T>
class DaviArray;

// Only declared, so that it is called: menu_properties.cpp has the copy that the linker kept.
template <>
class DaviArray<CUnkMenuValue> {
public:
    void Clear(bool p_free);
};

class CUnk0x0056f730 {
public:
    void Unk0x0056f730(); // leaf_methods_three.cpp: the engine's, LIKELY draws what a camera sees
};

class CUnkEngineVoice {
public:
    void Unk0x0056f700(int p_unk); // leaf_methods_three.cpp: the engine's, LIKELY empties the picture
};

class CUnkEngineRenderer {
public:
    void Unk0x0056f8e0();
};

// This empty body is not the engine's: it only gives the call a name.
#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x0056f8e0
// CUnkEngineRenderer::Unk0x0056f8e0

void CUnkEngineRenderer::Unk0x0056f8e0()
{
}
#pragma auto_inline(on)

class CUnkFrameStatistics {
public:
    void Unk0x00480a50(); // frame_statistics.cpp
};

class CUnkApplicationPart {
public:
    void Unk0x00480b90(); // rate_display.cpp
};

class CUnkEndHolder {
public:
    void Unk0x00482ff0(int p_value); // frame_graph_adding.cpp

    int m_unk0x00;
    CUnk0x0056f730* m_camera; // 0x04
};

struct CUnkDrawnView {
    void Draw()
    {
        if (m_camera && m_shown) {
            m_camera->Unk0x0056f730();
        }
    }

    char m_unk0x00[0x08];
    CUnk0x0056f730* m_camera; // 0x08
    char m_unk0x0c[0x69 - 0x0c];
    bool m_shown; // 0x69
};

struct CUnkDrawnForm {
    void Draw()
    {
        if (m_shown) {
            m_camera->Unk0x0056f730();
        }
    }

    char m_unk0x00[0x20];
    CUnk0x0056f730* m_camera; // 0x20
    bool m_shown;             // 0x24
};

template <class T>
struct CUnkDrawnRow {
    T** m_items;    // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

struct CUnkDrawnScreens {
    void Draw()
    {
        if (m_shown) {
            int i;
            for (i = 0; i < m_forms.m_count; i++) {
                CUnkDrawnForm* form = m_forms.m_items[i];
                if (form) {
                    form->Draw();
                }
            }
            int count = m_views.m_count;
            for (i = 0; i < count; i++) {
                m_views.m_items[i]->Draw();
            }
        }
    }

    char m_unk0x00[0x0c];
    CUnkDrawnRow<CUnkDrawnView> m_views; // 0x0c
    char m_unk0x18[0x5c - 0x18];
    CUnkDrawnRow<CUnkDrawnForm> m_forms; // 0x5c
    bool m_shown;                        // 0x68
};

class CUnkShooter {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4c();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5c();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6c();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7c();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8c();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9c();
    virtual void Va0(); virtual void Va4(); virtual void Va8(); virtual void Vac();
    virtual void Vb0(); virtual void Vb4(); virtual void Vb8(); virtual void Vbc();
    virtual void Vc0(); virtual void Vc4(); virtual void Vc8();
    virtual void DrawScene(int p_pass); // vtable+0xcc

    void Unk0x00484230();

    float Rate() const
    {
        float time = m_frameTime;
        return g_unk0x0060e420 / time;
    }

    int Mode() const { return m_mode; }
    void SetMode(int p_mode)
    {
        if (m_mode != p_mode) {
            m_mode = p_mode;
        }
    }

    int m_unk0x04;
    void* m_renderer; // 0x08
    char m_unk0x0c[0x54 - 0x0c];
    float m_frameTime; // 0x54
    char m_unk0x58[0xe0 - 0x58];
    int m_mode; // 0xe0
    char m_unk0xe4[0x104 - 0xe4];
    CUnkDrawnScreens* m_screens; // 0x104
    char m_unk0x108[0x110 - 0x108];
    CUnkDrawnRow<CUnkDrawnView> m_views; // 0x110
    char m_unk0x11c[0x184 - 0x11c];
    CUnkEndHolder* m_graph;     // 0x184
    CUnk0x0056f730* m_lastView; // 0x188
    int m_unk0x18c;
    char m_statistics[4]; // 0x190
};

// FUNCTION: KNIGHTRIDER 0x00484230
void CUnkShooter::Unk0x00484230()
{
    reinterpret_cast<CUnkFrameStatistics*>(m_statistics)->Unk0x00480a50();
    reinterpret_cast<CUnkApplicationPart*>(m_statistics)->Unk0x00480b90();
    if (m_graph) {
        m_graph->Unk0x00482ff0(static_cast<int>(Rate()));
    }
    static_cast<CUnkEngineVoice*>(m_renderer)->Unk0x0056f700(5);
    int count = m_views.m_count;
    for (int i = 0; i < count; i++) {
        m_views.m_items[i]->Draw();
    }
    reinterpret_cast<DaviArray<CUnkMenuValue>&>(m_views).Clear(true);
    int mode = Mode();
    SetMode(5);
    DrawScene(0);
    SetMode(mode);
    DrawScene(1);
    if (m_lastView) {
        m_lastView->Unk0x0056f730();
    }
    if (m_screens) {
        m_screens->Draw();
    }
    if (m_graph) {
        m_graph->m_camera->Unk0x0056f730();
    }
    static_cast<CUnkEngineRenderer*>(m_renderer)->Unk0x0056f8e0();
}
