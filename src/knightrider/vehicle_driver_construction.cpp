// The constructor of a driver of a vehicle, with the four ways it looks. CDaviGameObject and CVehicleDriver are the
// game's names (from its RTTI), the others are ours.

#include "davi_array.h"

struct IniSection;
struct IniEntry;
class CDaviIniFile;

// The linker kept these copies for all rows of pointers.
template <>
class DaviArray<IniSection*> {
public:
    int NextCapacity(int p_needed) const; // 0x0052ef10
};
template <>
class DaviArray<IniEntry*> {
public:
    void Reserve(int p_capacity); // 0x0043bd00
};
template <>
class DaviArray<CDaviIniFile*> {
public:
    void Add(CDaviIniFile* const& p_item); // 0x00517fb0, row_appends.cpp
};

struct CUnkTriple3;
extern CUnkTriple3 g_unk0x0065ce60; // small_vectors.cpp: the zero vector

struct CUnkVec3 {
    CUnkVec3() {}
    CUnkVec3(float p_x, float p_y, float p_z) : x(p_x), y(p_y), z(p_z) {}

    float x;
    float y;
    float z;
};

// The same three numbers; the files with these functions have their own names for them.
struct CUnkThree {
    CUnkThree(float p_a, float p_b, float p_c); // 0x0041fcd0, tiny_methods.cpp

    float m_a;
    float m_b;
    float m_c;
};

struct CUnkVector {
    float x;
    float y;
    float z;
};

struct CUnkDirection {
    float Unk0x00402ed0(); // leaf_methods_eight.cpp: makes its length one

    float m_x;
    float m_y;
    float m_z;
};

class CUnkNormalizer {
public:
    CUnkVector Unk0x0050d890(const CUnkVector& p_vector) const; // leaf_methods_ten.cpp: the vector with length one
};

struct CUnkInPlaceTag {};
struct CUnkCalledTag {};

// A way to look. The original has one constructor; the two with a tag are that one with more of it in place.
class CUnkDirected {
public:
    CUnkDirected(CUnkVec3 p_direction, float p_unk0x0c, int p_unk0x10); // 0x0050d940, vector_small_helpers.cpp
    __forceinline CUnkDirected(CUnkInPlaceTag, CUnkVec3 p_direction, float p_unk0x0c, int p_unk0x10)
    {
        m_direction = InPlace(p_direction);
        m_unk0x0c = p_unk0x0c;
        m_unk0x10 = p_unk0x10;
        m_unk0x14 = false;
    }
    __forceinline CUnkDirected(CUnkCalledTag, CUnkVec3 p_direction, float p_unk0x0c, int p_unk0x10)
    {
        reinterpret_cast<CUnkVector&>(m_direction) = reinterpret_cast<CUnkNormalizer*>(this)->Unk0x0050d890(
            reinterpret_cast<const CUnkVector&>(p_direction));
        m_unk0x0c = p_unk0x0c;
        m_unk0x10 = p_unk0x10;
        m_unk0x14 = false;
    }

    static __forceinline CUnkVec3 InPlace(const CUnkVec3& p_vector)
    {
        CUnkVec3 result = p_vector;
        reinterpret_cast<CUnkDirection&>(result).Unk0x00402ed0();
        return result;
    }

    CUnkVec3 m_direction; // 0x00
    float m_unk0x0c;      // 0x0c
    int m_unk0x10;        // 0x10
    bool m_unk0x14;       // 0x14
    int m_unk0x18;        // 0x18
};

class CUnkDirectedRow {
public:
    CUnkDirectedRow() : m_items(0), m_count(0), m_capacity(0) {}

    __forceinline void Add(CUnkDirected* const& p_item)
    {
        if (m_count + 1 > m_capacity) {
            reinterpret_cast<DaviArray<IniEntry*>*>(this)->Reserve(
                reinterpret_cast<DaviArray<IniSection*>*>(this)->NextCapacity(m_count + 1));
        }
        new (m_items + m_count) CUnkDirected*(p_item);
        m_count++;
    }

    CUnkDirected** m_items; // 0x00
    int m_count;            // 0x04
    int m_capacity;         // 0x08
};

struct Settings0x0050d4e0 {
    Settings0x0050d4e0(); // vehicle_settings.cpp

    float m_unk0x00[4];
};

class CDaviGameObject {
public:
    CDaviGameObject(void* p_name, void* p_type); // game_object_constructor.cpp
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc4 - 0x04];
};

// The destructor is in deleting_destructors2.cpp.
class CVehicleDriver : public CDaviGameObject {
public:
    CVehicleDriver(int p_unk0, int p_unk1, int p_unk2);
    virtual ~CVehicleDriver();

    Settings0x0050d4e0 m_settings; // 0xc4
    int m_unk0xd4;
    void* m_unk0xd8;
    void* m_unk0xdc;
    int m_unk0xe0;
    CUnkVec3 m_unk0xe4;
    int m_unk0xf0;
    int m_unk0xf4;
    CUnkDirectedRow m_ways; // 0xf8
    bool m_unk0x104;
};

// FUNCTION: KNIGHTRIDER 0x0050d5c0
CVehicleDriver::CVehicleDriver(int p_unk0, int p_unk1, int p_unk2)
    : CDaviGameObject(reinterpret_cast<void*>(p_unk1), reinterpret_cast<void*>(p_unk2)), m_unk0xd4(p_unk0),
      m_unk0xd8(0), m_unk0xdc(0), m_unk0xe0(0), m_unk0xe4(reinterpret_cast<const CUnkVec3&>(g_unk0x0065ce60)), m_unk0xf0(0), m_unk0xf4(0),
      m_unk0x104(false)
{
    CUnkVec3 ahead(0.0f, 1.0f, 0.0f);
    CUnkVec3 right(1.0f, 0.0f, 0.0f);
    m_ways.Add(new CUnkDirected(CUnkInPlaceTag(), ahead, 50.0f, 0));
    m_ways.Add(new CUnkDirected(CUnkInPlaceTag(), right, 30.0f, 0));
    m_ways.Add(new CUnkDirected(CUnkCalledTag(), CUnkVec3(0.0f, -1.0f, 0.0f), 50.0f, 0));
    CUnkDirected* left
        = new CUnkDirected(reinterpret_cast<const CUnkVec3&>(CUnkThree(-1.0f, 0.0f, 0.0f)), 30.0f, 0);
    reinterpret_cast<DaviArray<CDaviIniFile*>*>(&m_ways)->Add(reinterpret_cast<CDaviIniFile* const&>(left));
}