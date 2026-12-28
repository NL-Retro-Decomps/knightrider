// Two forms with a list of rows: each has a function that gives the control of a row, when it is a menu form.
// The names of the functions and of the members are ours.

#include "form_texts.h"

extern CUnk0x0051e0a0 g_unk0x0065a8a0;

// One row. Only the control at its start is used here.
class CUnkListRow {
public:
    CDaviGameObject* m_control; // 0x00
    char m_unk0x04[0x10];       // 0x04
};

// The first three rows call IsKindOf and the others have its loop in place. How the source was written to get
// both is not known; two casts give the same code.
static __forceinline bool IsMenuForm(CDaviGameObject* p_object)
{
    for (const CUnk0x0051e0a0* type = p_object->GetType(); type; type = type->m_parent) {
        if (type == &g_unk0x0065a8a0) {
            return true;
        }
    }
    return false;
}

static __forceinline CDaviGameObject* CastMenuForm(CDaviGameObject* p_object)
{
    return p_object ? (p_object->IsKindOf(&g_unk0x0065a8a0) ? p_object : 0) : 0;
}

static __forceinline CDaviGameObject* CastMenuFormInPlace(CDaviGameObject* p_object)
{
    return p_object ? (IsMenuForm(p_object) ? p_object : 0) : 0;
}

// FUNCTION: KNIGHTRIDER 0x005410b0
CDaviGameObject* CFormDebriefMission::Unk0x005410b0(int p_row)
{
    CUnkListRow* rows = reinterpret_cast<CUnkListRow*>(reinterpret_cast<char*>(this) + 0x324);
    switch (p_row) {
    case 1:
        return CastMenuForm(rows[1].m_control);
    case 2:
        return CastMenuForm(rows[2].m_control);
    case 3:
        return CastMenuFormInPlace(rows[3].m_control);
    case 4:
        return CastMenuFormInPlace(rows[4].m_control);
    case 5:
        return CastMenuFormInPlace(rows[5].m_control);
    case 6:
        return CastMenuFormInPlace(rows[6].m_control);
    case 7:
        return CastMenuFormInPlace(rows[7].m_control);
    case 8:
        return CastMenuFormInPlace(rows[8].m_control);
    case 9:
        return CastMenuFormInPlace(rows[9].m_control);
    case 10:
        return CastMenuFormInPlace(rows[10].m_control);
    case 11:
        return CastMenuFormInPlace(rows[11].m_control);
    case 12:
        return CastMenuFormInPlace(rows[12].m_control);
    case 13:
        return CastMenuFormInPlace(rows[13].m_control);
    case 14:
        return CastMenuFormInPlace(rows[14].m_control);
    case 15:
        return CastMenuFormInPlace(rows[15].m_control);
    case 16:
        return CastMenuFormInPlace(rows[16].m_control);
    case 17:
        return CastMenuFormInPlace(rows[17].m_control);
    case 0:
        p_row = 0;
    default:
        return CastMenuForm(rows[0].m_control);
    }
}

// FUNCTION: KNIGHTRIDER 0x00547830
CDaviGameObject* CFormSelectMission::Unk0x00547830(int p_row)
{
    CUnkListRow* rows = reinterpret_cast<CUnkListRow*>(reinterpret_cast<char*>(this) + 0x328);
    switch (p_row) {
    case 1:
        return CastMenuForm(rows[1].m_control);
    case 2:
        return CastMenuForm(rows[2].m_control);
    case 3:
        return CastMenuFormInPlace(rows[3].m_control);
    case 4:
        return CastMenuFormInPlace(rows[4].m_control);
    case 5:
        return CastMenuFormInPlace(rows[5].m_control);
    case 6:
        return CastMenuFormInPlace(rows[6].m_control);
    case 7:
        return CastMenuFormInPlace(rows[7].m_control);
    case 8:
        return CastMenuFormInPlace(rows[8].m_control);
    case 9:
        return CastMenuFormInPlace(rows[9].m_control);
    case 10:
        return CastMenuFormInPlace(rows[10].m_control);
    case 11:
        return CastMenuFormInPlace(rows[11].m_control);
    case 12:
        return CastMenuFormInPlace(rows[12].m_control);
    case 13:
        return CastMenuFormInPlace(rows[13].m_control);
    case 14:
        return CastMenuFormInPlace(rows[14].m_control);
    case 15:
        return CastMenuFormInPlace(rows[15].m_control);
    case 16:
        return CastMenuFormInPlace(rows[16].m_control);
    case 17:
        return CastMenuFormInPlace(rows[17].m_control);
    case 0:
        p_row = 0;
    default:
        return CastMenuForm(rows[0].m_control);
    }
}
