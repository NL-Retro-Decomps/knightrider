// Making the parts that the listed makers can make for this place. All names are ours.

#include "davi_array.h"

class CUnkPlacedPart {
public:
    virtual ~CUnkPlacedPart();
    virtual bool Unk0x04(void* p_first, void* p_second, unsigned short p_id, int p_index); // 0x04
    virtual void Unk0x08();                                                                // 0x08
};

class CUnkPartMaker {
public:
    virtual CUnkPlacedPart* Unk0x00(); // 0x00
};

struct CUnkPartEntry {
    unsigned short m_id;    // 0x00
    CUnkPartMaker* m_maker; // 0x04
};

class CUnkPartSet {
public:
    void Unk0x004c7020();

    int m_unk0x00;
    CUnkPartEntry* m_entries;           // 0x04
    int m_entryCount;                   // 0x08
    int m_unk0x0c;
    DaviArray<CUnkPlacedPart*> m_parts; // 0x10
    char m_unk0x1c[0x4c - 0x1c];
    void* m_second;                     // 0x4c
    void* m_first;                      // 0x50
};

// FUNCTION: KNIGHTRIDER 0x004c7020
void CUnkPartSet::Unk0x004c7020()
{
    int added = 0;
    int count = m_entryCount;
    for (int i = 0; i < count; i++) {
        CUnkPartEntry* entry = &m_entries[i];
        CUnkPlacedPart* part = entry->m_maker->Unk0x00();
        if (part) {
            if (part->Unk0x04(m_first, m_second, entry->m_id, added)) {
                m_parts.Add(part);
                added++;
            }
            else {
                part->Unk0x08();
                delete part;
            }
        }
    }
}
