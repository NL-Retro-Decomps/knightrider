// Updating three lists and dropping what has ended. The names are ours.

#include "davi_array.h"

class CDaviIniFile;

// Removing from the first list is not put in place: the linker shares it with other arrays of pointers.
template <>
void DaviArray<CDaviIniFile*>::Remove(int p_index, int p_count);

class CUnkTimed {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Update(int p_time);

    char m_unk0x04[8];
    bool m_alive; // 0x0c
};

class CUnkCallee0x004d7860 {
public:
    void Unk0x004d7860(int p_time);

    char m_unk0x00[4];
    DaviArray<CDaviIniFile*> m_first; // 0x04
    DaviArray<CUnkTimed*> m_second; // 0x10
    DaviArray<CUnkTimed*> m_third;  // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x004d7860
void CUnkCallee0x004d7860::Unk0x004d7860(int p_time)
{
    int i;
    for (i = 0; i < m_first.Count(); i++) {
        CUnkTimed* item = reinterpret_cast<CUnkTimed*>(m_first[i]);
        item->Update(p_time);
        if (!item->m_alive) {
            void (DaviArray<CDaviIniFile*>::*remove)(int, int) = &DaviArray<CDaviIniFile*>::Remove;
            (m_first.*remove)(i, 1);
        }
    }
    for (i = 0; i < m_second.Count(); i++) {
        CUnkTimed* item = m_second[i];
        item->Update(p_time);
        if (!item->m_alive) {
            m_second.Remove(i, 1);
        }
    }
    for (i = 0; i < m_third.Count();) {
        CUnkTimed* item = m_third[i];
        item->Update(p_time);
        if (!item->m_alive) {
            m_third.Remove(i, 1);
        }
        else {
            i++;
        }
    }
}
