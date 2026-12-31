// An object whose constructor does nothing, so that the function that the program runs for it before main is empty. The
// names are ours, and which object it is, is not known.

#pragma auto_inline(off)

struct CUnkNothing {
    CUnkNothing() {}

    int m_unk0x00;
};

// SYNTHETIC: KNIGHTRIDER 0x00602b40
// $CRT_CPP_Initializer

CUnkNothing g_nothing;
