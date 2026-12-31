// Between CDaviCameraController and CDaviCameraProperty. The names are ours.

#include <string.h>

#include "davi_rc.h"
#include "davi_string.h"

// FUNCTION: KNIGHTRIDER 0x0041e350
int CompareToValue(void* p_unused, int p_value, const int* p_other)
{
    if (*p_other > p_value) {
        return -1;
    }
    return *p_other < p_value;
}

typedef int (*CUnkCompare)(void* p_unused, int p_value, const int* p_other);

// The second order of the camera controller.
// Does not match yet: the original takes other registers.
// FUNCTION: KNIGHTRIDER 0x0041e370
int Unk0x0041e370(DaviString p_unused, DaviStringData* p_value, const DaviString* p_other)
{
    return strcmpi(p_value->Text(), p_other->Text());
}

// A sorted row: its storage, its order and a flag.
struct CUnkSortedRow {
    CUnkSortedRow() : m_unk0x00(0), m_unk0x04(0), m_unk0x08(0), m_unk0x0c(0), m_compare(CompareToValue), m_unk0x14(false)
    {
    }

    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    CUnkCompare m_compare; // 0x10
    bool m_unk0x14;
};

// VTABLE: KNIGHTRIDER 0x0060edf0
class CDaviCameraController : public CDaviRC {
public:
    CDaviCameraController(const DaviString& p_name);
    virtual ~CDaviCameraController();

    DaviString m_name;          // 0x08
    CUnkSortedRow m_unk0x0c;    // 0x0c
    CUnkSortedRow m_unk0x24;    // 0x24
    int m_unk0x3c;
    int m_unk0x40;
    int m_unk0x44;
    int m_unk0x48;
    int m_unk0x4c;
    int m_unk0x50;
    int m_unk0x54;
    CUnkCompare m_compare; // 0x58
    bool m_unk0x5c;
    char m_unk0x5d[3];
    bool m_unk0x60;
    bool m_unk0x61;
};

// FUNCTION: KNIGHTRIDER 0x0041dce0
CDaviCameraController::CDaviCameraController(const DaviString& p_name)
    : m_name(p_name), m_unk0x3c(0), m_unk0x40(0), m_unk0x44(0), m_unk0x48(0), m_unk0x4c(0), m_unk0x50(0),
      m_unk0x54(0), m_compare(reinterpret_cast<CUnkCompare>(Unk0x0041e370)), m_unk0x5c(true), m_unk0x60(false), m_unk0x61(true)
{
}
