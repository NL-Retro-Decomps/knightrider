// The constructor of a race level. CRaceGameLevel, CDaviGameLevel, CTimeOfDaySettings and CDaviNiTextureCache are the
// game's names (from its RTTI), the others are ours.

struct CRefCounted;

class CLeaf0x00490050 {
public:
    CLeaf0x00490050(CRefCounted* p_unk); // leaf_getters_100c.cpp

    CRefCounted* m_object;
};

class CDaviGameLevel {
public:
    CDaviGameLevel(int p_unk1, CLeaf0x00490050 p_unk2, int p_unk3);
    virtual ~CDaviGameLevel();

    char m_unk0x04[0x80 - 0x04];
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004b45f0
CDaviGameLevel::CDaviGameLevel(int p_unk1, CLeaf0x00490050 p_unk2, int p_unk3)
{
}
#pragma auto_inline(on)

class CTimeOfDaySettings {
public:
    CTimeOfDaySettings(); // member_constructors2.cpp
    virtual ~CTimeOfDaySettings();

    int m_refs; // 0x04
    char m_unk0x08[0x24 - 0x08];
};

class CDaviNiTextureCache {
public:
    CDaviNiTextureCache() : m_refs(0), m_unk0x08(0), m_unk0x0c(0), m_unk0x10(0) {}
    virtual ~CDaviNiTextureCache();

    int m_refs; // 0x04
    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
};

template <class T>
struct CUnkLevelPtr {
    CUnkLevelPtr(T* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->m_refs++;
        }
    }

    T* m_object;
};

struct CUnkLevelRow {
    CUnkLevelRow() : m_items(0), m_count(0), m_capacity(0) {}

    void* m_items;
    int m_count;
    int m_capacity;
};

class CRaceGameLevel : public CDaviGameLevel {
public:
    CRaceGameLevel(void* p_unk, int p_unused);
    virtual ~CRaceGameLevel();

    CUnkLevelRow m_unk0x80;
    CUnkLevelRow m_unk0x8c;
    CUnkLevelRow m_unk0x98;
    void* m_unk0xa4;
    int m_unk0xa8;
    CUnkLevelPtr<CTimeOfDaySettings> m_time;      // 0xac
    CUnkLevelPtr<CDaviNiTextureCache> m_textures; // 0xb0
};

// FUNCTION: KNIGHTRIDER 0x004e7ba0
CRaceGameLevel::CRaceGameLevel(void* p_unk, int p_unused)
    : CDaviGameLevel(1, static_cast<CRefCounted*>(0), 0), m_unk0xa4(p_unk), m_unk0xa8(0), m_time(new CTimeOfDaySettings),
      m_textures(new CDaviNiTextureCache)
{
}
