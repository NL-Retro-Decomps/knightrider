// The destination triggers of a level are collected. The class names are the game's (from its RTTI); members and
// functions are ours.

#include "davi_array.h"
#include "read_value.h"

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

class CDaviGameObjectDestinationTrigger : public CDaviGameObject {};

struct CUnkPlacedInLevel {
    char m_unk0x00[8];
    CDaviGameObject* m_object; // 0x08
};

// The object a level entry stands for, or none.
static inline CDaviGameObject* ObjectOf(CUnkPlacedInLevel* const& p_placed)
{
    CDaviGameObject* object = reinterpret_cast<CDaviGameObject*>(p_placed);
    if (object) {
        object = p_placed->m_object;
    }
    return object;
}

class CDaviGameLevel {
public:
    virtual ~CDaviGameLevel();

    char m_unk0x04[4];
    CUnkPlacedInLevel** m_placed; // 0x08
    int m_placedCount;            // 0x0c
};

struct CUnkLevelSource {
    char m_unk0x00[0x0c];
    CDaviGameLevel* m_level; // 0x0c
};

template <>
inline int DaviArray<CDaviGameObjectDestinationTrigger*>::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (m_count > extra ? m_count : extra);
    if (capacity > 0x1fffffff) {
        capacity = 0x1fffffff;
    }
    return capacity;
}

class CUnkDestinationList {
public:
    void Unk0x00430470(CUnkLevelSource* p_source);

    char m_unk0x00[0x548];
    DaviArray<CDaviGameObjectDestinationTrigger*> m_destinations; // 0x548
};

// FUNCTION: KNIGHTRIDER 0x00430470
void CUnkDestinationList::Unk0x00430470(CUnkLevelSource* p_source)
{
    CDaviGameLevel* level = dynamic_cast<CDaviGameLevel*>(ReadValue(p_source->m_level));
    if (level) {
        for (int i = 0; i < level->m_placedCount; i++) {
            CDaviGameObject* object = ObjectOf(level->m_placed[i]);
            CDaviGameObjectDestinationTrigger* destination =
                dynamic_cast<CDaviGameObjectDestinationTrigger*>(object);
            if (destination) {
                m_destinations.Add(destination);
            }
        }
    }
}
