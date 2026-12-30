// Cutting a path into its drive, its folders, its name and its extension. The names are ours.

#include <string.h>

// FUNCTION: KNIGHTRIDER 0x00481e70
void Unk0x00481e70(const char* p_path, char* p_drive, char* p_folder, char* p_name, char* p_extension)
{
    const char* dot = 0;
    const char* colon = strchr(p_path, ':');
    if (colon) {
        int length = colon - p_path + 1;
        if (p_drive) {
            strncpy(p_drive, p_path, length);
            p_drive[length] = 0;
        }
        p_path += length;
    }
    else if (p_drive) {
        *p_drive = 0;
    }
    const char* after = 0;
    const char* at;
    for (at = p_path; *at; at++) {
        if (*at == '/' || *at == '\\') {
            after = at + 1;
        }
        else if (*at == '.') {
            dot = at;
        }
    }
    if (after) {
        if (p_folder) {
            int length = after - p_path < 0xff ? after - p_path : 0xff;
            strncpy(p_folder, p_path, length);
            p_folder[length] = 0;
        }
        p_path = after;
    }
    else if (p_folder) {
        *p_folder = 0;
    }
    if (dot && dot >= p_path) {
        if (p_name) {
            int length = dot - p_path < 0x3f ? dot - p_path : 0x3f;
            strncpy(p_name, p_path, length);
            p_name[length] = 0;
        }
        if (p_extension) {
            int length = at - dot < 0xf ? at - dot : 0xf;
            strncpy(p_extension, dot, length);
            p_extension[length] = 0;
        }
    }
    else {
        if (p_name) {
            int length = at - p_path < 0x3f ? at - p_path : 0x3f;
            strncpy(p_name, p_path, length);
            p_name[length] = 0;
        }
        if (p_extension) {
            *p_extension = 0;
        }
    }
}
