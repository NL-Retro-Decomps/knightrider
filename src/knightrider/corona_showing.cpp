// A corona is given one of its four places for the camera that sees it. CDaviNiCorona is the game's name; the other
// names are ours.

#include "davi_string.h"

class CUnkPlainRef;
class CUnkHolderSlot;

class CUnkHolderPool {
public:
    CUnkHolderSlot* Unk0x00605de0(CUnkPlainRef* p_value, int p_extra); // ref_setters.cpp

    int m_frame; // 0x00

    int Frame() const { return m_frame; }
};

struct CUnkCoronaVector {
    float m_x;
    float m_y;
    float m_z;

    CUnkCoronaVector operator-(const CUnkCoronaVector& p_other) const
    {
        CUnkCoronaVector result;
        result.m_x = m_x - p_other.m_x;
        result.m_y = m_y - p_other.m_y;
        result.m_z = m_z - p_other.m_z;
        return result;
    }

    float Dot(const CUnkCoronaVector& p_other) const
    {
        return m_x * p_other.m_x + m_y * p_other.m_y + m_z * p_other.m_z;
    }
};

class CUnkHolderSlot {
public:
    int m_frame; // 0x00
    int m_unk0x04;
    void* m_camera; // 0x08
};

// The same code as the setting of a help text, so it goes by that name.
class CDaviSettingInfo {
public:
    void Unk0x004b9a60(const DaviString& p_help);
};

struct CUnkCoronaCamera {
    char m_unk0x00[0x84];
    CUnkCoronaVector m_place; // 0x84
    char m_unk0x90[0x130 - 0x90];
    CUnkCoronaVector m_ahead; // 0x130
};

class CDaviNiCorona {
public:
    void Unk0x005ff260(CUnkCoronaCamera* p_camera);

    void Show(CUnkCoronaCamera* p_camera)
    {
        reinterpret_cast<CDaviSettingInfo*>(this)->Unk0x004b9a60(*reinterpret_cast<const DaviString*>(p_camera));
    }

    char m_unk0x00[0x84];
    CUnkCoronaVector m_place; // 0x84
    char m_unk0x90[0xe0 - 0x90];
    CUnkHolderSlot* m_slots[4]; // 0xe0
    CUnkHolderPool* m_pool;     // 0xf0
    char m_unk0xf4[0x110 - 0xf4];
    float m_reach; // 0x110
    char m_unk0x114[0x16c - 0x114];
    bool m_on; // 0x16c
    char m_unk0x16d[0x174 - 0x16d];
    int m_frame; // 0x174
};

// FUNCTION: KNIGHTRIDER 0x005ff260
void CDaviNiCorona::Unk0x005ff260(CUnkCoronaCamera* p_camera)
{
    if (!m_on) {
        return;
    }
    m_frame = m_pool->Frame();
    CUnkCoronaVector away = m_place - p_camera->m_place;
    if (m_reach > 0.0f && m_reach * m_reach < away.Dot(away)) {
        Show(p_camera);
        return;
    }
    if (away.Dot(p_camera->m_ahead) >= 0.0f) {
        CUnkHolderSlot* slot = 0;
        for (int i = 0; i < 4; i++) {
            if (m_slots[i] && m_slots[i]->m_camera == p_camera) {
                slot = m_slots[i];
                break;
            }
        }
        if (slot && slot->m_frame == m_pool->m_frame) {
            Show(p_camera);
            return;
        }
        if (!slot) {
            for (unsigned int k = 0; k < 4; k++) {
                if (!m_slots[k]) {
                    m_slots[k] = m_pool->Unk0x00605de0(
                        reinterpret_cast<CUnkPlainRef*>(p_camera), reinterpret_cast<int>(this));
                    if (m_slots[k]) {
                        slot = m_slots[k];
                        break;
                    }
                }
            }
        }
        if (slot) {
            slot->m_frame = m_pool->m_frame;
        }
    }
    Show(p_camera);
}
