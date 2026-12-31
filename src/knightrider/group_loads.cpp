// Loading an object that has to be a group of the scene graph. All names are ours.

#include "davi_rc_ptr.h"
#include "davi_string.h"
#define NODE_POINTER_IS_PASSED_ON
#include "node_pointer.h"

struct CUnkRtti {
    const char* m_name; // 0x00
    CUnkRtti* m_base;   // 0x04
};

// Counted like a CDaviRC, but the release leaves the count alone before the delete.
class CUnkKindObject {
public:
    virtual ~CUnkKindObject();
    virtual const CUnkRtti* GetKind() const; // 0x04

    void AddRef() { m_refs++; }
    __forceinline void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkFreedItem : public CUnkKindObject {};

class CUnkLoadSource {
public:
    CUnkFreedItem* Unk0x0058be40(); // leaf_methods_three.cpp
};

// The holder whose destructor is in target_settings.cpp.
class CUnkHullPartPtr {
public:
    CUnkHullPartPtr(CUnkFreedItem* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkHullPartPtr();

    CUnkFreedItem* m_object;
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp
extern int g_unk0x0065d208; // how the next object is loaded

static inline CDaviRCPtr<CUnkFreedItem> LoadWhole(CUnkLoadSource* p_source)
{
    int before = g_unk0x0065d208;
    g_unk0x0065d208 = 1;
    CUnkHullPartPtr loaded = p_source->Unk0x0058be40();
    g_unk0x0065d208 = before;
    return loaded.m_object;
}

static inline bool IsKindIn(const CUnkKindObject* p_object, const void* p_kind)
{
    for (const CUnkRtti* kind = p_object->GetKind(); kind; kind = kind->m_base) {
        if (kind == p_kind) {
            return true;
        }
    }
    return false;
}

static inline CUnkFreedItem* CastKind(const void* p_kind, CUnkFreedItem* p_object)
{
    return p_object ? (IsKindIn(p_object, p_kind) ? p_object : 0) : 0;
}

// A reader of scene files, of the engine. Its functions are only declared.
class CUnkStream {
public:
    CUnkStream();
    ~CUnkStream();
    bool Unk0x0059a450(const char* p_path);

    char m_unk0x00[0x54];
    CUnkFreedItem** m_objects; // 0x54
    int m_unk0x58;
    unsigned int m_count;      // 0x5c
    char m_unk0x60[0x98 - 0x60];

    CUnkFreedItem* First() const
    {
        CUnkFreedItem* first = 0;
        if (m_count > 0) {
            first = m_objects[0];
        }
        return first;
    }
};

// GLOBAL: KNIGHTRIDER 0x0065d05c
int g_unk0x0065d05c;
// GLOBAL: KNIGHTRIDER 0x0065d0c8
bool g_unk0x0065d0c8;

class CUnkGroupOwner {
public:
    CDaviRCPtr<CUnkFreedItem> Unk0x00488c30();

    char m_unk0x00[0x0c];
    CUnkLoadSource* m_source; // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x0048e8b0
CDaviRCPtr<CUnkFreedItem> Unk0x0048e8b0(CUnkLoadSource* p_source)
{
    CDaviRCPtr<CUnkFreedItem> loaded = LoadWhole(p_source);
    CDaviRCPtr<CUnkFreedItem> group = CastKind(&g_unk0x0065cdb0, loaded.Get());
    return group;
}

// FUNCTION: KNIGHTRIDER 0x00488c30
CDaviRCPtr<CUnkFreedItem> CUnkGroupOwner::Unk0x00488c30()
{
    CDaviRCPtr<CUnkFreedItem> loaded = LoadWhole(m_source);
    CDaviRCPtr<CUnkFreedItem> group = CastKind(&g_unk0x0065cdb0, loaded.Get());
    return group;
}

// FUNCTION: KNIGHTRIDER 0x00488fd0
CDaviRCPtr<CUnkFreedItem> Unk0x00488fd0(const DaviString& p_path)
{
    CUnkStream stream;
    g_unk0x0065d05c = 0;
    g_unk0x0065d0c8 = false;
    if (!stream.Unk0x0059a450(p_path.Text())) {
        return 0;
    }
    CDaviRCPtr<CUnkFreedItem> loaded = stream.First();
    return loaded;
}

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x00489070
CDaviRCPtr<CUnkFreedItem> Unk0x00489070(const DaviString& p_path)
{
    CUnkStream stream;
    g_unk0x0065d05c = 0;
    g_unk0x0065d0c8 = false;
    if (!stream.Unk0x0059a450(p_path.Text())) {
        return 0;
    }
    CDaviRCPtr<CUnkFreedItem> group = stream.m_count > 0 ? CastKind(&g_unk0x0065cdb0, stream.m_objects[0]) : 0;
    return group;
}
#pragma auto_inline(on)

int Unk0x00484500(); // the application

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // the path of a file
};

class CUnkHeldList;
bool Unk0x0051dc10(CUnkHeldList* p_list); // leaf_methods_three.cpp

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b1f0();
    void Unk0x0056b5b0();
};

class CUnkModelLoader {
public:
    CDaviRCPtr<CUnkFreedItem> Unk0x004896a0(const DaviString& p_path, int p_mode);
};

// A node that takes a loaded model.
class CUnkModelNode {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Unk0x60(int p_first, int p_second);
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Unk0x9c(CUnkFreedItem* p_item, int p_index);
};

#pragma auto_inline(off)
// STUB: KNIGHTRIDER 0x004896a0
CDaviRCPtr<CUnkFreedItem> CUnkModelLoader::Unk0x004896a0(const DaviString& p_path, int p_mode)
{
    return 0;
}
#pragma auto_inline(on)

// Loads the file of a model and hands it to the node.
// FUNCTION: KNIGHTRIDER 0x0051daf0
bool Unk0x0051daf0(CUnkModelNode* p_node, const DaviString& p_name, CUnkModelLoader* p_loader)
{
    if (!p_node) {
        return false;
    }
    Unk0x0051dc10(reinterpret_cast<CUnkHeldList*>(p_node));
    DaviString path = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(p_name, "MenuNif");
    CDaviRCPtr<CUnkFreedItem> model;
    if (p_loader) {
        model = p_loader->Unk0x004896a0(path, 0);
    }
    else {
        model = Unk0x00489070(path);
    }
    p_node->Unk0x9c(model.Get(), 0);
    p_node->Unk0x60(0, 1);
    reinterpret_cast<CUnkSceneNodeTimer*>(p_node)->Unk0x0056b1f0();
    reinterpret_cast<CUnkSceneNodeTimer*>(p_node)->Unk0x0056b5b0();
    return true;
}

extern int g_unk0x0065cea8; // the type of an object of a model file, of name_links.cpp

class CDaviGameState;
class CUnkSceneNode;
bool Unk0x0048deb0(CDaviRCPtr<CUnkSceneNode> p_scene, CDaviGameState* p_state); // leaf_methods_three.cpp

class CUnkSceneNode {
public:
    void Unk0x0056af70(float p_time, bool p_unk); // maker_factory_methods.cpp
};

class CLeaf0x00423470 {
public:
    int Unk0x00423470(); // leaf_getters_50.cpp: the node, when there is one
};

// A widget that shows the model of a file.
class CUnkModelShower {
public:
    void Unk0x0049bea0();

    DaviString Name() const { return m_name; }
    CUnkModelNode* Node() const { return m_hasNode ? m_node : 0; }

    char m_unk0x00[0x94];
    bool m_hasNode; // 0x94
    char m_unk0x95[0x98 - 0x95];
    CUnkModelNode* m_node; // 0x98
    char m_unk0x9c[0x250 - 0x9c];
    DaviString m_name;                      // 0x250
    CDaviRCPtr<CUnkFreedItem> m_model; // 0x254
};

// Loads the named model and hands it to the node in place of the old one.
// Does not match yet: the three temporary strings are in other places on the stack.
// FUNCTION: KNIGHTRIDER 0x0049bea0
void CUnkModelShower::Unk0x0049bea0()
{
    DaviString path = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())->Unk0x004844c0(Name(), "MenuNif");
    CUnkStream stream;
    if (stream.Unk0x0059a450(path.Text())) {
        CUnkFreedItem* object = stream.m_objects[0];
        if (object && IsKindIn(object, &g_unk0x0065cea8)) {
            if (m_model.Get()) {
                typedef bool (*Remove)(CDaviRCPtr<NiNode>, CUnkFreedItem*);
                reinterpret_cast<Remove>(Unk0x0048deb0)(
                    CDaviRCPtr<NiNode>(reinterpret_cast<NiNode*>(
                        reinterpret_cast<CLeaf0x00423470*>(this)->Unk0x00423470())),
                    m_model.Get());
                m_model = 0;
            }
            m_model = CastKind(&g_unk0x0065cea8, object);
            Node()->Unk0x9c(m_model.Get(), 0);
            reinterpret_cast<CUnkSceneNode*>(Node())->Unk0x0056af70(0.0f, true);
            reinterpret_cast<CUnkSceneNodeTimer*>(Node())->Unk0x0056b1f0();
            reinterpret_cast<CUnkSceneNodeTimer*>(Node())->Unk0x0056b5b0();
        }
    }
}
