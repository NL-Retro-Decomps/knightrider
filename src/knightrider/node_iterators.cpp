// Objects that go through a node of a scene and all below it. CDaviNiObjectIterator, CDaviShadowSkinIterator and
// CDaviRaceChunkSystemIteratorStaticGeom and
// CDaviNiObjectIteratorRemoveGraphics are the game's names (from its RTTI), the others are ours.

#define NODE_POINTER_IS_PASSED_ON
#include "node_pointer.h"
#include "davi_array.h"

struct IniUse;

// The row of pointers of which the linker kept the constructor. 0x004affb0 calls it, so the class is specialized as a whole, and
// before ini_file.h uses it.
template <>
class DaviArray<IniUse*> {
public:
    DaviArray(); // 0x004a8570, ini_statistics.cpp
    ~DaviArray()
    {
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    IniUse** m_items; // 0x00
    int m_count;      // 0x04
    int m_capacity;   // 0x08
};

#include "davi_string.h"
#include "davi_setting.h"
#include "ini_file.h"

class CUnkOwnCounted {
public:
    virtual ~CUnkOwnCounted();

    void Unk0x00403d90()
    {
        if (--m_refCount == 0) {
            delete this;
        }
    }

    int m_refCount; // 0x04
};

// Many files call this one.
// TEMPLATE: KNIGHTRIDER 0x00403d90
// CUnkOwnCounted::Unk0x00403d90

struct CUnkFoundPart {
    ~CUnkFoundPart()
    {
        if (m_object) {
            m_object->Unk0x00403d90();
        }
    }

    CUnkOwnCounted* m_object; // 0x00
};

// The steps are LIKELY: with this many, the compiler stops putting the calls in place where the original does.
struct CUnkFoundRow {
    CUnkFoundRow() : m_items(0), m_count(0), m_capacity(0) {}
    ~CUnkFoundRow() { DropAll(); }

    void DropAll() { Clear(); }
    void Clear()
    {
        DestroyItems(m_items, m_items + m_count);
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CUnkFoundPart* m_items; // 0x00
    int m_count;            // 0x04
    int m_capacity;         // 0x08
};

class CDaviNiObjectIterator {
public:
    CDaviNiObjectIterator() {}
    virtual void Unk0x00(CUnkOwnCounted* p_node, int p_unk) = 0;
    virtual ~CDaviNiObjectIterator() {}
    virtual void Unk0x00489910(void* p_node); // node_iterator_step.cpp

    CUnkFoundRow m_found; // 0x04
};

// VTABLE: KNIGHTRIDER 0x0060e5e0
// class CDaviNiObjectIterator

// Shared with the other iterators.
// SYNTHETIC: KNIGHTRIDER 0x004c0280
// CDaviNiObjectIterator::`scalar deleting destructor'

class CUnkCountedNode {
public:
    virtual ~CUnkCountedNode();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// The counted pointer to a node, as a parameter: here the function that gets it releases it.
inline CDaviRCPtr<NiNode>::~CDaviRCPtr()
{
    CUnkCountedNode* object = reinterpret_cast<CUnkCountedNode*>(m_object);
    if (object) {
        object->Release();
    }
}

class CShadowSkin;

// VTABLE: KNIGHTRIDER 0x00612c48
class CDaviShadowSkinIterator : public CDaviNiObjectIterator {
public:
    CDaviShadowSkinIterator(bool p_unk0x10, CShadowSkin* p_target, int p_unk0x18)
        : m_unk0x10(p_unk0x10), m_target(p_target), m_unk0x18(p_unk0x18)
    {
    }
    virtual void Unk0x00(CUnkOwnCounted* p_node, int p_unk);

    bool m_unk0x10;    // 0x10
    CShadowSkin* m_target; // 0x14
    int m_unk0x18;     // 0x18
};

// Goes through a node and what is below it for a shadow.
// FUNCTION: KNIGHTRIDER 0x004b3000
void Unk0x004b3000(CDaviRCPtr<NiNode> p_node, CShadowSkin* p_target, int p_unk0, bool p_unk1)
{
    CDaviShadowSkinIterator iterator(p_unk1, p_target, p_unk0);
    iterator.Unk0x00489910(reinterpret_cast<CUnkCountedNode*>(p_node.m_object));
}

class CUnkChunkSystem;

class CUnk0x004b5270 {
public:
    void* Unk0x004b5270(const DaviString& p_name); // name_lookups.cpp: the type of that name
};

// The application, as far as it is used here.
struct CUnkChunkApplication {
    char m_unk0x00[0x0c];
    void* m_unk0x0c; // 0x0c: LIKELY the renderer, as in hud_parts.h
};

// What the iterator has at 0x18: the p_game that chunk_system_setup.cpp passes on.
struct CUnkChunkContext {
    char m_unk0x00[0x08];
    CUnkChunkApplication* m_application; // 0x08: LIKELY, as in race_chunk_viz_loading.cpp
    CUnk0x004b5270* m_level;             // 0x0c
};

// VTABLE: KNIGHTRIDER 0x00612a88
class CDaviRaceChunkSystemIteratorStaticGeom : public CDaviNiObjectIterator {
public:
    CDaviRaceChunkSystemIteratorStaticGeom(bool p_unk0x10, CUnkChunkSystem* p_target, int p_unk0x18)
        : m_unk0x10(p_unk0x10), m_target(p_target), m_unk0x18(p_unk0x18)
    {
    }
    virtual void Unk0x00(CUnkOwnCounted* p_node, int p_unk);
    void Unk0x004affb0(class CUnkIteratedNode* p_node, bool* p_further);

    bool m_unk0x10;    // 0x10
    CUnkChunkSystem* m_target; // 0x14
    int m_unk0x18;     // 0x18

    CUnkChunkContext* Context() const { return reinterpret_cast<CUnkChunkContext*>(m_unk0x18); }
    CUnk0x004b5270* Level() const { return Context()->m_level; }
};

// The same for the pieces of a track.
// FUNCTION: KNIGHTRIDER 0x004aff00
void Unk0x004aff00(CDaviRCPtr<NiNode> p_node, CUnkChunkSystem* p_target, int p_unk0, bool p_unk1)
{
    CDaviRaceChunkSystemIteratorStaticGeom iterator(p_unk1, p_target, p_unk0);
    iterator.Unk0x00489910(reinterpret_cast<CUnkCountedNode*>(p_node.m_object));
}

// The run-time type of the scene graph's objects, a chain up to the root.
struct CUnkIteratedType {
    const char* m_name;             // 0x00
    const CUnkIteratedType* m_base; // 0x04
};

class CUnkIteratedNode {
public:
    virtual void Delete(int p_flags);
    virtual const CUnkIteratedType* GetType() const;

    bool IsType(const void* p_type) const
    {
        for (const CUnkIteratedType* type = GetType(); type; type = type->m_base) {
            if (type == p_type) {
                return true;
            }
        }
        return false;
    }

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            Delete(1);
        }
    }

    int m_refs; // 0x04
};

struct CUnkNodeHolder {
    CUnkNodeHolder(CUnkIteratedNode* p_node) : m_node(p_node) { m_node->AddRef(); }
    ~CUnkNodeHolder() { m_node->Release(); }

    CUnkIteratedNode* m_node; // 0x00
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp
class CUnkRtti;
extern CUnkRtti g_unk0x0065cd78; // the type of a shape, of leaf_methods_eleven.cpp

int Unk0x00484500(); // trivial_methods.cpp: the application

class CUnk0x00483ec0 {
public:
    CDaviSettingList* Unk0x00483ec0(); // render_options.cpp: the settings file
};

// GLOBAL: KNIGHTRIDER 0x0065ab21
bool g_unk0x0065ab21;

// GLOBAL: KNIGHTRIDER 0x0063a7c8
bool g_unk0x0063a7c8 = true;

// Whether pieces of an unknown kind are skipped, as the settings file says.
inline bool IgnoreUnknownChunks()
{
    if (!g_unk0x0065ab21) {
        g_unk0x0065ab21 = true;
        g_unk0x0063a7c8 = reinterpret_cast<IniSection*>(
            reinterpret_cast<CUnk0x00483ec0*>(Unk0x00484500())->Unk0x00483ec0()->Unk0x004dc210("ChunkSystem"))
                              ->GetBoolOrAdd("IgoreUnknownChunks", g_unk0x0063a7c8);
    }
    return g_unk0x0063a7c8;
}

struct CUnkPlace3 {
    int m_x;
    int m_y;
    int m_z;
};

// What the name of a node says about a piece of the track. The class is in the game's RTTI, its members are ours and have the
// names of CUnkNamedPlace in numbered_name_parsing.cpp.
class CDaviRaceChunk {
public:
    // VTABLE: KNIGHTRIDER 0x00612a98
    class Info {
    public:
        Info() : m_found(false) {}
        virtual bool Unk0x004ad4e0(CUnkIteratedNode* p_node, int p_texture);

        bool m_found;       // 0x04
        int m_number;       // 0x08
        bool m_placed;      // 0x0c
        CUnkPlace3 m_place; // 0x10
        int m_count;        // 0x1c
        bool m_taken;       // 0x20
    };
};

// Whether the texture is one of the first, up to number 3. The node is not used.
// FUNCTION: KNIGHTRIDER 0x004ad4e0
bool CDaviRaceChunk::Info::Unk0x004ad4e0(CUnkIteratedNode* p_node, int p_texture)
{
    return p_texture <= 3;
}

struct CUnkNodeAt;
struct CUnkNamedPlace;
struct CUnkKindList;
class CUnkNode;
class CUnkNiObject;
class CUnkTrackNode;

bool Unk0x004ad4f0(CUnkNodeAt* p_node, CUnkNamedPlace* p_place); // numbered_name_parsing.cpp
bool Unk0x004ad3c0(const DaviString& p_name, int* p_channel, int* p_texture, int p_unk); // numbered_name_parsing.cpp
DaviString Unk0x004bdf70(void* p_node);        // small_forwards.cpp: the name of a node
void* Unk0x004bac50(CUnkNode* p_node);         // leaf_methods_three.cpp: the object that belongs to a node
bool Unk0x004b5ec0(CUnkKindList* p_list);      // leaf_methods_three.cpp: whether there is a shape below it
int Unk0x004ad240(const DaviString& p_name);   // leaf_methods_three.cpp: the number in the name of a chunk
int Unk0x0048e970(CUnkNiObject* p_node, void* p_unk); // triangle_shape_walk.cpp
DaviString Unk0x0048df10(void* p_from);        // hundred_byte_methods.cpp: the text a node carries
DaviString Unk0x0048e3d0(void* p_unk, const char* p_section, const char* p_key, const char* p_default); // scene_node_texts.cpp

extern const char g_unk0x00610d8c[]; // the empty text, of sound_and_pad_settings.cpp

class CUnk0x004820c0 {
public:
    int Unk0x004820c0(); // trivial_methods.cpp: the name
};

class CUnkDelimitedChunks {
public:
    void Unk0x004ae000(CUnkTrackNode* p_node); // chunk_delimiter_reading.cpp
};

// The type of an object, and the object, as far as they are used here.
struct CUnkTypeNamed {
    char m_unk0x00[0x08];
    DaviString m_name; // 0x08
};

struct CUnkTyped {
    char m_unk0x00[0x6c];
    CUnkTypeNamed* m_type; // 0x6c
};

class CUnkChunkRanges {
public:
    void Unk0x004abcd0(IniSection* p_section); // chunk_ranges.cpp
};

class CUnkHeldRow;
class CUnkHeldRows {
public:
    void Unk0x004b3c50(const CUnkHeldRow& p_item); // held_row_adding.cpp
};

// A landmark with its ranges of chunks.
struct CUnkLandmark {
    CUnkLandmark(CUnkCountedNode* p_node) : m_node(p_node) {}

    CDaviRCPtr<CUnkCountedNode> m_node; // 0x00
    DaviArray<IniUse*> m_ranges;        // 0x04: by the name of the kept constructor; the items are pairs, from and to (0x004abcd0)
};

inline DaviString TextOf(CUnkIteratedNode* p_node)
{
    return Unk0x0048df10(p_node);
}

// Found by searching: with these two as functions, and the text in a local of each, the code is that of the original. So is the
// member Level() of the iterator.
inline int CompareNames(const DaviString& p_name, const char* p_text)
{
    DaviString other(p_text);
    return _strcmpi(p_name.Text(), other.Text());
}

inline bool IsLandmark(CUnkIteratedNode* p_node)
{
    DaviString text = Unk0x0048e3d0(p_node, "General", "IsLandmark", "0");
    return text.ToBool();
}

struct CUnkNodePlace {
    char m_unk0x00[0x1c];
    CUnkPlace3 m_place; // 0x1c
};

// Reads the texture and the channel out of the name of a node.
inline bool ReadTextureName(CUnkIteratedNode* p_node, CDaviRaceChunk::Info& p_info)
{
    DaviString name = Unk0x004bdf70(p_node);
    int channel;
    int texture;
    if (Unk0x004ad3c0(name, &channel, &texture, 0)) {
        p_info.m_found = true;
        p_info.m_count = 0;
        p_info.m_placed = false;
        p_info.m_place = reinterpret_cast<CUnkNodePlace*>(p_node)->m_place;
        p_info.m_number = channel;
        p_info.m_taken = p_info.Unk0x004ad4e0(p_node, texture);
        return true;
    }
    p_info.m_found = false;
    return false;
}

// Looks what a group of the track is. A delimiter of chunks goes to the track, and so does a landmark, with the ranges of chunks in
// its text: "LandmarkRange0" and on, until ten in a row are missing. For these, and for a group of any other type, it also clears
// the flag of its caller.
// Quirk of the original: what it reads from the names "CHC" and "Tex" goes into a local that nothing reads.
// FUNCTION: KNIGHTRIDER 0x004affb0
void CDaviRaceChunkSystemIteratorStaticGeom::Unk0x004affb0(CUnkIteratedNode* p_node, bool* p_further)
{
    DaviString typeName;
    CDaviRaceChunk::Info info;
    CUnkTypeNamed* type = 0;
    CUnkTyped* object = static_cast<CUnkTyped*>(Unk0x004bac50(reinterpret_cast<CUnkNode*>(p_node)));
    if (object) {
        type = object->m_type;
        typeName = type->m_name;
    }
    if (!type) {
        typeName = Unk0x0048e3d0(p_node, "General", "Type", g_unk0x00610d8c);
        if (strcmp(typeName.Text(), g_unk0x00610d8c) != 0) {
            type = static_cast<CUnkTypeNamed*>(Level()->Unk0x004b5270(typeName));
        }
    }
    if (type) {
        if (CompareNames(type->m_name, "DaviChunkDelimiter") == 0) {
            reinterpret_cast<CUnkDelimitedChunks*>(m_target)->Unk0x004ae000(reinterpret_cast<CUnkTrackNode*>(p_node));
            *p_further = false;
            return;
        }
        *p_further = false;
        return;
    }
    if (IsLandmark(p_node)) {
        CDaviIniFakeFile file("", TextOf(p_node));
        CUnkLandmark landmark(reinterpret_cast<CUnkCountedNode*>(p_node));
        unsigned int missing = 0;
        int i = 0;
        do {
            IniSection* section = file.FindSection(DaviString::Format("LandmarkRange%d", i).Text());
            if (section) {
                reinterpret_cast<CUnkChunkRanges*>(&landmark)->Unk0x004abcd0(section);
                if (missing > 0) {
                    missing = 0;
                }
            }
            else {
                missing++;
            }
            i++;
        } while (missing < 10);
        reinterpret_cast<CUnkHeldRows*>(reinterpret_cast<char*>(m_target) + 0x14)
            ->Unk0x004b3c50(reinterpret_cast<const CUnkHeldRow&>(landmark));
        Unk0x0048e970(reinterpret_cast<CUnkNiObject*>(p_node), Context()->m_application->m_unk0x0c);
        *p_further = false;
        return;
    }
    if (!Unk0x004ad4f0(reinterpret_cast<CUnkNodeAt*>(p_node), reinterpret_cast<CUnkNamedPlace*>(&info))) {
        if (!ReadTextureName(p_node, info)) {
            info.m_found = false;
            if (Unk0x004b5ec0(reinterpret_cast<CUnkKindList*>(p_node))) {
                int number = Unk0x004ad240(
                    reinterpret_cast<const char*>(reinterpret_cast<CUnk0x004820c0*>(p_node)->Unk0x004820c0()));
                if (number < 0) {
                    // The original drops the answer too: this only reads the setting, the first time.
                    IgnoreUnknownChunks();
                }
            }
        }
    }
}

// FUNCTION: KNIGHTRIDER 0x004b03d0
void CDaviRaceChunkSystemIteratorStaticGeom::Unk0x00(CUnkOwnCounted* p_node, int p_unk)
{
    CUnkIteratedNode* node = reinterpret_cast<CUnkIteratedNode*>(p_node);
    if (node && node->IsType(&g_unk0x0065cdb0)) {
        CUnkNodeHolder group(node);
        Unk0x004affb0(node, reinterpret_cast<bool*>(p_unk));
    }
    else if (node && node->IsType(&g_unk0x0065cd78)) {
        if (IgnoreUnknownChunks()) {
            node->AddRef();
            node->Release();
        }
    }
}

// VTABLE: KNIGHTRIDER 0x0060e5f0
class CUnkCountIterator : public CDaviNiObjectIterator {
public:
    CUnkCountIterator(bool p_unk0x10, int p_unk0x14) : m_unk0x10(p_unk0x10), m_unk0x14(p_unk0x14), m_result(0) {}
    virtual void Unk0x00(CUnkOwnCounted* p_node, int p_unk);

    bool m_unk0x10; // 0x10
    int m_unk0x14;  // 0x14
    int m_result;   // 0x18
};

// FUNCTION: KNIGHTRIDER 0x00406c00
int Unk0x00406c00(CDaviRCPtr<NiNode> p_node, int p_unk0, bool p_unk1)
{
    CUnkCountIterator iterator(p_unk1, p_unk0);
    iterator.Unk0x00489910(reinterpret_cast<CUnkCountedNode*>(p_node.m_object));
    return iterator.m_result;
}

class CDaviGameState : public CUnkCountedNode {};

struct CUnkTakenShapes {
    void* m_items; // 0x00
    int m_count;   // 0x04
};

// Takes the shapes it comes across. Its function is in list_takes_and_removes.cpp.
// VTABLE: KNIGHTRIDER 0x006152fc
class CUnkShapeIterator : public CDaviNiObjectIterator {
public:
    CUnkShapeIterator(int p_unk0x14, CUnkTakenShapes* p_shapes) : m_unk0x14(p_unk0x14), m_shapes(p_shapes), m_unk0x1c(0)
    {
        m_unk0x10 = false;
    }
    virtual void Unk0x00(CUnkOwnCounted* p_node, int p_unk);

    bool m_unk0x10;            // 0x10
    int m_unk0x14;             // 0x14
    CUnkTakenShapes* m_shapes; // 0x18
    int m_unk0x1c;             // 0x1c
};

// Gives the number of shapes after the ones of this node have been added.
// FUNCTION: KNIGHTRIDER 0x005136e0
int Unk0x005136e0(int p_unk0, CDaviRCPtr<CDaviGameState> p_node, int p_unk1, int p_unk2)
{
    CUnkTakenShapes* shapes = reinterpret_cast<CUnkTakenShapes*>(p_unk1);
    CUnkShapeIterator iterator(p_unk0, shapes);
    iterator.Unk0x00489910(p_node.Get());
    return iterator.m_shapes->m_count;
}

// GLOBAL: KNIGHTRIDER 0x0065ad55
bool g_unk0x0065ad55;
// GLOBAL: KNIGHTRIDER 0x0065ad56
bool g_unk0x0065ad56;
// GLOBAL: KNIGHTRIDER 0x0065ad57
bool g_unk0x0065ad57;
// GLOBAL: KNIGHTRIDER 0x0063b0bd
bool g_unk0x0063b0bd = true;

// A class in between without anything of its own, which the game's RTTI does not have. With it the destructors nest
// as deep as in the original.
class CUnkAskingBase : public CDaviNiObjectIterator {
public:
    ~CUnkAskingBase() {}
};

// VTABLE: KNIGHTRIDER 0x006133bc
class CDaviNiObjectIteratorRemoveGraphics : public CUnkAskingBase {
public:
    CDaviNiObjectIteratorRemoveGraphics(bool p_unk0x10) : m_unk0x10(p_unk0x10) {}
    virtual void Unk0x00(CUnkOwnCounted* p_node, int p_unk); // node_iterator_remove_graphics.cpp

    bool m_unk0x10; // 0x10
};

// Asks something of a node and all below it. The answer is left in a global by the iterator.
// FUNCTION: KNIGHTRIDER 0x004c01a0
bool Unk0x004c01a0(CDaviRCPtr<CDaviGameState> p_node, bool p_unk)
{
    if (g_unk0x0065ad55) {
        return false;
    }
    g_unk0x0065ad57 = p_unk;
    CDaviNiObjectIteratorRemoveGraphics iterator(false);
    g_unk0x0063b0bd = true;
    g_unk0x0065ad56 = false;
    iterator.Unk0x00489910(p_node.Get());
    return g_unk0x0065ad56;
}
