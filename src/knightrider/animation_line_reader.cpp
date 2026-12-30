// Reading one animation from a line of a settings file: its name, and its first and last frame and frame rate.
// The names are ours.

#include "davi_setting.h"
#include "davi_string.h"

class CUnkSeparatedText {
public:
    CUnkSeparatedText(const DaviString& p_text); // sibling_shapes.cpp

    DaviString m_text;
    char m_separator;
};

class CUnkIniLine {
public:
    DaviString Unk0x004dd820() const; // leaf_methods_three.cpp
};

int Unk0x004dec40(const char* p_text, char p_separator);                  // tiny_methods2.cpp
int __cdecl Unk0x004dead0(const char* p_text, char p_separator, int p_unk); // small_families.cpp

class CUnkAnimationList {
public:
    void Unk0x00490b40(DaviString p_name, int p_first, int p_last, float p_duration); // list_makers_and_dispatch.cpp
};

class CUnk0x004a6b10 {
public:
    int Unk0x004a6b10(); // trivial_methods.cpp
};

class CUnkAnimationReader {
public:
    void Unk0x004a1100(CDaviSettingInfo* p_line);

    char m_unk0x00[0xc4];
    CUnk0x004a6b10 m_animations; // 0xc4
};

// FUNCTION: KNIGHTRIDER 0x004a1100
void CUnkAnimationReader::Unk0x004a1100(CDaviSettingInfo* p_line)
{
    DaviString name;
    float duration = 0.0f;
    name = reinterpret_cast<CUnkIniLine*>(p_line)->Unk0x004dd820();
    CUnkSeparatedText values(p_line->Unk0x004dd850());
    int count = Unk0x004dec40(values.m_text.Text(), values.m_separator);
    int first;
    int last;
    int rate;
    if (count > 0) {
        first = Unk0x004dead0(values.m_text.Text(), values.m_separator, 0);
        last = first;
    }
    if (count > 1) {
        last = Unk0x004dead0(values.m_text.Text(), values.m_separator, 1);
    }
    if (count > 2) {
        rate = Unk0x004dead0(values.m_text.Text(), values.m_separator, 2);
    }
    duration = rate * 0.001f;
    reinterpret_cast<CUnkAnimationList*>(m_animations.Unk0x004a6b10())->Unk0x00490b40(name, first, last, duration);
}
