// The table of open files, which is emptied before main; save_file_sizes.cpp uses it. The names are ours.

// The original reaches this initializer through a jump of its own (0x00480de0).
#pragma auto_inline(off)

struct CUnkTableSlot {
    CUnkTableSlot()
    {
        m_id = -1;
        m_first = 0;
        m_second = 0;
    }

    int m_kind;   // 0x00
    int m_id;     // 0x04
    int m_first;  // 0x08
    int m_second; // 0x0c
};

// SYNTHETIC: KNIGHTRIDER 0x00480df0
// $CRT_CPP_Initializer

// GLOBAL: KNIGHTRIDER 0x0065a530
// g_unk0x0065a530
CUnkTableSlot g_unk0x0065a530[32];
