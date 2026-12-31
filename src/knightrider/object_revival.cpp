// Putting a game object back as it starts. All names are ours, but CAppGameObjectDedicated, the game's.

extern const float g_unk0x00613b5c;

class CUnkGrower;
struct CUnkPiece;

void Unk0x00500790(CUnkGrower* p_object, int p_first, int p_second); // leaf_methods_three.cpp

class CAppGameObjectDedicated {
public:
    void Unk0x004b7b40(bool p_value); // small_defaults.cpp
};

class CUnkResetUser {
public:
    void Unk0x00501310(bool p_unk); // twin_copies.cpp
};

class CUnkBase0x0050a2a0 {
public:
    CUnkBase0x0050a2a0() { Unk0x0050a2a0(); }

    void Unk0x0050a2a0(); // small_methods2.cpp

    int m_unk0x00;
};

class CUnkListenedTo {
public:
    void Unk0x004b7d40(); // level_node_and_log_methods.cpp
};

class CUnkPieceSink {
public:
    void Unk0x004b6d90(CUnkPiece* p_piece); // tiny_calls2.cpp
};

struct CUnkRevivalWords {
    int x;
    int y;
    int z;
};

class CUnkRevivalNode {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void Update(float p_time, bool p_value); // 0x60

    char m_unk0x04[0x50 - 0x04];
    CUnkRevivalWords m_place; // 0x50
};

struct CUnkRevivalShape {
    char m_unk0x00[0x104];
    char* m_unk0x104; // 0x104
};

struct CUnkRevivalTarget {
    char m_unk0x00[0x40];
    int m_unk0x40; // 0x40
};

struct CUnkRevivalRange {
    void Set(float p_first, float p_second, float p_third, bool p_on)
    {
        m_first = p_first;
        m_second = p_second;
        m_third = p_third;
        m_on = p_on;
    }

    float m_first;
    float m_second;
    float m_third;
    bool m_on;
};

class CUnkRevived {
public:
    void Unk0x00501580(const CUnkRevivalWords& p_place);

    char m_unk0x00[0x38];
    CUnkPieceSink* m_sink; // 0x38
    char m_unk0x3c[0x6c - 0x3c];
    CUnkRevivalTarget* m_target; // 0x6c
    char m_unk0x70[0xc4 - 0x70];
    CUnkRevivalShape* m_shape; // 0xc4
    CUnkRevivalNode* m_node;   // 0xc8
    float m_unk0xcc;
    CUnkRevivalRange m_first;  // 0xd0
    CUnkRevivalRange m_second; // 0xe0
    float m_unk0xf0;
    float m_unk0xf4;
    bool m_unk0xf8;
    char m_unk0xf9[0x108 - 0xf9];
    CUnkBase0x0050a2a0 m_unk0x108; // 0x108
};

// FUNCTION: KNIGHTRIDER 0x00501580
void CUnkRevived::Unk0x00501580(const CUnkRevivalWords& p_place)
{
    reinterpret_cast<CAppGameObjectDedicated*>(this)->Unk0x004b7b40(true);
    m_node->m_place = p_place;
    m_unk0xf8 = false;
    m_first.Set(g_unk0x00613b5c, g_unk0x00613b5c, 1.0f, true);
    m_second.Set(0.025f, g_unk0x00613b5c, 1.0f, true);
    m_unk0xcc = 0;
    Unk0x00500790(reinterpret_cast<CUnkGrower*>(m_shape), m_target->m_unk0x40,
                  reinterpret_cast<int>(m_shape->m_unk0x104 + 0x0c));
    m_node->Update(-1.0f, true);
    reinterpret_cast<CUnkResetUser*>(this)->Unk0x00501310(false);
    m_unk0x108.Unk0x0050a2a0();
    m_unk0xf0 = -1.0f;
    m_unk0xf4 = -1.0f;
    reinterpret_cast<CUnkListenedTo*>(this)->Unk0x004b7d40();
    m_sink->Unk0x004b6d90(reinterpret_cast<CUnkPiece*>(this));
}
