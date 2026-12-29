// The length of an open save file and a second function with the same shape, for files on disk and files inside an
// archive. The names are ours.

#include <io.h>

#pragma auto_inline(off)

class CUnkSaveArchive {
public:
    int Unk0x00481be0(int p_file, void* p_buffer, unsigned int p_count);
    long Unk0x00481cc0(int p_file, long p_offset, int p_origin);
    int Unk0x00481d70(int p_file);
    int Unk0x00481dd0(int p_file);
};

// The table of open files, as tiny_methods.cpp declares it: the kind of a slot lies before it.
struct CUnkTableSlot {
    int m_id;
    int m_first;
    int m_second;
    int m_unk0x0c;
};

extern CUnkTableSlot g_unk0x0065a534[32];

void Unk0x004816e0(int p_error, const char* p_message);

// FUNCTION: KNIGHTRIDER 0x00481240
long Unk0x00481240(int p_slot)
{
    if (p_slot >= 0 && p_slot <= 31 && g_unk0x0065a534[p_slot].m_id >= 0) {
        int file = g_unk0x0065a534[p_slot].m_id;
        CUnkSaveArchive* archive = reinterpret_cast<CUnkSaveArchive*>(g_unk0x0065a534[p_slot].m_first);
        switch (reinterpret_cast<int*>(g_unk0x0065a534)[p_slot * 4 - 1]) {
        case 0:
            return archive->Unk0x00481d70(file);
        case 1: {
            long here = _lseek(file, 0, 1);
            long size = _lseek(g_unk0x0065a534[p_slot].m_id, 0, 2);
            _lseek(g_unk0x0065a534[p_slot].m_id, here, 0);
            return size;
        }
        }
    }
    else {
        Unk0x004816e0(-6, "Invalid handle");
    }
    return -1;
}

// FUNCTION: KNIGHTRIDER 0x004812d0
long Unk0x004812d0(int p_slot)
{
    if (p_slot >= 0 && p_slot <= 31 && g_unk0x0065a534[p_slot].m_id >= 0) {
        int file = g_unk0x0065a534[p_slot].m_id;
        CUnkSaveArchive* archive = reinterpret_cast<CUnkSaveArchive*>(g_unk0x0065a534[p_slot].m_first);
        switch (reinterpret_cast<int*>(g_unk0x0065a534)[p_slot * 4 - 1]) {
        case 0:
            return archive->Unk0x00481dd0(file);
        case 1: {
            long here = _lseek(file, 0, 1);
            long size = _lseek(g_unk0x0065a534[p_slot].m_id, 0, 2);
            _lseek(g_unk0x0065a534[p_slot].m_id, here, 0);
            return size;
        }
        }
    }
    else {
        Unk0x004816e0(-6, "Invalid handle");
    }
    return -1;
}

// FUNCTION: KNIGHTRIDER 0x00481400
int Unk0x00481400(int p_slot, void* p_buffer, unsigned int p_count)
{
    if (p_slot >= 0 && p_slot <= 31 && g_unk0x0065a534[p_slot].m_id >= 0) {
        int file = g_unk0x0065a534[p_slot].m_id;
        CUnkSaveArchive* archive = reinterpret_cast<CUnkSaveArchive*>(g_unk0x0065a534[p_slot].m_first);
        switch (reinterpret_cast<int*>(g_unk0x0065a534)[p_slot * 4 - 1]) {
        default:
            Unk0x004816e0(-7, "FTP Client disabled on compile time");
            return -1;
        case 1:
            return _read(file, p_buffer, p_count);
        case 0: {
            int result = archive->Unk0x00481be0(file, p_buffer, p_count);
            if (result < 0) {
                Unk0x004816e0(-7, reinterpret_cast<char*>(archive) + 0xc);
                return -1;
            }
            return result;
        }
        }
    }
    else {
        Unk0x004816e0(-6, "Invalid handle");
    }
    return -1;
}

// FUNCTION: KNIGHTRIDER 0x00481530
long Unk0x00481530(int p_slot, long p_offset, int p_origin)
{
    if (p_slot >= 0 && p_slot <= 31 && g_unk0x0065a534[p_slot].m_id >= 0) {
        int file = g_unk0x0065a534[p_slot].m_id;
        CUnkSaveArchive* archive = reinterpret_cast<CUnkSaveArchive*>(g_unk0x0065a534[p_slot].m_first);
        switch (reinterpret_cast<int*>(g_unk0x0065a534)[p_slot * 4 - 1]) {
        default:
            Unk0x004816e0(-7, "FTP Client disabled on compile time");
            return -1;
        case 1:
            return _lseek(file, p_offset, p_origin);
        case 0: {
            long result = archive->Unk0x00481cc0(file, p_offset, p_origin);
            if (result < 0) {
                Unk0x004816e0(-7, reinterpret_cast<char*>(archive) + 0xc);
                return -1;
            }
            return result;
        }
        }
    }
    else {
        Unk0x004816e0(-6, "Invalid handle");
    }
    return -1;
}

// STUB: KNIGHTRIDER 0x004816e0
void Unk0x004816e0(int p_error, const char* p_message)
{
}

// STUB: KNIGHTRIDER 0x00481d70
int CUnkSaveArchive::Unk0x00481d70(int p_file)
{
    return 0;
}

// STUB: KNIGHTRIDER 0x00481dd0
int CUnkSaveArchive::Unk0x00481dd0(int p_file)
{
    return 0;
}

// STUB: KNIGHTRIDER 0x00481be0
int CUnkSaveArchive::Unk0x00481be0(int p_file, void* p_buffer, unsigned int p_count)
{
    return 0;
}

// STUB: KNIGHTRIDER 0x00481cc0
long CUnkSaveArchive::Unk0x00481cc0(int p_file, long p_offset, int p_origin)
{
    return 0;
}
