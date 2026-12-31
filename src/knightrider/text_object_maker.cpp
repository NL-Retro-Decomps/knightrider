// What makes an object of a level from the settings of a scene node, kept as text. CDaviIniFakeFile,
// CDaviObjectRefProp, CDaviGameState, CDaviRC and CDaviRCPtr are the game's names (from its RTTI); the other names
// are ours.

#define DAVI_RC_CALLS_RELEASE

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "ini_file.h"

DaviString Unk0x0048dda0(void* p_node); // small_forwards.cpp: the name of the node
DaviString Unk0x0048df10(void* p_from); // hundred_byte_methods.cpp: its settings as text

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

// The linker kept one copy of equal copy constructors, the one of game_state_tree.cpp: it is declared here.
template <>
CDaviRCPtr<CDaviGameState>::CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

class CDaviObjectWithRefProp;

class CDaviObjectRefProp : public CDaviRC {
public:
    CDaviObjectWithRefProp* m_object; // 0x08
};


class CDaviObjectWithRefProp {
public:
    virtual void Delete(int p_flags);
    CDaviRCPtr<CDaviObjectRefProp> Unk0x004da710(); // object_ref_prop.cpp
};

class CFixedProperty : public CDaviRC {
public:
    CDaviObjectWithRefProp* m_object; // 0x08
};

// Its end is in ini_file_system.cpp.
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    CDaviRCPtr(CFixedProperty* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CDaviRCPtr();

    void operator=(CFixedProperty* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_object;
    }

    void operator=(const CDaviRCPtr<CFixedProperty>& p_other)
    {
        if (p_other.m_object) {
            p_other.m_object->AddRef();
        }
        if (m_object) {
            m_object->Release();
        }
        m_object = p_other.m_object;
    }

    CFixedProperty* operator->() const { return m_object; }
    CFixedProperty* Get() const { return m_object; }

private:
    CFixedProperty* m_object; // 0x00
};

// The number of pointers to an object, as leaf_getters_100d.cpp has it.
class CLeaf0x00401c60 {
public:
    int Unk0x00401c60();
};

// Here the end of the weak pointer is put in place.
template <>
inline CDaviRCPtr<CDaviObjectRefProp>::~CDaviRCPtr()
{
    CDaviObjectRefProp* proxy = m_object;
    if (proxy) {
        CDaviObjectWithRefProp* object = proxy->m_object;
        if (object && reinterpret_cast<CLeaf0x00401c60*>(object)->Unk0x00401c60() == 1) {
            object->Delete(1);
        }
    }
    reinterpret_cast<CDaviRCPtr<CFixedProperty>*>(this)->~CDaviRCPtr<CFixedProperty>();
}

class CUnkStateMaker {
public:
    void* Unk0x004bded0(
        CDaviRCPtr<CDaviGameState> p_state, int p_first, int p_second, int p_third); // state_maker_forward.cpp
};

class CUnkLevelObjects {
public:
    virtual ~CUnkLevelObjects();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }
    void Unk0x004b5560(void* p_object); // effect_and_wheel_makers.cpp

    int m_refs; // 0x04
};

struct CUnkNodeKind {
    int m_unk0x00[2];
    int Number() const { return m_unk0x08; }

    int m_unk0x08; // 0x08
};

class CUnkTextObjectMaker {
public:
    void Unk0x004b6560(CUnkNodeKind* p_kind, CDaviRCPtr<CUnkLevelObjects> p_level);

    CDaviRCPtr<CDaviGameState> m_state; // 0x00
    CUnkStateMaker* m_type;             // 0x04
    CDaviRCPtr<CDaviRC> m_object;       // 0x08
};

// FUNCTION: KNIGHTRIDER 0x004b6560
void CUnkTextObjectMaker::Unk0x004b6560(CUnkNodeKind* p_kind, CDaviRCPtr<CUnkLevelObjects> p_level)
{
    DaviString name = Unk0x0048dda0(m_state.Get());
    DaviString text = Unk0x0048df10(m_state.Get());
    CDaviIniFakeFile file(name, text);
    CDaviObjectWithRefProp* object = static_cast<CDaviObjectWithRefProp*>(m_type->Unk0x004bded0(
        m_state, reinterpret_cast<int>(&file), reinterpret_cast<int>(p_level.Get()), p_kind->Number()));
    if (object) {
        p_level->Unk0x004b5560(object);
        CDaviRCPtr<CDaviRC> ref(object->Unk0x004da710().Get());
        m_object = ref;
    }
}
