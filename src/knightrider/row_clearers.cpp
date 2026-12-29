// Emptying a row of counted pointers without giving back its memory. The class names and member names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CUnkRows0x00531840 {
public:
    void Unk0x00531840();

    char m_unk0x00[8];
    DaviArray<CDaviRCPtr<CDaviRC> > m_rows;
};

// FUNCTION: KNIGHTRIDER 0x00531840
void CUnkRows0x00531840::Unk0x00531840()
{
    m_rows.Clear(false);
}

class CUnkRows0x004d8890 {
public:
    bool Unk0x004d8890();

    DaviArray<CDaviRCPtr<CDaviRC> > m_rows;
};

// FUNCTION: KNIGHTRIDER 0x004d8890
bool CUnkRows0x004d8890::Unk0x004d8890()
{
    m_rows.Clear(false);
    return true;
}

class CUnkRows0x00485bf0 {
public:
    void Unk0x00485bf0();

    int m_unk0x00;
    int m_unk0x04;
    DaviArray<CDaviRCPtr<CDaviRC> > m_rows;
};

// FUNCTION: KNIGHTRIDER 0x00485bf0
void CUnkRows0x00485bf0::Unk0x00485bf0()
{
    m_rows.Clear(false);
    m_unk0x00 = 0;
}

class CUnkRows0x004d88e0 {
public:
    void Unk0x004d88e0();

    DaviArray<CDaviRCPtr<CDaviRC> > m_rows;
};

// FUNCTION: KNIGHTRIDER 0x004d88e0
void CUnkRows0x004d88e0::Unk0x004d88e0()
{
    m_rows.Clear(false);
}
