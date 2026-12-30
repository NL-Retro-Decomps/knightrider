// Making a spawner from its settings. CGOSpawner and CGOSpawnerType are the game's names (from its RTTI); members
// and the other names are ours.

#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

DaviString Unk0x0048dda0(void* p_node); // small_forwards.cpp

class CDaviGameState;

class CDaviGameObjectSPOSimWait {
public:
    void Unk0x004b7820(CDaviGameState* p_node, int p_unk); // effect_factory_methods.cpp
};

class CDaviGameState {
public:
    virtual ~CDaviGameState();

    int m_refs; // 0x04
    char m_unk0x08[0x14 - 0x08];
    unsigned short m_flags; // 0x14
};

// A counted pointer whose release leaves the count alone before the delete.
struct CUnkNodePtr {
    ~CUnkNodePtr()
    {
        if (m_node && --m_node->m_refs == 0) {
            delete m_node;
        }
    }

    CDaviGameState* m_node;
};

struct CUnkPlace3 {
    float x;
    float y;
    float z;
};

class CDaviGameObject {
public:
    CDaviGameObject();
    virtual ~CDaviGameObject();

    char m_unk0x04[0xc4 - 4];
};

class CGOSpawner : public CDaviGameObject {
public:
    CGOSpawner(void* p_name, void* p_type, const CUnkPlace3& p_place, const DaviString& p_target);

    char m_unk0xc4[0xe4 - 0xc4];
};

struct CUnkStatics0x00425cc0 {
    static DaviString s_unk0x00659398; // static_members_425cc0.cpp
};

extern const char* g_unk0x00631e3c; // the target when none is set

#define SPAWNER_NUMBER(key)                                                                 \
    p_file->Unk0x004dc210(CUnkStatics0x00425cc0::s_unk0x00659398.Text())                     \
        ->Unk0x004dca10(key, "0.0f")                                                        \
        ->Unk0x004dd850()                                                                   \
        .ToFloat()

class CGOSpawnerType {
public:
    CGOSpawner* Unk0x00425d50(CUnkNodePtr p_node, CDaviSettingList* p_file, int p_a, int p_b);

    char m_unk0x00[0x0c];
    int m_made; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x00425d50
CGOSpawner* CGOSpawnerType::Unk0x00425d50(CUnkNodePtr p_node, CDaviSettingList* p_file, int p_a, int p_b)
{
    DaviString name;
    DaviString target;
    int made = m_made;
    name = DaviString::Format("%s%_d", Unk0x0048dda0(p_node.m_node).Text(), made);
    CUnkPlace3 place;
    place.x = SPAWNER_NUMBER("OffsetX");
    place.y = SPAWNER_NUMBER("OffsetY");
    place.z = SPAWNER_NUMBER("OffsetZ");
    target = p_file->Unk0x004dc210(CUnkStatics0x00425cc0::s_unk0x00659398.Text())
                 ->Unk0x004dca10("Target", g_unk0x00631e3c)
                 ->Unk0x004dd850();
    CGOSpawner* spawner = new CGOSpawner(&name, this, place, target);
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(spawner)->Unk0x004b7820(
        p_node.m_node, *reinterpret_cast<int*>(reinterpret_cast<char*>(spawner) + 0x3c));
    p_node.m_node->m_flags |= 1;
    return spawner;
}
