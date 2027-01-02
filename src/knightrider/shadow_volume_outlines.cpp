// Makes a piece of each outline of a shadow volume and splits it against the pieces that are there already. The class
// name is the game's (from its RTTI); the other names are ours. LIKELY, from what 0x00608430 does with the results of
// 0x00607b00: that function gives the parts of a piece that lie outside another one.

struct CUnkOutlinePoint {
    CUnkOutlinePoint() {}

    float m_x;
    float m_y;
    float m_z;
};

class CUnkPooledCopy {
public:
    void Unk0x00607a00(void* p_points, int p_count, int p_unk); // leaf_methods_three.cpp
    void Unk0x00607970();

    void* m_source;  // 0x00
    void* m_entries; // 0x04
};

struct CUnkMeshList;

class CUnkPooledCopySet {
public:
    void Unk0x00607b00(CUnkMeshList* p_list, CUnkPooledCopy** p_copies, int* p_index, int p_unk); // pooled_copy_set.cpp
};

class CLeaf0x00602d70 {
public:
    static void Unk0x006071a0(); // empties the pools; tiny_forwards.cpp
};

CUnkPooledCopy* Unk0x00607170(); // pooled_copy_set.cpp

void Unk0x004cbac0(int p_value); // empty; deleting_destructors2.cpp

// Empties a piece.
// Does not match yet: only the name of the empty function at 0x004cbac0, which deleting_destructors.cpp has as a
// destructor.
#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x00607970
void CUnkPooledCopy::Unk0x00607970()
{
    Unk0x004cbac0(reinterpret_cast<int>(m_source));
    m_source = 0;
    Unk0x004cbac0(reinterpret_cast<int>(m_entries));
    m_entries = 0;
}

// FUNCTION: KNIGHTRIDER 0x00607190
void Unk0x00607190(CUnkPooledCopy* p_piece)
{
    p_piece->Unk0x00607970();
}
#pragma auto_inline(on)

// The pieces made so far.
// GLOBAL: KNIGHTRIDER 0x00674b30
CUnkPooledCopy* g_unk0x00674b30[256];

// GLOBAL: KNIGHTRIDER 0x0067575c
int g_unk0x0067575c;

class CUnkEdgeMaker {
public:
    // The points of the outlines: each outline ends with a null, and the row of outlines too.
    CUnkOutlinePoint** Unk0x00605f90(const CUnkOutlinePoint& p_light); // shadow_edge_maker.cpp
};

class CDaviNiDynamicShadowVolume {
public:
    void Unk0x00608430();

    char m_unk0x00[0x74];
    CUnkOutlinePoint m_light;   // 0x74
    char m_unk0x80[0xa0 - 0x80];
    CUnkEdgeMaker* m_maker;     // 0xa0
};

// FUNCTION: KNIGHTRIDER 0x00608430
void CDaviNiDynamicShadowVolume::Unk0x00608430()
{
    CUnkOutlinePoint** outline = m_maker->Unk0x00605f90(m_light);
    for (int i = 0; i < g_unk0x0067575c; i++) {
        Unk0x00607190(g_unk0x00674b30[i]);
    }
    g_unk0x0067575c = 0;
    CLeaf0x00602d70::Unk0x006071a0();

    while (*outline) {
        CUnkOutlinePoint points[30];
        int count = 0;
        while (*outline) {
            points[count] = **outline;
            outline++;
            count++;
        }
        outline++;

        CUnkPooledCopy* piece = Unk0x00607170();
        piece->Unk0x00607a00(points, count - 1, reinterpret_cast<int>(&m_light));
        if (g_unk0x0067575c == 0) {
            g_unk0x00674b30[0] = piece;
            g_unk0x0067575c = 1;
        }
        else {
            CUnkPooledCopy* pieces[256];
            CUnkPooledCopy* added[256];
            pieces[0] = piece;
            int pieceCount = 1;
            int addedCount = 0;
            for (int j = 0; j < g_unk0x0067575c; j++) {
                for (int k = 0; k < pieceCount; k++) {
                    reinterpret_cast<CUnkPooledCopySet*>(pieces[k])->Unk0x00607b00(
                        reinterpret_cast<CUnkMeshList*>(g_unk0x00674b30[j]), added, &addedCount,
                        reinterpret_cast<int>(&m_light));
                    Unk0x00607190(pieces[k]);
                    pieces[k] = 0;
                }
                pieceCount = 0;
            }
            for (int n = 0; n < addedCount; n++) {
                g_unk0x00674b30[g_unk0x0067575c++] = added[n];
            }
        }
    }
}
