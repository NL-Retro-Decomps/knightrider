// The constructor of the object with sixteen rows (see sixteen_rows_destructor.cpp). The names are ours. The linker
// kept one copy of the constructor of an empty row, so the rows carry the name it has in memory_pool.cpp.

class MemoryBlock {
public:
    MemoryBlock();

    void* m_unk0x00[3];
};

class CUnkSixteenRowsStart {
public:
    CUnkSixteenRowsStart();

    void Set(int p_first, int p_second)
    {
        m_unk0xc8 = p_first;
        m_unk0xd0 = p_first;
        m_unk0xc0 = 0x5a;
        m_unk0xc4 = p_second;
        m_unk0xcc = p_second;
        m_unk0xd4 = 0xa;
    }

    MemoryBlock m_rows0; // 0x00
    MemoryBlock m_rows1; // 0x0c
    MemoryBlock m_rows2; // 0x18
    MemoryBlock m_rows3; // 0x24
    MemoryBlock m_rows4; // 0x30
    MemoryBlock m_rows5; // 0x3c
    MemoryBlock m_rows6; // 0x48
    MemoryBlock m_rows7; // 0x54
    MemoryBlock m_rows8; // 0x60
    MemoryBlock m_rows9; // 0x6c
    MemoryBlock m_rows10; // 0x78
    MemoryBlock m_rows11; // 0x84
    MemoryBlock m_rows12; // 0x90
    MemoryBlock m_rows13; // 0x9c
    MemoryBlock m_rows14; // 0xa8
    MemoryBlock m_rows15; // 0xb4
    int m_unk0xc0; // 0xc0
    int m_unk0xc4; // 0xc4
    int m_unk0xc8; // 0xc8
    int m_unk0xcc; // 0xcc
    int m_unk0xd0; // 0xd0
    int m_unk0xd4; // 0xd4
};

// FUNCTION: KNIGHTRIDER 0x004d4c60
CUnkSixteenRowsStart::CUnkSixteenRowsStart()
{
    Set(0x19, 0x80);
}
