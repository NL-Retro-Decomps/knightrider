// A set of pooled copies is made, one for each mesh of a list, and the pool that gives them out. The names are ours.

struct CUnkPoolEntry16;

class CUnkPoolSource;

class CUnkPooledCopy {
public:
    void Unk0x006079d0(CUnkPoolSource* p_source, int p_unk); // leaf_methods_three.cpp

    CUnkPoolSource* m_source;   // 0x00
    CUnkPoolEntry16* m_entries; // 0x04
};

struct CUnkPair8 {
    int m_unk0x00;
    int m_unk0x04;
};

extern CUnkPair8 g_unk0x00674f30[256]; // static_arrays.cpp
extern int g_unk0x00675760;            // leaf_getters_100.cpp

// FUNCTION: KNIGHTRIDER 0x00607170
CUnkPooledCopy* Unk0x00607170()
{
    return reinterpret_cast<CUnkPooledCopy*>(&g_unk0x00674f30[g_unk0x00675760++]);
}

void Unk0x004cbac0(int p_value); // empty; deleting_destructors2.cpp

class CUnkPoolMaker {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void Unk0x0c(void* p_mesh, CUnkPoolSource** p_source, CUnkPoolMaker** p_next);
};

struct CUnkMeshEntry {
    char m_unk0x00[0x10];
};

struct CUnkMeshHeader {
    char m_unk0x00[0x0c];
    unsigned short m_count; // 0x0c
};

struct CUnkMeshList {
    CUnkMeshHeader* m_header; // 0x00
    CUnkMeshEntry* m_meshes;  // 0x04
};

class CUnkPooledCopySet {
public:
    void Unk0x00607b00(CUnkMeshList* p_list, CUnkPooledCopy** p_copies, int* p_index, int p_unk);

    CUnkPoolMaker* m_maker; // 0x00
};

// Does not match yet: the list, the set and the index are held in other registers.
// FUNCTION: KNIGHTRIDER 0x00607b00
void CUnkPooledCopySet::Unk0x00607b00(CUnkMeshList* p_list, CUnkPooledCopy** p_copies, int* p_index, int p_unk)
{
    int i = 0;
    if (p_list->m_header->m_count > 0) {
        do {
            CUnkPoolSource* source = 0;
            CUnkPoolMaker* next = 0;
            m_maker->Unk0x0c(&p_list->m_meshes[i], &source, &next);
            if (source) {
                p_copies[*p_index] = Unk0x00607170();
                p_copies[*p_index]->Unk0x006079d0(source, p_unk);
                (*p_index)++;
            }
            if (next && m_maker != next) {
                Unk0x004cbac0(reinterpret_cast<int>(m_maker));
                m_maker = next;
            }
            i++;
        } while (i < p_list->m_header->m_count);
    }
    else {
        m_maker = 0;
    }
}
