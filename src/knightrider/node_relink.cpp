// Turns the links between the nodes of a row into numbers and back, so that each node points at the one that
// pointed at it. The names are ours.

#include "davi_array.h"

#pragma auto_inline(off)

struct CUnkLinkedNode {
    int m_unk0x00;
    int m_index; // 0x04
    int m_unk0x08;
    CUnkLinkedNode* m_first;  // 0x0c
    CUnkLinkedNode* m_second; // 0x10
    CUnkLinkedNode* m_third;  // 0x14
    CUnkLinkedNode* m_fourth; // 0x18
};

struct CUnkNodeLinks {
    int m_first;
    int m_third;
    int m_second;
    int m_fourth;
};

class CUnkNodeRow {
public:
    void Unk0x004b1480();

    char m_unk0x00[0x08];
    CUnkLinkedNode** m_nodes; // 0x08
    int m_count;              // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x004b1480
void CUnkNodeRow::Unk0x004b1480()
{
    int count = m_count;
    CUnkNodeLinks* links = (CUnkNodeLinks*) operator new(count * sizeof(CUnkNodeLinks));
    for (int i = 0; i < count; i++) {
        CUnkLinkedNode* node = m_nodes[i];
        links[i].m_third = node->m_third ? node->m_third->m_index : -1;
        links[i].m_second = node->m_second ? node->m_second->m_index : -1;
        links[i].m_first = node->m_first ? node->m_first->m_index : -1;
        links[i].m_fourth = node->m_fourth ? node->m_fourth->m_index : -1;
        node->m_third = 0;
        node->m_second = 0;
        node->m_first = 0;
        node->m_fourth = 0;
    }
    for (int j = 0; j < count; j++) {
        CUnkLinkedNode* node = m_nodes[j];
        if (links[j].m_third >= 0) {
            m_nodes[links[j].m_third]->m_third = node;
        }
        if (links[j].m_second >= 0) {
            m_nodes[links[j].m_second]->m_second = node;
        }
        if (links[j].m_first >= 0) {
            m_nodes[links[j].m_first]->m_first = node;
        }
        if (links[j].m_fourth >= 0) {
            m_nodes[links[j].m_fourth]->m_fourth = node;
        }
    }
    operator delete(links);
}
