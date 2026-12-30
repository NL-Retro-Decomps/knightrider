// How far a texture of a size is scaled down, by the detail setting. All names are ours.

bool Unk0x00432cb0(); // leaf_getters_50f.cpp
int Unk0x00432d40();  // leaf_methods_one.cpp
int Unk0x00432aa0();  // leaf_getters_100d.cpp

static inline const unsigned int& Smaller(const unsigned int& p_first, const unsigned int& p_second)
{
    return p_first < p_second ? p_first : p_second;
}

static inline const unsigned int& Larger(const unsigned int& p_first, const unsigned int& p_second)
{
    return p_second < p_first ? p_first : p_second;
}

// FUNCTION: KNIGHTRIDER 0x00432bd0
unsigned int Unk0x00432bd0(unsigned int p_width, unsigned int p_height)
{
    unsigned int step = 1;
    unsigned int small = Smaller(p_width, p_height);
    unsigned int large = Larger(p_width, p_height);
    if (!static_cast<char>(Unk0x00432d40())) {
        step = 1;
    }
    else {
        int level = Unk0x00432aa0();
        if (level > 0 && Unk0x00432cb0()) {
            level--;
        }
        switch (level) {
        case 0:
            step = 1;
            break;
        case 1:
            step = small > 0x40 ? 2 : 1;
            break;
        case 2:
            if (small <= 0x20) {
                step = 1;
            }
            else {
                step = small > 0x40 ? 4 : 2;
            }
            break;
        case 3:
        case 4:
            if (small <= 8) {
                step = 1;
            }
            else if (small <= 0x20) {
                step = 2;
            }
            else {
                step = small > 0x80 ? 8 : 4;
            }
            break;
        }
    }
    if (large / step > 0x100) {
        return large >> 8;
    }
    return step;
}
