// What a slider of a menu does when it is given its place in the scene. CDaviMenuControlSlider,
// CDaviGameObjectGraphicalVehicle, CDaviGameState, CDaviRC and CDaviRCPtr are the game's names (from its RTTI); the
// other names are ours.

#include "davi_rc.h"
#include "davi_rc_ptr.h"

// The node of the scene.
class CDaviGameState {
public:
    virtual ~CDaviGameState();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// The linker kept one copy of equal copy constructors, the one of game_state_tree.cpp: it is only declared here.
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);
    CDaviRCPtr(CDaviGameState* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CDaviRCPtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CDaviGameState* Get() const { return m_object; }

private:
    CDaviGameState* m_object; // 0x00
};

class CFixedProperty : public CDaviRC {};

// Its end is in ini_file_system.cpp. It copies as the pointer to a node does.
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other)
    {
        reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(this)->CDaviRCPtr<CDaviGameState>::CDaviRCPtr(p_other);
    }
    ~CDaviRCPtr();

    CFixedProperty* Get() const { return m_object; }

private:
    CFixedProperty* m_object; // 0x00
};

class CUnkVehiclePart {
public:
    void Unk0x00490e50(void* p_unk); // leaf_methods_three.cpp
};

class CDaviGameObjectGraphicalVehicle {
public:
    void Unk0x004b74a0(void* p_unk); // leaf_methods_three.cpp
};

class CUnkSceneNode {
public:
    void Unk0x0056af70(float p_time, bool p_unk); // phantom_follow.cpp
};

struct CUnkSliderShape : public CDaviRC {
    char m_unk0x08[0x30 - 0x08];
    float m_unk0x30; // 0x30
};

class CDaviMenuControlSlider {
public:
    void Unk0x0049d720(void* p_scene);

    char m_unk0x00[0xc4];
    CDaviRCPtr<CUnkSliderShape> m_shape; // 0xc4
    char m_unk0xc8[0x3cc - 0xc8];
    CUnkVehiclePart* m_part; // 0x3cc
    char m_unk0x3d0[0x4ac - 0x3d0];
    CDaviRCPtr<CDaviGameState> m_value; // 0x4ac
};

// FUNCTION: KNIGHTRIDER 0x0049d720
void CDaviMenuControlSlider::Unk0x0049d720(void* p_scene)
{
    reinterpret_cast<CUnkVehiclePart*>(
        CDaviRCPtr<CFixedProperty>(*reinterpret_cast<CDaviRCPtr<CDaviGameState>*>(&m_shape)).Get())
        ->Unk0x00490e50(p_scene);
    reinterpret_cast<CDaviGameObjectGraphicalVehicle*>(this)->Unk0x004b74a0(p_scene);
    m_part->Unk0x00490e50(p_scene);
    bool shown;
    {
        CDaviRCPtr<CDaviGameState> value(m_value);
        shown = value.Get() != 0;
    }
    if (shown) {
        CDaviRCPtr<CUnkSliderShape> shape(m_shape);
        float time = shape->m_unk0x30;
        CDaviRCPtr<CDaviGameState> node(m_value.Get());
        reinterpret_cast<CUnkSceneNode*>(node.Get())->Unk0x0056af70(time, true);
    }
}
