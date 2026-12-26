// Between CDaviMemoryCardPC::CSaveGamePC and C2DShape. The names are ours.

class IntList {
public:
    int Get(int p_index);

private:
    char m_unk0x00[0x1c];
    int m_count;  // 0x1c
    int* m_items; // 0x20
};

// FUNCTION: KNIGHTRIDER 0x004821e0
int IntList::Get(int p_index)
{
    if (p_index >= 0 && p_index < m_count) {
        return m_items[p_index];
    }
    return -1;
}
