// A key that drives a value, a search for an index and a backward copy. The names are ours.

#pragma auto_inline(off)

#include "ini_file.h"

class CDaviInputManager {
public:
    bool Unk0x004c71a0(unsigned short p_unk1, unsigned short p_unk2);
    class CDaviInputDevice* Unk0x004c71f0(unsigned short p_unk1, int p_unk2);
};

class CUnkPairList {
public:
    void Unk0x004c6920(int p_a, float p_b);
};

struct CUnkApplicationInput {
    char m_unk0x00[0x7c];
    CDaviInputManager m_input; // 0x7c
};

int Unk0x00484500();

extern const unsigned short g_unk0x006133fc;

// GLOBAL: KNIGHTRIDER 0x00616a40
int g_unk0x00616a40 = 1058642330;

class CUnkKeyedForm {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual float Unk0xb0();

    void Unk0x0053ea30();
};

// FUNCTION: KNIGHTRIDER 0x0053ea30
void CUnkKeyedForm::Unk0x0053ea30()
{
    CDaviInputManager* input = &reinterpret_cast<CUnkApplicationInput*>(Unk0x00484500())->m_input;
    if (input->Unk0x004c71a0(g_unk0x006133fc, 0)) {
        CUnkPairList* list = reinterpret_cast<CUnkPairList*>(input->Unk0x004c71f0(g_unk0x006133fc, 0));
        list->Unk0x004c6920(g_unk0x00616a40, Unk0xb0());
    }
}

struct CUnkTimeItem {
    char m_unk0x00[0xc];
    unsigned int m_time; // 0x0c
};

class CUnkTimeList {
public:
    bool Unk0x005319f0(int p_key, int p_time, int* p_found);
    bool Unk0x005319b0(unsigned int p_time, int* p_index);

    char m_unk0x00[8];
    CUnkTimeItem** m_items; // 0x08
    int m_count;            // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x005319b0
bool CUnkTimeList::Unk0x005319b0(unsigned int p_time, int* p_index)
{
    *p_index = m_count;
    for (int i = 0; i < m_count; i++) {
        if (p_time > m_items[i]->m_time) {
            *p_index = i;
        }
    }
    return *p_index < m_count;
}

struct CUnkSixValues {
    void operator=(const CUnkSixValues& p_other)
    {
        m_unk0x00 = p_other.m_unk0x00;
        m_unk0x04 = p_other.m_unk0x04;
        m_unk0x08 = p_other.m_unk0x08;
        m_unk0x0c = p_other.m_unk0x0c;
        m_unk0x10 = p_other.m_unk0x10;
        m_unk0x14 = p_other.m_unk0x14;
    }

    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
};

// FUNCTION: KNIGHTRIDER 0x004dfa30
void Unk0x004dfa30(CUnkSixValues* p_first, CUnkSixValues* p_last, CUnkSixValues* p_end)
{
    while (p_first != p_last) {
        *--p_end = *--p_last;
    }
}

struct CUnkKeyed;

class CUnkKeyedList {
public:
    CUnkKeyed* Unk0x00531ee0(int p_key); // leaf_methods_five.cpp
};

// Looks up the list of times and then the time in it. The linker folded the list's getter with
// CDaviIniFile::SectionCount.
class CUnkTimeTables {
public:
    bool Unk0x00531f20(unsigned int p_time);
    bool Unk0x00531f40(int p_key, unsigned int p_time);
    bool Unk0x00531f60(int p_key, int p_time);
};

// FUNCTION: KNIGHTRIDER 0x00531f20
bool CUnkTimeTables::Unk0x00531f20(unsigned int p_time)
{
    return reinterpret_cast<CUnkTimeList*>(reinterpret_cast<const CDaviIniFile*>(this)->SectionCount())
        ->Unk0x005319b0(p_time, reinterpret_cast<int*>(&p_time));
}

// FUNCTION: KNIGHTRIDER 0x00531f40
bool CUnkTimeTables::Unk0x00531f40(int p_key, unsigned int p_time)
{
    return reinterpret_cast<CUnkTimeList*>(reinterpret_cast<CUnkKeyedList*>(this)->Unk0x00531ee0(p_key))
        ->Unk0x005319b0(p_time, reinterpret_cast<int*>(&p_time));
}

// STUB: KNIGHTRIDER 0x005319f0
bool CUnkTimeList::Unk0x005319f0(int p_key, int p_time, int* p_found)
{
    return false;
}

// FUNCTION: KNIGHTRIDER 0x00531f60
bool CUnkTimeTables::Unk0x00531f60(int p_key, int p_time)
{
    return reinterpret_cast<CUnkTimeList*>(reinterpret_cast<const CDaviIniFile*>(this)->SectionCount())
        ->Unk0x005319f0(p_key, p_time, &p_time);
}

class CUnkShownList {
public:
    void Unk0x004c6950(bool p_shown); // tiny_methods.cpp
};

class CRaceMenuState {
public:
    void Unk0x0051ca60();
};

extern const unsigned short g_unk0x00613400;

class CUnkKeyedState {
public:
    void Unk0x0053c2d0();

    char m_unk0x00[0x50];
    CDaviRCPtr<CDaviRC> m_unk0x50; // 0x50
};

// Hides what the keys show and leaves the state.
// FUNCTION: KNIGHTRIDER 0x0053c2d0
void CUnkKeyedState::Unk0x0053c2d0()
{
    CDaviInputManager* input = &reinterpret_cast<CUnkApplicationInput*>(Unk0x00484500())->m_input;
    if (input->Unk0x004c71a0(g_unk0x006133fc, 0)) {
        reinterpret_cast<CUnkShownList*>(input->Unk0x004c71f0(g_unk0x006133fc, 0))->Unk0x004c6950(false);
    }
    for (int i = 0; i < 2; i++) {
        if (input->Unk0x004c71a0(g_unk0x00613400, i)) {
            reinterpret_cast<CUnkShownList*>(input->Unk0x004c71f0(g_unk0x00613400, i))->Unk0x004c6950(false);
        }
    }
    m_unk0x50 = 0;
    reinterpret_cast<CRaceMenuState*>(this)->Unk0x0051ca60();
}
