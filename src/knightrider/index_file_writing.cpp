// Writing the index file of an open archive. The names are ours.

#include <stdio.h>
#include <string.h>

int Unk0x00481fd0(const char* p_path, int p_mode);                                    // text_field.cpp
size_t Unk0x00482040(const void* p_buffer, size_t p_size, size_t p_count, FILE* p_file); // crt_forwards.cpp
int Unk0x00482080(FILE* p_file);                                                      // sibling_shapes.cpp

// The message is kept under this name (crt_forwards.cpp).
class CUnkMessageHolder {
public:
    void Unk0x00481e30(const char* p_text);
};

class CUnkIndexContent {
public:
    virtual ~CUnkIndexContent();
    virtual int GetCount();
    virtual void Write(FILE* p_file);
};

struct CUnkIndexHeader {
    int m_version;
    char m_name[0x1c];
};

class CUnkIndexOwner {
public:
    int Unk0x00481980();

    CUnkIndexContent* m_content; // 0x000
    char m_unk0x004[0x20c - 4];
    char m_path[0x100]; // 0x20c
    bool m_changed;     // 0x30c
    int m_handle;       // 0x310
    int m_unk0x314;     // 0x314
};

// FUNCTION: KNIGHTRIDER 0x00481980
int CUnkIndexOwner::Unk0x00481980()
{
    if (m_handle != -1) {
        Unk0x00482080(reinterpret_cast<FILE*>(m_handle));
        m_handle = -1;
        if (m_changed && m_unk0x314) {
            FILE* file = reinterpret_cast<FILE*>(Unk0x00481fd0(m_path, 3));
            if (reinterpret_cast<int>(file) < 0) {
                reinterpret_cast<CUnkMessageHolder*>(this)->Unk0x00481e30("Could not create the index file.");
                return -6;
            }
            CUnkIndexHeader header;
            header.m_version = 0x113;
            memset(header.m_name, 0, sizeof(header.m_name));
            strcpy(header.m_name, "Davilex Games BV");
            Unk0x00482040(&header.m_version, 4, 1, file);
            Unk0x00482040(header.m_name, 1, 0x1c, file);
            int count = m_content->GetCount();
            Unk0x00482040(&count, 1, 2, file);
            m_content->Write(file);
            Unk0x00482080(file);
        }
        delete m_content;
        m_content = 0;
    }
    return 0;
}
