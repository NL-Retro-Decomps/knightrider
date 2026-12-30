// The constructor of an object with a curve. The names are ours.

struct CUnkCurveKey {
    float m_time;
    float m_value;
};

class MemoryBlock {
public:
    MemoryBlock(); // memory_pool.cpp

    int m_unk0x00[3];
};

class CDaviInterpolatedFormula {
public:
    CDaviInterpolatedFormula(); // small_constructors.cpp
    virtual ~CDaviInterpolatedFormula();

    char m_unk0x04[0x38];
};

class CUnkCurveOwner {
public:
    CUnkCurveOwner(int p_count, CUnkCurveKey* p_keys, float p_unk0x04, float p_unk0x10);
    void Unk0x004ca4c0(int p_count, CUnkCurveKey* p_keys); // leaf_methods_three.cpp

    int m_unk0x00;
    float m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    float m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
    MemoryBlock m_block;               // 0x1c
    CDaviInterpolatedFormula m_curve;  // 0x28
};

// FUNCTION: KNIGHTRIDER 0x004ca430
CUnkCurveOwner::CUnkCurveOwner(int p_count, CUnkCurveKey* p_keys, float p_unk0x04, float p_unk0x10)
    : m_unk0x00(0), m_unk0x04(p_unk0x04), m_unk0x0c(0), m_unk0x10(p_unk0x10), m_unk0x14(0), m_unk0x18(0)
{
    Unk0x004ca4c0(p_count, p_keys);
}
