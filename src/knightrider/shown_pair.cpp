// Two models that are drawn alike: the state of one is taken over by the other. All names are ours.

struct CUnkFlagged;
class CUnkKindObject;
void Unk0x005172a0(CUnkKindObject* p_object);                          // kind_checks.cpp
void Unk0x00517280(CUnkFlagged* p_first, const CUnkFlagged* p_end); // tiny_methods3.cpp

struct CUnkShownPlace {
    float m_values[13];
};

struct CUnkShownBall {
    float m_x;
    float m_y;
    float m_z;
    float m_radius;
};

class CUnkShownNode {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual void Update(float p_time, bool p_unk); // vtable+0x60

    void Unk0x0056b6c0(void* p_to);

    char m_unk0x04[0x1c - 0x04];
    CUnkShownBall m_ball; // 0x1c
    char m_unk0x2c[0x60 - 0x2c];
    CUnkShownPlace m_place; // 0x60
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x0056b6c0
// CUnkShownNode::Unk0x0056b6c0

void CUnkShownNode::Unk0x0056b6c0(void* p_to)
{
}
#pragma auto_inline(on)

class CUnkShownPair {
public:
    void Unk0x00517190(void* p_unk0, void* p_unk1, void* p_to, bool p_moved);

    char m_unk0x00[0x20];
    CUnkShownNode* m_top;    // 0x20
    CUnkShownNode* m_from;   // 0x24
    CUnkShownNode* m_target; // 0x28
    char m_unk0x2c[0x64 - 0x2c];
    CUnkShownNode* m_first;       // 0x64
    CUnkShownNode* m_otherTop;    // 0x68
    CUnkShownNode* m_otherFrom;   // 0x6c
    CUnkShownNode* m_otherTarget; // 0x70
};

// FUNCTION: KNIGHTRIDER 0x00517190
void CUnkShownPair::Unk0x00517190(void* p_unk0, void* p_unk1, void* p_to, bool p_moved)
{
    if (m_otherTop) {
        if (p_moved) {
            m_otherTarget->m_place = m_otherFrom->m_place;
            m_otherTarget->m_ball = m_otherFrom->m_ball;
            m_otherTop->Update(-1.0f, true);
        }
        Unk0x005172a0(reinterpret_cast<CUnkKindObject*>(m_otherTop));
        m_otherTop->Unk0x0056b6c0(p_to);
    }
    if (m_top) {
        if (p_moved) {
            m_target->m_place = m_from->m_place;
            m_target->m_ball = m_from->m_ball;
            m_top->Update(-1.0f, true);
        }
        Unk0x00517280(reinterpret_cast<CUnkFlagged*>(m_first), reinterpret_cast<const CUnkFlagged*>(m_top));
        m_top->Unk0x0056b6c0(p_to);
    }
}
