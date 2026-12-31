// The control of a row of a form, when it is a placeholder of a menu. It has the shape of the two functions in
// form_row_controls.cpp. The names are ours.

#include "button_form.h"

class CUnk0x0051e0a0;

extern CUnk0x0051e0a0 g_unk0x0065aa70;

// One row. Only the control at its start is used here.
class CUnkItemRow {
public:
    CUnkControl* m_control; // 0x00
    char m_unk0x04[0x10];   // 0x04
};

static __forceinline bool IsPlaceholder(CUnkControl* p_control)
{
    for (const CUnkTypeRecord* type = p_control->GetType(); type; type = type->m_base) {
        if (type == reinterpret_cast<const CUnkTypeRecord*>(&g_unk0x0065aa70)) {
            return true;
        }
    }
    return false;
}

static __forceinline CUnkFormItem* CastPlaceholder(CUnkControl* p_control)
{
    if (!p_control) {
        return 0;
    }
    return reinterpret_cast<CUnkFormItem*>(IsPlaceholder(p_control) ? p_control : 0);
}

// FUNCTION: KNIGHTRIDER 0x00545da0
CUnkFormItem* CUnkButtonForm::Unk0x00545da0(int p_index)
{
    CUnkItemRow* rows = reinterpret_cast<CUnkItemRow*>(reinterpret_cast<char*>(this) + 0x310);
    switch (p_index) {
    case 0:
        return CastPlaceholder(rows[0].m_control);
    case 1:
        return CastPlaceholder(rows[1].m_control);
    case 2:
        return CastPlaceholder(rows[2].m_control);
    case 3:
        return CastPlaceholder(rows[3].m_control);
    case 4:
        return CastPlaceholder(rows[4].m_control);
    case 5:
        return CastPlaceholder(rows[5].m_control);
    case 6:
        return CastPlaceholder(rows[6].m_control);
    case 7:
        return CastPlaceholder(rows[7].m_control);
    case 8:
        return CastPlaceholder(rows[8].m_control);
    case 9:
        return CastPlaceholder(rows[9].m_control);
    case 10:
        return CastPlaceholder(rows[10].m_control);
    case 11:
        return CastPlaceholder(rows[11].m_control);
    case 12:
        return CastPlaceholder(rows[12].m_control);
    case 13:
        return CastPlaceholder(rows[13].m_control);
    case 14:
        return CastPlaceholder(rows[14].m_control);
    default:
        return 0;
    }
}
