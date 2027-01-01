// The constructor of the object that the other files know as the member at CDaviMenuTextGenerator: the menu text
// generator, by the table it writes. The class names of the bases are the game's (from its RTTI); the others are ours.

class CDaviObjectVirtual {
public:
    virtual ~CDaviObjectVirtual() {}
};

class CDaviObjectVirtualNoCopy : public CDaviObjectVirtual {
public:
    CDaviObjectVirtualNoCopy(); // vehicle_of_cheap_traffic_state.cpp
};

class CDaviRC : public CDaviObjectVirtualNoCopy {
public:
    CDaviRC() : m_refs(0) {}

    int m_refs; // 0x04
};

class CDaviMenuObject : public CDaviRC {
public:
    virtual void* Unk0x00490a70();
};

// Declared without their destructors: the original sets up no unwinding here.
class DaviString {
public:
    DaviString();
    DaviString(const DaviString& p_other);

    char* m_text;
};

struct CUnkPoint {
    CUnkPoint(float p_x, float p_y) : m_x(p_x), m_y(p_y) {}

    float m_x;
    float m_y;
};

struct CUnkColour {
    CUnkColour(float p_r, float p_g, float p_b, float p_a) : m_r(p_r), m_g(p_g), m_b(p_b), m_a(p_a) {}

    float m_r;
    float m_g;
    float m_b;
    float m_a;
};

struct CUnkPlace {
    CUnkPlace(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x;
    float m_y;
    float m_z;
};

struct CUnkHeld {
    CUnkHeld() : m_object(0) {}

    void* m_object;
};

class CDaviMenuTextGenerator : public CDaviMenuObject {
public:
    CDaviMenuTextGenerator(void* p_name);
    virtual ~CDaviMenuTextGenerator();

    int m_unk0x08;          // 0x08
    bool m_unk0x0c;         // 0x0c
    CUnkPoint m_unk0x10;    // 0x10
    bool m_unk0x18;         // 0x18
    CUnkColour m_unk0x1c;   // 0x1c
    char m_unk0x2c;         // 0x2c
    CUnkPoint m_unk0x30;    // 0x30
    bool m_unk0x38;         // 0x38
    bool m_unk0x39;         // 0x39
    CUnkHeld m_unk0x3c;     // 0x3c
    int m_unk0x40;          // 0x40
    float m_unk0x44;        // 0x44
    DaviString m_unk0x48;   // 0x48
    int m_unk0x4c;          // 0x4c
    bool m_unk0x50;         // 0x50
    bool m_unk0x51;         // 0x51
    bool m_unk0x52;         // 0x52
    bool m_unk0x53;         // 0x53
    CUnkPlace m_unk0x54;    // 0x54
    CUnkPlace m_unk0x60;    // 0x60
    CUnkHeld m_unk0x6c;     // 0x6c
    float m_height;         // 0x70: as in menu_text_generator.h, which has names for the others too
    float m_width;          // 0x74
    float m_lineHeight;     // 0x78
    CUnkPlace m_unk0x7c;    // 0x7c
    DaviString m_unk0x88;   // 0x88
    DaviString m_name;      // 0x8c
    CUnkHeld m_unk0x90;     // 0x90
    CUnkHeld m_unk0x94;     // 0x94
};

// FUNCTION: KNIGHTRIDER 0x004a3570
CDaviMenuTextGenerator::CDaviMenuTextGenerator(void* p_name)
    : m_unk0x08(0), m_unk0x0c(true), m_unk0x10(CUnkPoint(0.0f, 0.0f)), m_unk0x18(false), m_unk0x1c(CUnkColour(1.0f, 1.0f, 1.0f, 1.0f)),
      m_unk0x2c(0x7e), m_unk0x30(CUnkPoint(0.0f, 0.0f)), m_unk0x38(true), m_unk0x39(true), m_unk0x40(1), m_unk0x44(1.0f),
      m_unk0x4c(-1), m_unk0x50(false), m_unk0x51(true), m_unk0x52(true), m_unk0x53(true), m_unk0x54(CUnkPlace(0.0f, 0.0f, 0.0f)),
      m_unk0x60(CUnkPlace(0.0f, 0.0f, 0.0f)), m_height(0.0f), m_width(0.0f), m_lineHeight(0.0f), m_unk0x7c(CUnkPlace(0.0f, 0.0f, 0.0f)),
      m_name(*static_cast<const DaviString*>(p_name))
{
}
