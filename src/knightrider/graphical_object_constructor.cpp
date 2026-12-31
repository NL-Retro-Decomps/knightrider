// The constructor of CDaviGameObjectGraphicalVehicle. The class names with CDavi are the game's (from its RTTI); the
// other names are ours. The destructor is in graphical_vehicle_end.cpp.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#include <string.h>

// Of game_object_constructor.cpp.
class CDaviGameObject {
public:
    CDaviGameObject(void* p_name, void* p_type);
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc4 - 0x04];
};

struct CUnkObject0x0048d0b0 {
    CUnkObject0x0048d0b0(); // leaf_methods_one.cpp

    int m_unk0x00[6];
};

class CDaviVehicleLODInfo {
public:
    CDaviVehicleLODInfo(); // leaf_methods_four.cpp
    virtual ~CDaviVehicleLODInfo();

    char m_unk0x04[0x80 - 0x04];
};

class CLeaf0x005140d0 {
public:
    CLeaf0x005140d0* Unk0x005140d0(unsigned char p_unk); // leaf_getters_100d.cpp: its constructor
};

struct CUnkVehicleParts {
    CUnkVehicleParts(unsigned char p_unk) { reinterpret_cast<CLeaf0x005140d0*>(this)->Unk0x005140d0(p_unk); }

    void** m_items;  // 0x00
    int m_count;     // 0x04
    int m_capacity;  // 0x08
    bool m_unk0x0c;
};

class CUnk0x0050a290 {
public:
    CUnk0x0050a290(); // small_methods2.cpp

    int m_unk0x00[2];
};

struct CUnkTriple3 {
    float m_x;
    float m_y;
    float m_z;
};

extern CUnkTriple3 g_unk0x0065ce60; // the zero vector, defined in small_vectors.cpp

// Where the wheels start; suspension_reading.cpp takes it.
struct CUnkSuspensionState {
    CUnkSuspensionState()
        : m_unk0x00(0), m_unk0x04(0), m_unk0x08(0), m_unk0x0c(0), m_unk0x10(0), m_unk0x14(0), m_unk0x18(1.0f),
          m_unk0x1c(1.0f)
    {
    }

    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    float m_unk0x18;
    float m_unk0x1c;
};

class CDaviGameObjectGraphicalVehicleType;

class CDaviGameObjectGraphicalVehicle : public CDaviGameObject {
public:
    CDaviGameObjectGraphicalVehicle(void* p_name, CDaviGameObjectGraphicalVehicleType* p_type);
    virtual ~CDaviGameObjectGraphicalVehicle();

    bool m_unk0xc4;
    int m_unk0xc8;
    DaviArray<int> m_rows; // 0xcc
    int m_unk0xd8;
    CUnkObject0x0048d0b0 m_unk0xdc; // 0xdc
    CDaviVehicleLODInfo m_lod;      // 0xf4
    void* m_node;                   // 0x174
    CUnkVehicleParts m_parts;       // 0x178
    CUnkSuspensionState m_suspension; // 0x188
    int m_unk0x1a8;
    DaviArray<int> m_values; // 0x1ac
    float m_unk0x1b8;
    int m_unk0x1bc;
    float m_unk0x1c0;
    float m_unk0x1c4;
    CUnkTriple3 m_unk0x1c8; // 0x1c8
    bool m_unk0x1d4;
    bool m_unk0x1d5[5][4]; // 0x1d5
    bool m_unk0x1e9;
    int m_unk0x1ec;
    CUnk0x0050a290 m_unk0x1f0; // 0x1f0
    bool m_unk0x1f8;
    int m_unk0x1fc;
    DaviString m_name;               // 0x200
    DaviArray<int> m_selfDeleting;   // 0x204
    bool m_unk0x210;
    int m_unk0x214;
    int m_unk0x218;
    int m_unk0x21c;
    int m_unk0x220;
    int m_unk0x224;
    int m_unk0x228;
    int m_unk0x22c;
    int m_unk0x230;
    int m_unk0x234;
    int m_unk0x238;
    int m_unk0x23c;
    int m_unk0x240;
    int m_unk0x244;
    int m_unk0x248;
    int m_unk0x24c;
    int m_unk0x250;
    int m_unk0x254;
    int m_unk0x258;
    int m_unk0x25c;
    int m_unk0x260;
    int m_unk0x264;
    CDaviRCPtr<CDaviRC> m_target;                     // 0x268
    CDaviRCPtr<CDaviRC> m_first;                      // 0x26c
    CDaviRCPtr<CDaviRC> m_second;                     // 0x270
};

// FUNCTION: KNIGHTRIDER 0x005030f0
CDaviGameObjectGraphicalVehicle::CDaviGameObjectGraphicalVehicle(
    void* p_name, CDaviGameObjectGraphicalVehicleType* p_type)
    : CDaviGameObject(p_name, p_type), m_unk0xc4(false), m_unk0xc8(0), m_unk0xd8(-1), m_node(0), m_parts(0),
      m_unk0x1a8(0), m_unk0x1b8(1.0f), m_unk0x1bc(0), m_unk0x1c0(0.001f), m_unk0x1c4(0.05f),
      m_unk0x1c8(g_unk0x0065ce60), m_unk0x1d4(true), m_unk0x1e9(false), m_unk0x1ec(0), m_unk0x1f8(true),
      m_unk0x1fc(0), m_unk0x210(true), m_unk0x214(-1), m_unk0x218(-1), m_unk0x21c(-1), m_unk0x220(-1),
      m_unk0x224(-1), m_unk0x228(-1), m_unk0x22c(-1), m_unk0x230(-1), m_unk0x234(-1), m_unk0x238(-1),
      m_unk0x23c(-1), m_unk0x240(-1), m_unk0x244(-1), m_unk0x248(-1), m_unk0x24c(-1), m_unk0x250(-1),
      m_unk0x254(-1), m_unk0x258(-1), m_unk0x25c(-1), m_unk0x260(-1), m_unk0x264(-1)
{
    memset(m_unk0x1d5[0], 0, sizeof(m_unk0x1d5[0]));
    memset(m_unk0x1d5[1], 0, sizeof(m_unk0x1d5[1]));
    memset(m_unk0x1d5[2], 0, sizeof(m_unk0x1d5[2]));
    memset(m_unk0x1d5[3], 0, sizeof(m_unk0x1d5[3]));
    memset(m_unk0x1d5[4], 0, sizeof(m_unk0x1d5[4]));
}
