// What a turning part and a text of a menu read from their settings. CDaviMenuRotator is the game's name; the
// other classes, the members and the functions have names of ours, the settings the game's.

#include <string.h>

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"

#include <math.h>

struct CUnkTurnMatrix {
    float m_unk0x00[9];
};

struct CUnkTurningObject {
    char m_unk0x00[0x2c];
    CUnkTurnMatrix m_unk0x2c; // 0x2c
};

class CDaviMenuRotator {
public:
    CUnkTurningObject* Object() const { return m_unk0x94 ? m_unk0x98 : 0; }
    void Unk0x004a2420(CDaviSettingCategory* p_category);

    char m_unk0x00[0x94];
    bool m_unk0x94;                 // 0x94
    CUnkTurningObject* m_unk0x98;   // 0x98
    char m_unk0x9c[0xc8 - 0x9c];
    CUnkTurnMatrix m_unk0xc8;       // 0xc8: how the object was turned at first
    float m_unk0xec;                // 0xec: the time of one turn
    float m_unk0xf0;                // 0xf0: x of what it turns around
    float m_unk0xf4;                // 0xf4: y
    float m_unk0xf8;                // 0xf8: z
};

// Does not match yet: the sum under the root is loaded in another order.
// FUNCTION: KNIGHTRIDER 0x004a2420
void CDaviMenuRotator::Unk0x004a2420(CDaviSettingCategory* p_category)
{
    m_unk0xc8 = Object()->m_unk0x2c;
    m_unk0xec = p_category->Unk0x004dca10("RotationPeriod", "0")->Unk0x004dd850().ToInt() * 0.01f;
    float x = p_category->Unk0x004dca10("RotationVectorX", "0")->Unk0x004dd850().ToInt() * 0.01f;
    float y = p_category->Unk0x004dca10("RotationVectorY", "0")->Unk0x004dd850().ToInt() * 0.01f;
    float z = p_category->Unk0x004dca10("RotationVectorZ", "0")->Unk0x004dd850().ToInt() * 0.01f;
    float length = (float) sqrt(x * x + y * y + z * z);
    if (length > 0.0f) {
        m_unk0xf0 = x / length;
        m_unk0xf4 = y / length;
        m_unk0xf8 = z / length;
    }
}

struct CUnkTextColor {
    CUnkTextColor(float p_r, float p_g, float p_b, float p_a) : r(p_r), g(p_g), b(p_b), a(p_a) {}

    float r;
    float g;
    float b;
    float a;
};

struct CUnkTextOffset {
    CUnkTextOffset(float p_x, float p_y) : x(p_x), y(p_y) {}

    float x;
    float y;
};

// A font.
class CUnkMenuFont : public CDaviRC {
public:
    DaviString m_name; // 0x08
};

class CUnkMenuFonts {
public:
    CDaviRCPtr<CUnkMenuFont> Unk0x00484510(const DaviString& p_name);

    CUnkMenuFont* Find(const DaviString& p_name) const
    {
        int count = m_count;
        for (int i = 0; i < count; i++) {
            if (!_strcmpi(p_name.Text(), m_fonts[i]->m_name.Text())) {
                return m_fonts[i];
            }
        }
        return 0;
    }

    char m_unk0x00[0xf8];
    CUnkMenuFont** m_fonts; // 0xf8
    int m_count;            // 0xfc
};

int Unk0x00484500();

// A setting that is a list of numbers.
class CUnk0x004dd880 {
public:
    int Unk0x004dd8b0(int p_unk);
};

class DaviMenuTextPart {
public:
    void Unk0x004a4190(void* p_unk);

    char m_unk0x00[0x08];
    int m_unk0x08;                    // 0x08: the alignment
    bool m_unk0x0c;                   // 0x0c: whether it is smoothed
    CUnkTextOffset m_unk0x10;         // 0x10: the space between characters
    bool m_unk0x18;                   // 0x18: whether it is clipped
    CUnkTextColor m_unk0x1c;          // 0x1c
    char m_unk0x2c;                   // 0x2c: what ends a line
    CUnkTextOffset m_unk0x30;         // 0x30: the displacement
    bool m_unk0x38;                   // 0x38: whether it blends in one way
    bool m_unk0x39;                   // 0x39: whether it keeps its colour
    CDaviRCPtr<CUnkMenuFont> m_unk0x3c; // 0x3c
    int m_unk0x40;                    // 0x40: how many lines
    float m_unk0x44;                  // 0x44: the scale
    DaviString m_unk0x48;             // 0x48: the text
    int m_unk0x4c;                    // 0x4c: the number of a text
    bool m_unk0x50;                   // 0x50: whether words wrap
    bool m_unk0x51;                   // 0x51
    bool m_unk0x52;                   // 0x52
};

// FUNCTION: KNIGHTRIDER 0x004a4190
void DaviMenuTextPart::Unk0x004a4190(void* p_unk)
{
    CDaviSettingCategory* category = static_cast<CDaviSettingCategory*>(p_unk);
    m_unk0x08 = category->Unk0x004dca10("Alignment", "0")->Unk0x004dd850().ToInt();
    m_unk0x0c = category->Unk0x004dca10("Bilerp", "1")->Unk0x004dd850().ToBool();
    m_unk0x18 = category->Unk0x004dca10("Clip", "0")->Unk0x004dd850().ToBool();
    m_unk0x2c = category->Unk0x004dca10("CRLF", "~")->Unk0x004dd850().Text()[0];
    m_unk0x38 = category->Unk0x004dca10("FixedBlending", "1")->Unk0x004dd850().ToBool();
    m_unk0x39 = category->Unk0x004dca10("FixedColor", "1")->Unk0x004dd850().ToBool();
    m_unk0x3c = reinterpret_cast<CUnkMenuFonts*>(Unk0x00484500())->Unk0x00484510(category->Unk0x004dca10("Font", "ArialSmall")->Unk0x004dd850());
    m_unk0x40 = category->Unk0x004dca10("Lines", "1")->Unk0x004dd850().ToInt();
    m_unk0x44 = category->Unk0x004dca10("Scale", "100")->Unk0x004dd850().ToInt() * 0.01f;
    m_unk0x48 = category->Unk0x004dca10("Text", "DaviMenuText2")->Unk0x004dd850();
    m_unk0x4c = category->Unk0x004dca10("TextID", "-1")->Unk0x004dd850().ToInt();
    m_unk0x50 = category->Unk0x004dca10("WordWrap", "0")->Unk0x004dd850().ToBool();

    CUnk0x004dd880* color =
        reinterpret_cast<CUnk0x004dd880*>(category->Unk0x004dca10("Color", "255,255,255,255"));
    int count = reinterpret_cast<CDaviSettingInfo*>(color)->Unk0x004dd910();
    m_unk0x1c = CUnkTextColor(1.0f, 1.0f, 1.0f, 1.0f);
    if (count > 0) {
        m_unk0x1c.r = color->Unk0x004dd8b0(0) * (1.0f / 255.0f);
    }
    if (count > 1) {
        m_unk0x1c.g = color->Unk0x004dd8b0(1) * (1.0f / 255.0f);
    }
    if (count > 2) {
        m_unk0x1c.b = color->Unk0x004dd8b0(2) * (1.0f / 255.0f);
    }
    if (count > 3) {
        m_unk0x1c.a = color->Unk0x004dd8b0(3) * (1.0f / 255.0f);
    }

    CUnk0x004dd880* spacing = reinterpret_cast<CUnk0x004dd880*>(category->Unk0x004dca10("CharSpacing", "0,0"));
    int spacingCount = reinterpret_cast<CDaviSettingInfo*>(spacing)->Unk0x004dd910();
    m_unk0x10 = CUnkTextOffset(0.0f, 0.0f);
    if (spacingCount > 0) {
        m_unk0x10.x = spacing->Unk0x004dd8b0(0) * 0.01f;
    }
    if (spacingCount > 1) {
        m_unk0x10.y = spacing->Unk0x004dd8b0(1) * 0.01f;
    }

    CUnk0x004dd880* displacement = reinterpret_cast<CUnk0x004dd880*>(category->Unk0x004dca10("Displacement", "0,0"));
    int displacementCount = reinterpret_cast<CDaviSettingInfo*>(displacement)->Unk0x004dd910();
    m_unk0x30 = CUnkTextOffset(0.0f, 0.0f);
    if (displacementCount > 0) {
        m_unk0x30.x = displacement->Unk0x004dd8b0(0) * 0.01f;
    }
    if (displacementCount > 1) {
        m_unk0x30.y = displacement->Unk0x004dd8b0(1) * 0.01f;
    }
    m_unk0x52 = true;
    m_unk0x51 = true;
}

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x00484510
CDaviRCPtr<CUnkMenuFont> CUnkMenuFonts::Unk0x00484510(const DaviString& p_name)
{
    CDaviRCPtr<CUnkMenuFont> font = Find(p_name);
    if (!font.Get()) {
        font = Find(DaviString("deffont"));
    }
    return font;
}

int Unk0x004dec40(const char* p_text, char p_separator);

// FUNCTION: KNIGHTRIDER 0x004dd910
unsigned int CDaviSettingInfo::Unk0x004dd910()
{
    const char* values = strchr(*reinterpret_cast<char**>(this) + 6, '=') + 1;
    return Unk0x004dec40(values, ',');
}
#pragma auto_inline(on)
