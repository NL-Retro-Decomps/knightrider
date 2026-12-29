// Small leaf functions. Class names are ours, marked guessed; all
// function names and members are ours, marked guessed. Layouts are
// only as far as each function shows them.

#include <math.h>


class CLeaf0x00528000 { // name guessed
public:
    bool Unk0x00528000(); // name guessed

    int* m_unk0x00; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x00528000
bool CLeaf0x00528000::Unk0x00528000() {
    return !m_unk0x00 || !m_unk0x00[2];
}


class CLeaf0x005326e0 { // name guessed
public:
    bool Unk0x005326e0(); // name guessed

    char m_unk0x00[0x2c];
    int m_unk0x2c; // name guessed
};

// FUNCTION: KNIGHTRIDER 0x005326e0
bool CLeaf0x005326e0::Unk0x005326e0() {
    return m_unk0x2c == 0 || m_unk0x2c == 1;
}



class CLeaf0x005216d0 { // name guessed
public:
    float Unk0x005216d0(float p_unk1, float p_unk2, float p_unk3); // name guessed

};

// FUNCTION: KNIGHTRIDER 0x005216d0
float CLeaf0x005216d0::Unk0x005216d0(float p_unk1, float p_unk2, float p_unk3) {
    return sqrt(p_unk1 * p_unk1 - 2.0f * p_unk2 * p_unk3);
}


// FUNCTION: KNIGHTRIDER 0x0051e060
int Unk0x0051e060(void* p_unk) {
    return ((int*)((char*)((int*)((char*)p_unk + 0xdc))[0] + 8))[0];
}


// FUNCTION: KNIGHTRIDER 0x0051e080
int Unk0x0051e080(void* p_unk1, void* p_unk2) {
    return ((int*)((char*)p_unk1 + 0x38c))[0] - ((int*)((char*)p_unk2 + 0x38c))[0];
}
