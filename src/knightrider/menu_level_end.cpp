// The destructor of CDaviMenuLevel. The class names CDaviMenuLevel and CDaviGameLevel are the game's (from its
// RTTI); the other names are ours. CDaviRC is declared here without bodies, so that its functions stay calls.

#include "davi_string.h"

class CDaviRC {
public:
    void DeleteThis();
    void Release();

    virtual ~CDaviRC();

    // The same as Release, put in place.
    __forceinline void Drop()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }

    int m_refs; // 0x04
};

// A counted pointer whose destructor calls Release.
struct CUnkLevelPointer {
    ~CUnkLevelPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CDaviRC* m_object;
};

class CFixedProperty;
template <class T>
class CDaviRCPtr;
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    CDaviRCPtr() : m_object(0) {}
    ~CDaviRCPtr()
    {
        if (m_object) {
            m_object->Drop();
        }
    }
    void operator=(const CDaviRCPtr<CFixedProperty>& p_other);

    CDaviRC* m_object;
};

class CDaviGameObject;
template <class T>
class CDaviObjectPtr {
public:
    ~CDaviObjectPtr();

    void* m_object;
};

struct CUnkAttachedPtr;
template <class T>
class DaviArray;

// The list that is emptied through its own function, declared as a whole.
template <>
class DaviArray<CUnkAttachedPtr> {
public:
    ~DaviArray() { Clear(true); }
    void Clear(bool p_free);

    void* m_items;  // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

class CUnkLevelScene {
public:
    ~CUnkLevelScene();
};

class CDaviGameLevel {
public:
    virtual ~CDaviGameLevel();

    char m_unk0x04[0x60 - 4];
    CDaviRCPtr<CFixedProperty> m_current; // 0x60
    char m_unk0x64[0x80 - 0x64];
};

// VTABLE: KNIGHTRIDER 0x00612320
class CDaviMenuLevel : public CDaviGameLevel {
public:
    virtual ~CDaviMenuLevel();

    DaviArray<CUnkAttachedPtr> m_attached; // 0x80
    char m_unk0x8c[0x94 - 0x8c];
    CUnkLevelPointer m_target;                 // 0x94
    CDaviObjectPtr<CDaviGameObject> m_first;   // 0x98
    DaviString m_name;                         // 0x9c
    CDaviObjectPtr<CDaviGameObject> m_second;  // 0xa0
    CUnkLevelScene* m_scene;                   // 0xa4
    CUnkLevelPointer m_third;                  // 0xa8
    CUnkLevelPointer m_fourth;                 // 0xac
    CUnkLevelPointer m_fifth;                  // 0xb0
    CUnkLevelPointer m_sixth;                  // 0xb4
    CUnkLevelPointer m_seventh;                // 0xb8
};

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x0058d450
// CUnkLevelScene::~CUnkLevelScene

CUnkLevelScene::~CUnkLevelScene()
{
}
#pragma auto_inline(on)

// FUNCTION: KNIGHTRIDER 0x0049e9f0
CDaviMenuLevel::~CDaviMenuLevel()
{
    m_current = CDaviRCPtr<CFixedProperty>();
    m_attached.Clear(false);
    if (m_target.m_object) {
        m_target.m_object->Drop();
    }
    m_target.m_object = 0;
    if (m_scene) {
        delete m_scene;
    }
    m_scene = 0;
    if (m_third.m_object) {
        m_third.m_object->Drop();
    }
    m_third.m_object = 0;
    if (m_fourth.m_object) {
        m_fourth.m_object->Release();
    }
    m_fourth.m_object = 0;
    if (m_fifth.m_object) {
        m_fifth.m_object->Release();
    }
    m_fifth.m_object = 0;
    if (m_sixth.m_object) {
        m_sixth.m_object->Release();
    }
    m_sixth.m_object = 0;
    if (m_seventh.m_object) {
        m_seventh.m_object->Release();
    }
    m_seventh.m_object = 0;
}

// SYNTHETIC: KNIGHTRIDER 0x0049e9d0
// CDaviMenuLevel::`scalar deleting destructor'
