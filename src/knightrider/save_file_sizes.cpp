// The length of an open save file and a second function with the same shape, for files on disk and files inside an
// archive. The names are ours.

#include <io.h>
#include <stdio.h>
#include <string.h>

#pragma auto_inline(off)

class CUnkSaveArchive {
public:
    int Unk0x00481b80(int p_file);
    int Unk0x00481be0(int p_file, void* p_buffer, unsigned int p_count);
    long Unk0x00481cc0(int p_file, long p_offset, int p_origin);
    int Unk0x00481d70(int p_file);
    int Unk0x00481aa0(const char* p_name);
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

// GLOBAL: KNIGHTRIDER 0x00638174
bool g_unk0x00638174 = true;

// Does not match yet: the original keeps the offset of the slot, not its address.
// FUNCTION: KNIGHTRIDER 0x00481360
int Unk0x00481360(int p_slot, const void* p_buffer, unsigned int p_count)
{
    if (!g_unk0x00638174) {
        Unk0x004816e0(-8, "Writing is not allowed.");
        return -1;
    }
    if (p_slot >= 0 && p_slot <= 31 && g_unk0x0065a534[p_slot].m_id >= 0) {
        if (reinterpret_cast<CUnkTableSlot*>(reinterpret_cast<int*>(g_unk0x0065a534) - 1)[p_slot].m_id == 1) {
            Unk0x004816e0(0, "");
            return _write(g_unk0x0065a534[p_slot].m_id, p_buffer, p_count);
        }
        Unk0x004816e0(-7, "Unsupported");
        return -1;
    }
    Unk0x004816e0(-6, "Invalid handle");
    return -1;
}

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

// GLOBAL: KNIGHTRIDER 0x0065a83c
int g_unk0x0065a83c;

// GLOBAL: KNIGHTRIDER 0x0065a73c
char g_unk0x0065a73c[0x100];

// Keeps the first text of an error.
// FUNCTION: KNIGHTRIDER 0x004816e0
void Unk0x004816e0(int p_error, const char* p_message)
{
    if (g_unk0x0065a83c != p_error) {
        strncpy(g_unk0x0065a73c, p_message, 0xff);
        g_unk0x0065a83c = p_error;
    }
}

class CUnkMessageHolder {
public:
    void Unk0x00481e30(const char* p_text); // crt_forwards.cpp
};

// From crt_forwards.cpp.
size_t Unk0x00482060(void* p_buffer, size_t p_size, size_t p_count, FILE* p_file);
int Unk0x00482090(FILE* p_file, long p_offset, int p_origin);
long Unk0x004820b0(FILE* p_file);

struct CUnkArchiveSlot {
    int m_used;  // 0x00
    int m_start; // 0x04
    int m_size; // 0x08
    int m_position; // 0x0c
};

struct CUnkArchiveState {
    char m_unk0x00[0x310];
    int m_image; // 0x310
    char m_unk0x314[0x31c - 0x314];
    CUnkArchiveSlot m_slots[32]; // 0x31c
};

// The game's classes of what an image holds (from its RTTI); their functions here are those of other classes.
class CDaviResourceItem {
public:
    virtual void Unk0x00();
};

class CDaviResourceFile : public CDaviResourceItem {};

// GLOBAL: KNIGHTRIDER 0x00638260
// ??_R0?AVCDaviResourceItem@@@8

// GLOBAL: KNIGHTRIDER 0x00638290
// ??_R0?AVCDaviResourceFile@@@8

class CUnkPathNode {
public:
    CUnkPathNode* Unk0x004820d0(const char* p_path, bool p_split); // path_finding.cpp
};

class CDaviIniFile {
public:
    int SectionCount() const; // ini_file.cpp: the same code serves here
};

class IntList {
public:
    int Get(int p_index); // int_list.cpp: the same code serves here
};

class CLeaf0x00481e50 {
public:
    int Unk0x00481e50(); // leaf_getters_100.cpp: a free slot
};

// Takes a free slot for the named file of the image.
// FUNCTION: KNIGHTRIDER 0x00481aa0
int CUnkSaveArchive::Unk0x00481aa0(const char* p_name)
{
    CUnkArchiveState* state = reinterpret_cast<CUnkArchiveState*>(this);
    if (state->m_image < 0) {
        reinterpret_cast<CUnkMessageHolder*>(this)->Unk0x00481e30("No image file loaded.");
        return -4;
    }
    int handle = reinterpret_cast<CLeaf0x00481e50*>(this)->Unk0x00481e50();
    if (handle < 0) {
        reinterpret_cast<CUnkMessageHolder*>(this)->Unk0x00481e30(
            "No free handles. Maximum number of open handles is 32.");
        return -12;
    }
    while (*p_name == '.' || *p_name == '\\' || *p_name == '/') {
        p_name++;
    }
    state->m_slots[handle].m_used = reinterpret_cast<int>(dynamic_cast<CDaviResourceFile*>(reinterpret_cast<CDaviResourceItem*>(
        (*reinterpret_cast<CUnkPathNode**>(this))->Unk0x004820d0(p_name, true))));
    if (!state->m_slots[handle].m_used) {
        reinterpret_cast<CUnkMessageHolder*>(this)->Unk0x00481e30("Item not found");
        return -10;
    }
    state->m_slots[handle].m_size = reinterpret_cast<CDaviIniFile*>(state->m_slots[handle].m_used)->SectionCount();
    state->m_slots[handle].m_start = reinterpret_cast<IntList*>(state->m_slots[handle].m_used)->Get(0);
    state->m_slots[handle].m_position = 0;
    return handle;
}

// FUNCTION: KNIGHTRIDER 0x00481b80
int CUnkSaveArchive::Unk0x00481b80(int p_file)
{
    CUnkArchiveState* state = reinterpret_cast<CUnkArchiveState*>(this);
    if (state->m_image < 0) {
        reinterpret_cast<CUnkMessageHolder*>(this)->Unk0x00481e30("No image file loaded.");
        return -4;
    }
    if (p_file >= 0 && p_file <= 31) {
        CUnkArchiveSlot* slot = &state->m_slots[p_file];
        if (slot->m_used) {
            slot->m_used = 0;
            return 0;
        }
    }
    reinterpret_cast<CUnkMessageHolder*>(this)->Unk0x00481e30("Invalid handle.");
    return -13;
}

// FUNCTION: KNIGHTRIDER 0x00481d70
int CUnkSaveArchive::Unk0x00481d70(int p_file)
{
    CUnkArchiveState* state = reinterpret_cast<CUnkArchiveState*>(this);
    if (state->m_image < 0) {
        reinterpret_cast<CUnkMessageHolder*>(this)->Unk0x00481e30("No image file loaded.");
        return -4;
    }
    if (p_file >= 0 && p_file <= 31 && state->m_slots[p_file].m_used) {
        return state->m_slots[p_file].m_size;
    }
    reinterpret_cast<CUnkMessageHolder*>(this)->Unk0x00481e30("Invalid handle.");
    return -13;
}

// The image library's close of an open file; only declared here.
class CUnkImageFile {
public:
    int Unk0x005bb8f0();
};

// FUNCTION: KNIGHTRIDER 0x00481dd0
int CUnkSaveArchive::Unk0x00481dd0(int p_file)
{
    CUnkArchiveState* state = reinterpret_cast<CUnkArchiveState*>(this);
    if (state->m_image < 0) {
        reinterpret_cast<CUnkMessageHolder*>(this)->Unk0x00481e30("No image file loaded.");
        return -4;
    }
    if (p_file >= 0 && p_file <= 31 && state->m_slots[p_file].m_used) {
        return reinterpret_cast<CUnkImageFile*>(state->m_slots[p_file].m_used)->Unk0x005bb8f0();
    }
    reinterpret_cast<CUnkMessageHolder*>(this)->Unk0x00481e30("Invalid handle.");
    return -13;
}

// FUNCTION: KNIGHTRIDER 0x00481be0
int CUnkSaveArchive::Unk0x00481be0(int p_file, void* p_buffer, unsigned int p_count)
{
    CUnkArchiveState* state = reinterpret_cast<CUnkArchiveState*>(this);
    if (state->m_image < 0) {
        reinterpret_cast<CUnkMessageHolder*>(this)->Unk0x00481e30("No image file loaded.");
        return -4;
    }
    if (p_file >= 0 && p_file <= 31) {
        if (state->m_slots[p_file].m_used) {
            if (state->m_slots[p_file].m_position >= state->m_slots[p_file].m_size) {
                return -11;
            }
            long offset = state->m_slots[p_file].m_start + state->m_slots[p_file].m_position;
            if (offset != Unk0x004820b0(reinterpret_cast<FILE*>(state->m_image))) {
                Unk0x00482090(reinterpret_cast<FILE*>(state->m_image), offset, 0);
            }
            int count = Unk0x00482060(p_buffer, 1, p_count, reinterpret_cast<FILE*>(state->m_image));
            state->m_slots[p_file].m_position += count;
            return count;
        }
    }
    reinterpret_cast<CUnkMessageHolder*>(this)->Unk0x00481e30("Invalid handle.");
    return -13;
}

// FUNCTION: KNIGHTRIDER 0x00481cc0
long CUnkSaveArchive::Unk0x00481cc0(int p_file, long p_offset, int p_origin)
{
    CUnkArchiveState* state = reinterpret_cast<CUnkArchiveState*>(this);
    if (state->m_image < 0) {
        reinterpret_cast<CUnkMessageHolder*>(this)->Unk0x00481e30("No image file loaded.");
        return -4;
    }
    if (p_file >= 0 && p_file <= 31) {
        if (state->m_slots[p_file].m_used) {
            int size = state->m_slots[p_file].m_size;
            switch (p_origin) {
            case 2:
                state->m_slots[p_file].m_position = p_offset + size;
                break;
            case 1:
                state->m_slots[p_file].m_position += p_offset;
                break;
            case 0:
                state->m_slots[p_file].m_position = p_offset;
                break;
            }
            if (state->m_slots[p_file].m_position < 0) {
                state->m_slots[p_file].m_position = 0;
            }
            if (state->m_slots[p_file].m_position > size) {
                state->m_slots[p_file].m_position = size;
            }
            return 0;
        }
    }
    reinterpret_cast<CUnkMessageHolder*>(this)->Unk0x00481e30("Invalid handle.");
    return -13;
}

// Closes the file of a slot and frees the slot.
// FUNCTION: KNIGHTRIDER 0x004814a0
int Unk0x004814a0(int p_slot)
{
    if (p_slot >= 0 && p_slot <= 31 && g_unk0x0065a534[p_slot].m_id >= 0) {
        int file = g_unk0x0065a534[p_slot].m_id;
        CUnkSaveArchive* archive = reinterpret_cast<CUnkSaveArchive*>(g_unk0x0065a534[p_slot].m_first);
        int result;
        switch (reinterpret_cast<int*>(g_unk0x0065a534)[p_slot * 4 - 1]) {
        case 1:
            result = _close(file);
            break;
        case 0:
            result = archive->Unk0x00481b80(file);
            if (result < 0) {
                Unk0x004816e0(-7, reinterpret_cast<const char*>(archive) + 0xc);
            }
            break;
        }
        g_unk0x0065a534[p_slot].m_id = -1;
        g_unk0x0065a534[p_slot].m_first = 0;
        return result;
    }
    Unk0x004816e0(-6, "Invalid handle");
    return -1;
}

