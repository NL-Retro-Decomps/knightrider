// Looking up a saved file in the folders of its prefix. All names are ours.

#include "global_lists.h"

#include <io.h>
#include <stdio.h>
#include <string.h>

void Unk0x00481e70(const char* p_path, char* p_drive, char* p_folder, char* p_name, char* p_extension);
int Unk0x00480f60(const char* p_name);                  // small_arrays.cpp: the place of a prefix
void Unk0x004816e0(int p_error, const char* p_message); // save_file_sizes.cpp

extern CUnkOwnedEntries g_unk0x0065a730;

struct CUnkNumberedFolder {
    const char* m_folder; // 0x00
    int m_first;          // 0x04
    int m_second;         // 0x08
};

struct CUnkPrefixEntry {
    const char* m_name;            // 0x00
    CUnkNumberedFolder* m_folders; // 0x04
    int m_count;                   // 0x08
    int m_capacity;
};

// FUNCTION: KNIGHTRIDER 0x004815d0
bool Unk0x004815d0(const char* p_path, char* p_found, unsigned int p_size)
{
    char extension[16];
    char name[64];
    char drive[64];
    char result[256];
    char folder[256];
    Unk0x00481e70(p_path, drive, folder, name, extension);
    int index = Unk0x00480f60(drive);
    if (index < 0) {
        Unk0x004816e0(-2, "Prefix not defined.");
        return false;
    }
    CUnkPrefixEntry* entry = &reinterpret_cast<CUnkPrefixEntry*>(g_unk0x0065a730.m_items)[index];
    int count = entry->m_count;
    for (int i = 0; i < count; i++) {
        CUnkNumberedFolder* folders = entry->m_folders;
        CUnkNumberedFolder* item = i + folders;
        if (!item->m_first && !item->m_second) {
            sprintf(result, "%s%s%s%s", item->m_folder, folder, name, extension);
            if (!_access(result, 0)) {
                strncpy(p_found, result, p_size);
                Unk0x004816e0(0, "");
                return true;
            }
        }
    }
    Unk0x004816e0(0, "");
    return false;
}
