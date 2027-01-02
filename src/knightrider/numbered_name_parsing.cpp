// Reading the numbers that are written into the names of things. The names are ours.

#include "davi_string.h"

#include <stdlib.h>
#include <string.h>

DaviString Unk0x004bdf70(void* p_node); // small_forwards.cpp

struct CUnkVector {
    int m_x;
    int m_y;
    int m_z;
};

struct CUnkNamedPlace {
    char m_unk0x00[0x04];
    bool m_found;       // 0x04
    int m_number;       // 0x08
    bool m_placed;      // 0x0c
    CUnkVector m_place; // 0x10
    int m_count;        // 0x1c
    bool m_taken;       // 0x20
};

struct CUnkNodeAt {
    char m_unk0x00[0x50];
    CUnkVector m_place; // 0x50
};

// The last argument is not used: 0x004affb0, which calls this, gives a 0 for it.
// FUNCTION: KNIGHTRIDER 0x004ad3c0
bool Unk0x004ad3c0(const DaviString& p_name, int* p_channel, int* p_texture, int p_unk)
{
    char textureMark[] = "Tex";
    char channelMark[] = "Ch";
    if (p_channel) {
        *p_channel = -1;
    }
    if (p_texture) {
        *p_texture = -1;
    }
    int at = p_name.Find(textureMark, 0);
    if (at >= 0) {
        int texture = atoi(p_name.Text() + at + strlen(textureMark));
        if (texture >= 0 && texture <= 50) {
            int after = p_name.Find(channelMark, at);
            if (after > at) {
                int channel = atoi(p_name.Text() + after + strlen(channelMark));
                if (p_channel) {
                    *p_channel = channel;
                }
                if (p_texture) {
                    *p_texture = texture;
                }
                return true;
            }
        }
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x004ad4f0
bool Unk0x004ad4f0(CUnkNodeAt* p_node, CUnkNamedPlace* p_place)
{
    DaviString name = Unk0x004bdf70(p_node);
    char mark[] = "CHC";
    if (name.FindNoCase(mark, 0) == 0) {
        DaviString number = name.Mid(strlen(mark), -1);
        if (number.IsInt() && number.ToInt() >= 0 && number.ToInt() < 1000) {
            p_place->m_found = true;
            p_place->m_place = p_node->m_place;
            p_place->m_number = number.ToInt();
            p_place->m_count = 1;
            p_place->m_placed = true;
            p_place->m_taken = false;
            return true;
        }
    }
    p_place->m_found = false;
    return false;
}
