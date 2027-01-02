// The voices of a sound are brought up to date. The names are ours.

struct CUnkVoicePlace {
    float m_x;
    float m_y;
    float m_z;
};

struct CUnkVoiceFollowed {
    char m_unk0x00[0x84];
    CUnkVoicePlace m_place; // 0x84
};

class CUnkPlayingVoice {
public:
    char m_unk0x00[0x14];
    float m_volume; // 0x14
    char m_unk0x18[0x20 - 0x18];
    CUnkVoicePlace m_place; // 0x20

    void Volume(float p_volume) { m_volume = p_volume; }
};

class CLeaf0x00602100 { // name guessed
public:
    void Unk0x00602100(); // leaf_getters_50.cpp
};

class CUnkPhase {
public:
    bool Unk0x00602190(); // leaf_methods_five.cpp
};

class CUnkFader {
public:
    void Unk0x00602110(float p_passed); // leaf_methods_three.cpp
};

class CUnkTwoChannels {
public:
    void Unk0x004baab0(); // leaf_methods_three.cpp
};

struct CUnkHeardPoint {
    char m_unk0x00[0x0c];
    int m_number; // 0x0c
    char m_unk0x10[5];
    bool m_on; // 0x15
};

class CUnkHeardShape {
public:
    bool Unk0x00602aa0(void* p_listener);
};

union CUnkHeardItem {
    CUnkHeardShape* m_shape;
    CUnkHeardPoint* m_point;
};

struct CUnkHeardNode {
    CUnkHeardItem m_item;  // 0x00
    CUnkHeardNode* m_next; // 0x04
};

struct CUnkHeardMaker {
    int m_time; // 0x00
    char m_unk0x04[0x20 - 4];
    CUnkHeardNode m_heard; // 0x20
    int m_unk0x28;         // 0x28
};

struct CUnkHeardSlot {
    CUnkPlayingVoice* m_voice;     // 0x00
    CUnkVoiceFollowed* m_followed; // 0x04
    int m_time;                    // 0x08
};

class CUnkTwoVoices {
public:
    void Unk0x004ba9d0(void* p_sound, int p_number); // two_voice_starting.cpp
    void Unk0x004ba8c0(void* p_sound, float p_passed);

    char m_unk0x00[0x0c];
    CUnkHeardMaker* m_maker; // 0x0c
    void* m_listener;        // 0x10
    char m_unk0x14[0x1c - 0x14];
    int m_kind; // 0x1c
    char m_unk0x20[0x36 - 0x20];
    bool m_on; // 0x36
    char m_unk0x37;
    float m_strength; // 0x38
    CUnkHeardSlot m_slots[2]; // 0x3c
    char m_unk0x54[0x60 - 0x54];
    float m_volume; // 0x60
};

// FUNCTION: KNIGHTRIDER 0x004ba8c0
void CUnkTwoVoices::Unk0x004ba8c0(void* p_sound, float p_passed)
{
    if (m_on) {
        switch (m_kind) {
        case 1: {
            if (m_strength > 0.3f && m_maker->m_unk0x28) {
                Unk0x004ba9d0(p_sound, m_maker->m_unk0x28);
            }
            CUnkHeardNode* node = &m_maker->m_heard;
            if (node->m_next || node->m_item.m_shape) {
                for (; node; node = node->m_next) {
                    CUnkHeardShape* shape = node->m_item.m_shape;
                    if (shape->Unk0x00602aa0(m_listener) && node->m_item.m_point->m_on) {
                        Unk0x004ba9d0(p_sound, node->m_item.m_point->m_number);
                    }
                }
            }
            break;
        }
        case 3:
            reinterpret_cast<CUnkTwoChannels*>(this)->Unk0x004baab0();
            break;
        case 2:
            reinterpret_cast<CUnkTwoChannels*>(this)->Unk0x004baab0();
            break;
        }
    }

    for (int i = 0; i < 2; i++) {
        CUnkHeardSlot& slot = m_slots[i];
        if (slot.m_voice) {
            slot.m_voice->Volume(m_volume);
            if (slot.m_time == m_maker->m_time) {
                reinterpret_cast<CLeaf0x00602100*>(slot.m_voice)->Unk0x00602100();
            }
            else if (reinterpret_cast<CUnkPhase*>(slot.m_voice)->Unk0x00602190()) {
                slot.m_voice = 0;
                slot.m_followed = 0;
                slot.m_time = 0;
            }
            if (slot.m_voice) {
                if (slot.m_followed) {
                    slot.m_voice->m_place = slot.m_followed->m_place;
                }
                reinterpret_cast<CUnkFader*>(slot.m_voice)->Unk0x00602110(p_passed);
            }
        }
    }
}
