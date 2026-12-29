// A small forward. The names are ours.

class CUnkFoundNode {
public:
    CUnkFoundNode* Unk0x0051bd60(int p_first, int p_second);
};

class CUnkNodeOwner0x0051c780 {
public:
    CUnkFoundNode* Unk0x0051c780(int p_first, int p_second);

    int m_unk0x00[2];
    CUnkFoundNode* m_root; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x0051c780
CUnkFoundNode* CUnkNodeOwner0x0051c780::Unk0x0051c780(int p_first, int p_second)
{
    if (m_root) {
        return m_root->Unk0x0051bd60(p_first, p_second);
    }
    return 0;
}
