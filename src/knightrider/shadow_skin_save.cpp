// Saving the shadow skin to a stream. The class name is the game's (from its RTTI); members and the other names are
// ours.

class CUnkOutput {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void Write(const void* p_data, unsigned int p_size); // 0x0c
};

class CUnkArchive {
public:
    char m_unk0x00[0x4c];
    CUnkOutput* m_output; // 0x4c
};

class CUnkTextSaver {
public:
    void Unk0x0056c4a0(CUnkArchive* p_archive); // leaf_methods_three.cpp
};

struct CUnkSkinList {
    int m_unk0x00[2];
    int* m_items; // 0x08
    int m_count;  // 0x0c
};

struct CUnkSkinPoint {
    float x, y, z;
};

static inline void WriteNumber(CUnkArchive* p_archive, int p_value)
{
    p_archive->m_output->Write(&p_value, 4);
}

static inline void WriteList(CUnkArchive* p_archive, CUnkSkinList* p_list)
{
    unsigned int count = p_list->m_count;
    p_archive->m_output->Write(&count, 4);
    if (count > 0) {
        p_archive->m_output->Write(p_list->m_items, count * 4);
    }
}

class NiDaviShadowSkinStreamable {
public:
    void Unk0x004a93a0(CUnkArchive* p_archive);

    char m_unk0x00[0xe0];
    CUnkSkinPoint* m_points; // 0xe0
    int m_pointCount;        // 0xe4
    int m_unk0xe8;
    CUnkSkinList** m_first;  // 0xec
    unsigned int m_count;    // 0xf0
    int m_unk0xf4;
    CUnkSkinList** m_second; // 0xf8
};

// FUNCTION: KNIGHTRIDER 0x004a93a0
void NiDaviShadowSkinStreamable::Unk0x004a93a0(CUnkArchive* p_archive)
{
    reinterpret_cast<CUnkTextSaver*>(this)->Unk0x0056c4a0(p_archive);
    WriteNumber(p_archive, 100);
    WriteNumber(p_archive, m_pointCount);
    p_archive->m_output->Write(m_points, m_pointCount * sizeof(CUnkSkinPoint));
    WriteNumber(p_archive, m_count);
    for (unsigned int i = 0; i < m_count; i++) {
        WriteList(p_archive, m_first[i]);
        WriteList(p_archive, m_second[i]);
    }
    WriteNumber(p_archive, 100);
}
