#ifndef FORM_CHOICE_CONTROLS_H
#define FORM_CHOICE_CONTROLS_H

// The controls in which the menu forms let the player choose, as the forms see them. CDaviGameObject and the names in
// the type records are the game's; the other names are ours.
//
// form_texts.h cannot be included next to this: there CDaviGameObject, the base of the controls, has the members of a
// carousel up to 0x43c (m_index, here m_position.m_shown). The offsets are the same in both, and in the other files that
// describe these controls.

#include "int_property.h"

// The type record of a class: its name and the record of its base.
class CUnk0x0051e0a0 {
public:
    const char* m_name;             // 0x00
    const CUnk0x0051e0a0* m_parent; // 0x04
};

extern CUnk0x0051e0a0 g_unk0x0065a938; // CDaviMenuControlEditGrid
extern CUnk0x0051e0a0 g_unk0x0065aa20; // CDaviMenuControlCarouselSimple
extern CUnk0x0051e0a0 g_unk0x0065aa78; // CDaviMenuControlSlider

class CDaviGameObject {
public:
    virtual void V00(), V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28(), V2c(), V30(), V34(),
        V38();
    virtual const CUnk0x0051e0a0* GetType() const; // vtable+0x3c

    bool IsKindOf(const CUnk0x0051e0a0* p_type) const; // form_controls_texts.cpp

    // The same, in place.
    bool IsKindOfHere(const CUnk0x0051e0a0* p_type) const
    {
        for (const CUnk0x0051e0a0* type = GetType(); type; type = type->m_parent) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }
};

// The first casts of a function call IsKindOf and the later ones have its loop in place, as in form_row_controls.cpp.
// How the source was written to get both is not known; two casts give the same code. The number of calls differs: 4 in
// 0x00542c40, 3 in 0x0054b270 and 0x0054d150, 1 in 0x0054d3a0 and none in 0x00548990, which has every loop in place.
inline CDaviGameObject* CastControlByCall(const CUnk0x0051e0a0* p_type, CDaviGameObject* p_object)
{
    return p_object ? (p_object->IsKindOf(p_type) ? p_object : 0) : 0;
}

inline CDaviGameObject* CastControl(const CUnk0x0051e0a0* p_type, CDaviGameObject* p_object)
{
    return p_object ? (p_object->IsKindOfHere(p_type) ? p_object : 0) : 0;
}

// A list of which one entry is shown.
class CUnkCarousel : public CDaviGameObject {
public:
    // Some places have the setting of the entry in place, others call it.
    void Choose(int p_index)
    {
        if (p_index >= 0 && p_index < m_count.m_shown) {
            m_position.Unk0x004a6ff0(p_index);
        }
    }

    void ChooseHere(int p_index)
    {
        if (p_index >= 0 && p_index < m_count.m_shown) {
            m_position.SetHere(p_index);
        }
    }

    void ChooseFirst()
    {
        if (m_count.m_shown > 0) {
            m_position.SetHere(0);
        }
    }

    char m_unk0x04[0x408 - 0x04];
    CUnkIntProperty m_position; // 0x408
    char m_unk0x440[0x478 - 0x440];
    CUnkIntProperty m_count; // 0x478
};

inline CUnkCarousel* CastCarousel(CDaviGameObject* p_object)
{
    return static_cast<CUnkCarousel*>(CastControl(&g_unk0x0065aa20, p_object));
}

inline CUnkCarousel* CastCarouselByCall(CDaviGameObject* p_object)
{
    return static_cast<CUnkCarousel*>(CastControlByCall(&g_unk0x0065aa20, p_object));
}

class CUnkSlider : public CDaviGameObject {
public:
    char m_unk0x04[0x404 - 0x04];
    int m_range;                // 0x404
    CUnkIntProperty m_position; // 0x408
};

inline CUnkSlider* CastSlider(CDaviGameObject* p_object)
{
    return static_cast<CUnkSlider*>(CastControl(&g_unk0x0065aa78, p_object));
}

inline CUnkSlider* CastSliderByCall(CDaviGameObject* p_object)
{
    return static_cast<CUnkSlider*>(CastControlByCall(&g_unk0x0065aa78, p_object));
}

// The virtuals of a form that are called here.
class CUnkFormSlots {
public:
    virtual void V00(), V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28(), V2c(), V30(), V34(),
        V38(), V3c(), V40(), V44(), V48(), V4c(), V50(), V54(), V58(), V5c(), V60(), V64(), V68(), V6c(), V70(),
        V74(), V78(), V7c(), V80(), V84(), V88();
    virtual void Unk0x8c(int p_unk); // vtable+0x8c
    virtual void V90(), V94(), V98(), V9c(), Va0(), Va4(), Va8(), Vac(), Vb0(), Vb4();
    virtual void Unk0xb8(); // vtable+0xb8
    virtual void Vbc(), Vc0(), Vc4(), Vc8(), Vcc(), Vd0(), Vd4(), Vd8(), Vdc(), Ve0(), Ve4(), Ve8();
    virtual void Unk0xec(int p_unk); // vtable+0xec
};

#endif
