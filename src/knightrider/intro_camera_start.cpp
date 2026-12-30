// Starting the camera animations of the intro. CDaviGameObject and CDaviGameObjectIntroCameraAnimation are the
// game's names (from its RTTI); members and the other names are ours.

#include "davi_array.h"

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();
};

class CUnkStartable {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual void Unk0x08();
    virtual void Unk0x0c();
    virtual void Unk0x10();
    virtual void Unk0x14();
    virtual void Unk0x18();
    virtual void Unk0x1c();
    virtual void Unk0x20();
    virtual void Unk0x24();
    virtual void Unk0x28();
    virtual void Unk0x2c();
    virtual void Unk0x30();
    virtual void Unk0x34();
    virtual void Unk0x38();
    virtual void Unk0x3c();
    virtual void Unk0x40();
    virtual void Unk0x44();
    virtual void Unk0x48();
    virtual void Unk0x4c();
    virtual void Unk0x50();
    virtual void Unk0x54();
    virtual void Unk0x58();
    virtual void Unk0x5c();
    virtual void Start(int p_from, int p_loop); // vtable+0x60
};

class CUnk0x0043af40 {
public:
    int Unk0x0043af40(); // trivial_methods.cpp
};

class CUnk0x0043af50 {
public:
    int Unk0x0043af50(); // trivial_methods.cpp
};

class CDaviGameObjectIntroCameraAnimation : public CDaviGameObject {};

// GLOBAL: KNIGHTRIDER 0x00636650
// ??_R0?AVCDaviGameObjectIntroCameraAnimation@@@8

// The growth rule as this file of the original has it.
template <>
inline int DaviArray<CDaviGameObjectIntroCameraAnimation*>::NextCapacity(int) const
{
    int capacity = m_count + (m_count > 1 ? m_count : 1);
    const int limit = static_cast<int>(0x7fffffff / sizeof(CDaviGameObjectIntroCameraAnimation*));
    if (capacity > limit) {
        capacity = limit;
    }
    return capacity;
}

struct CUnkObjectSlot {
    char m_unk0x00[0x08];
    CDaviGameObject* m_object; // 0x08
};

struct CUnkObjectList {
    char m_unk0x00[0x08];
    CUnkObjectSlot** m_slots; // 0x08
    int m_count;              // 0x0c
};

struct CUnkIntroSource {
    char m_unk0x00[0x0c];
    CUnkObjectList* m_objects; // 0x0c
};

class CUnkIntroCameras {
public:
    void Unk0x0043ac00(CUnkIntroSource* p_source);

    char m_unk0x00[0x34];
    DaviArray<CDaviGameObjectIntroCameraAnimation*> m_cameras; // 0x34
    bool m_started;                                            // 0x40
};

// FUNCTION: KNIGHTRIDER 0x0043ac00
void CUnkIntroCameras::Unk0x0043ac00(CUnkIntroSource* p_source)
{
    if (!m_started) {
        CUnkObjectList* objects = p_source->m_objects;
        for (int i = 0; i < objects->m_count; i++) {
            CUnkObjectSlot*& slot = objects->m_slots[i];
            CDaviGameObject* object = reinterpret_cast<CDaviGameObject*>(slot);
            if (slot) {
                object = slot->m_object;
            }
            CDaviGameObjectIntroCameraAnimation* camera =
                dynamic_cast<CDaviGameObjectIntroCameraAnimation*>(object);
            if (camera) {
                m_cameras.Add(camera);
                reinterpret_cast<CUnkStartable*>(reinterpret_cast<CUnk0x0043af40*>(camera)->Unk0x0043af40())
                    ->Start(0, 1);
                reinterpret_cast<CUnkStartable*>(reinterpret_cast<CUnk0x0043af50*>(camera)->Unk0x0043af50())
                    ->Start(0, 1);
            }
        }
        m_started = true;
    }
}
