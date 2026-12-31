// Takes the parts that are shown out of the scene. All names but DaviArray are ours.

#include "davi_array.h"

int Unk0x00484500();

struct CUnkShownPart {
    char m_unk0x00[0xe8];
    void* m_node;
};

class CUnkShownRow : public DaviArray<CUnkShownPart*> {
public:
    void Append(CUnkShownPart* const& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CUnkShownPart** items = (CUnkShownPart**) operator new(capacity * sizeof(CUnkShownPart*));
            CUnkShownPart** to = items;
            CUnkShownPart** end = m_items + m_count;
            for (CUnkShownPart** from = m_items; from != end; from++, to++) {
                new (to) CUnkShownPart*(*from);
            }
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CUnkShownPart*(p_item);
        m_count++;
    }
};

class CUnkSceneRoot {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6c();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7c();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8c();
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9c();
    virtual void Va0();
    virtual void Va4();
    virtual void Va8();
    virtual void Vac();
    virtual void Vb0();
    virtual void Vb4();
    virtual void Vb8();
    virtual void Vbc();
    virtual void Vc0();
    virtual void Vc4();
    virtual void Vc8();
    virtual void Vcc();
    virtual void Vd0();
    virtual void Vd4();
    virtual void Vd8();
    virtual void Vdc();
    virtual void Ve0();
    virtual void Ve4();
    virtual void Ve8(void* p_node);
};

struct CUnkScene {
    int m_unk0x00[3];
    CUnkSceneRoot* m_root;
};

class CUnk0x004e5240 {
public:
    int Unk0x004e5250();
    char m_unk0x00[0x88];
    CUnkShownRow m_free;
    DaviArray<CUnkShownPart*> m_used;
    int m_unk0xa0[4];
    int m_shown;
};

// Moves every used part back to the free ones, and gives how many there were.
// FUNCTION: KNIGHTRIDER 0x004e5250
int CUnk0x004e5240::Unk0x004e5250()
{
    int count = m_used.Count();
    for (int i = 0; i < m_used.Count(); i++) {
        CUnkShownPart* part = m_used[i];
        void* node = part->m_node;
        reinterpret_cast<CUnkScene*>(Unk0x00484500())->m_root->Ve8(node);
        m_free.Append(part);
        m_shown--;
    }
    m_used.Clear(false);
    return count;
}
