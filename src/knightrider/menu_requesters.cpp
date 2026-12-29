// Registers the two requesters of the application menu. CAppMenuManager and the requester type names are the
// game's (from its RTTI); members and the functions are ours.

#include "davi_string.h"

class CUnkRegistered;

class CUnkRegistry {
public:
    void Unk0x0051c210(int p_value, CUnkRegistered* p_item, const DaviString& p_name, bool p_flag);
};

// Only the size and the constructors are needed here.
class CFormTwoButtonRequesterType {
public:
    CFormTwoButtonRequesterType(void* p_unk);

    char m_unk0x00[0x50];
};

class CFormButtonRequesterType {
public:
    CFormButtonRequesterType(void* p_unk);

    char m_unk0x00[0x50];
};

class CUnkRequesterMenu : public CUnkRegistry {
public:
    void Unk0x0053b310();

    char m_unk0x00[0x40];
    void* m_sounds; // 0x40
};

// FUNCTION: KNIGHTRIDER 0x0053b310
void CUnkRequesterMenu::Unk0x0053b310()
{
    void* sounds = m_sounds;
    Unk0x0051c210(0, reinterpret_cast<CUnkRegistered*>(new CFormTwoButtonRequesterType(sounds)), "M_ReqTwoBtn.nif", true);
    Unk0x0051c210(1, reinterpret_cast<CUnkRegistered*>(new CFormButtonRequesterType(sounds)), "M_ReqOneBtn.nif", true);
}
