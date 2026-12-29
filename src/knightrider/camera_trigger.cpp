// The method of the camera trigger that looks up the director, the cameras and their targets among the objects
// below a node. The class names CDaviGameObject, CDaviGameObjectCinematicDirector, CMovieCameraTrigger, CStaticCamera
// and CStaticCameraTarget are the game's; the other names are ours.

#include "davi_array.h" // for placement new

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

class CDaviGameObjectCinematicDirector : public CDaviGameObject {};
class CStaticCamera : public CDaviGameObject {};
class CStaticCameraTarget : public CDaviGameObject {};

struct CUnkChildEntry {
    char m_unk0x00[0x08];
    CDaviGameObject* m_object; // 0x08
};

struct CUnkChildList {
    char m_unk0x00[0x08];
    CUnkChildEntry** m_entries; // 0x08
    int m_count;                // 0x0c

    CDaviGameObject* Object(int p_index) const
    {
        CUnkChildEntry*& entry = m_entries[p_index];
        return !entry ? 0 : entry->m_object;
    }
};

struct CUnkTriggerNode {
    char m_unk0x00[0x0c];
    CUnkChildList* m_children; // 0x0c
};

// The row of davi_array.h, with its growth forced inline: the original calls neither helper here.
template <class T>
class CUnkRow {
public:
    __forceinline void Add(const T& p_item)
    {
        if (m_count + 1 > m_capacity) {
            Reserve(NextCapacity(m_count + 1));
        }
        new (m_items + m_count) T(p_item);
        m_count++;
    }

    __forceinline int NextCapacity(int p_needed) const
    {
        int extra = p_needed - m_count;
        int capacity = m_count + (m_count > extra ? m_count : extra);
        if (capacity > 0x1fffffff) {
            capacity = 0x1fffffff;
        }
        return capacity;
    }

    __forceinline void Reserve(int p_capacity)
    {
        T* items = (T*) operator new(p_capacity * sizeof(T));
        T* to = items;
        T* end = m_items + m_count;
        for (T* from = m_items; from != end; from++) {
            new (to) T(*from);
            to++;
        }
        operator delete(m_items);
        m_items = items;
        m_capacity = p_capacity;
    }

    T* m_items;
    int m_count;
    int m_capacity;
};

class CMovieCameraTrigger {
public:
    void Unk0x004317f0(CUnkTriggerNode* p_node);

    char m_unk0x00[0x40];
    CUnkRow<CStaticCamera*> m_cameras;           // 0x40
    CUnkRow<CStaticCameraTarget*> m_targets;     // 0x4c
    CDaviGameObjectCinematicDirector* m_director;  // 0x58
    char m_unk0x5c[0x64 - 0x5c];
    bool m_collected;                              // 0x64
};

// GLOBAL: KNIGHTRIDER 0x006345f0
// ??_R0?AVCDaviGameObjectCinematicDirector@@@8

// GLOBAL: KNIGHTRIDER 0x00635990
// ??_R0?AVCStaticCamera@@@8

// GLOBAL: KNIGHTRIDER 0x00635968
// ??_R0?AVCStaticCameraTarget@@@8

// FUNCTION: KNIGHTRIDER 0x004317f0
void CMovieCameraTrigger::Unk0x004317f0(CUnkTriggerNode* p_node)
{
    if (!m_collected) {
        CUnkChildList* children = p_node->m_children;
        for (int i = 0; i < children->m_count; i++) {
            CDaviGameObject* object = children->Object(i);
            CDaviGameObjectCinematicDirector* director = dynamic_cast<CDaviGameObjectCinematicDirector*>(object);
            if (director) {
                m_director = director;
            }
            CStaticCamera* camera = dynamic_cast<CStaticCamera*>(object);
            if (camera) {
                m_cameras.Add(camera);
            }
            CStaticCameraTarget* target = dynamic_cast<CStaticCameraTarget*>(object);
            if (target) {
                m_targets.Add(target);
            }
        }
        m_collected = true;
    }
}
