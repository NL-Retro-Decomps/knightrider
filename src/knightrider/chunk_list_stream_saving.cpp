// Saving the list of chunks to a stream. NiDaviChunkListStreamable is the game's name (from its RTTI); the others are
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

// Ten bytes, all of them saved.
struct CUnkChunkPart {
    short m_unk0x00;
    short m_unk0x02;
    short m_unk0x04;
    char m_unk0x06;
    char m_unk0x07;
    char m_unk0x08;
    char m_unk0x09;
};

struct CUnkChunkParts {
    int Count() const { return m_count; }

    int m_unk0x00[2];
    CUnkChunkPart* m_items; // 0x08
    int m_count;            // 0x0c
};

struct CUnkChunkPlace {
    float m_x, m_y, m_z;
};

struct CUnkChunkRow {
    int PartCount() const { return !m_parts ? 0 : m_parts->Count(); }

    int m_unk0x00;
    CUnkChunkPlace m_place;  // 0x04
    int m_unk0x10;
    CUnkChunkParts* m_parts; // 0x14
};

class NiDaviChunkListStreamable {
public:
    void Unk0x004b1b30(CUnkArchive* p_archive);

    char m_unk0x00[0xe0];
    CUnkChunkRow* m_rows; // 0xe0
    int m_count;          // 0xe4
};

// FUNCTION: KNIGHTRIDER 0x004b1b30
void NiDaviChunkListStreamable::Unk0x004b1b30(CUnkArchive* p_archive)
{
    reinterpret_cast<CUnkTextSaver*>(this)->Unk0x0056c4a0(p_archive);
    int version = -4;
    p_archive->m_output->Write(&version, 4);
    int count = m_count;
    p_archive->m_output->Write(&count, 4);
    for (int i = 0; i < count; i++) {
        CUnkChunkRow& row = m_rows[i];
        p_archive->m_output->Write(&row.m_place, sizeof(CUnkChunkPlace));
        int parts = row.PartCount();
        p_archive->m_output->Write(&parts, 4);
        for (int j = 0; j < parts; j++) {
            CUnkChunkPart& part = row.m_parts->m_items[j];
            p_archive->m_output->Write(&part.m_unk0x00, 2);
            p_archive->m_output->Write(&part.m_unk0x02, 2);
            p_archive->m_output->Write(&part.m_unk0x04, 2);
            p_archive->m_output->Write(&part.m_unk0x06, 1);
            p_archive->m_output->Write(&part.m_unk0x07, 1);
            p_archive->m_output->Write(&part.m_unk0x08, 1);
            p_archive->m_output->Write(&part.m_unk0x09, 1);
        }
    }
}
