// How the part of the screen with the subtitles gets its strips, its two lines of text and its scenes of who speaks.
// CAppCameraPropertyStaticSubtitles, CDaviNiScene, CDaviNiCamera, CFixedProperty and the names that start with Ni are the
// game's (from its RTTI), LIKELY NiScreenPolygon (see screen_polygon_item.cpp). CUnkPropertyA is its NiZBufferProperty
// (vtable 0x0060e468) and CUnkPropertyB its NiVertexColorProperty (vtable 0x0060e4d8). The names of the settings are the
// game's too; the other names are ours.

#define DAVI_RC_CALLS_DELETE_THIS
#include "davi_array.h"
#include "davi_memory.h"
#include "hud_parts.h"

void Unk0x00557ae7(const char* p_text, const char* p_file, unsigned int p_line); // the engine's: a check that failed

#pragma auto_inline(off)
// LIBRARY: KNIGHTRIDER 0x00557ae7
// Unk0x00557ae7
void Unk0x00557ae7(const char* p_text, const char* p_file, unsigned int p_line)
{
}
#pragma auto_inline(on)

// A counted object of the engine: its release does not mark the count before the deleting.
class CUnkPlainCounted {
public:
    virtual ~CUnkPlainCounted();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp: releases
};

// The release of a CDaviRC in place, with a call for the deleting.
class CUnkDeletedByCall : public CDaviRC {
public:
    __forceinline void Release()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }
};

// The original releases its counted pointers in different ways. LIKELY the compiler chose, and the source was the same for
// all; here it is written out. This one deletes with a call.
template <class T>
struct CUnkPointerByCall {
    CUnkPointerByCall(T* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    __forceinline ~CUnkPointerByCall()
    {
        if (m_object) {
            reinterpret_cast<CUnkDeletedByCall*>(m_object)->Release();
        }
    }
    void operator=(T* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            reinterpret_cast<CUnkDeletedByCall*>(m_object)->Release();
        }
        m_object = p_object;
    }
    T* operator->() const { return m_object; }
    T* Get() const { return m_object; }

    T* m_object; // 0x00
};

// The pointer to a font when it takes another one: the release of the old font has a call for the deleting too.
struct CUnkFontHeld {
    void operator=(const CUnkPointerByCall<CUnkMenuFont>& p_other)
    {
        if (p_other.m_object) {
            p_other.m_object->AddRef();
        }
        if (m_object) {
            reinterpret_cast<CUnkDeletedByCall*>(m_object)->Release();
        }
        m_object = p_other.m_object;
    }

    CUnkMenuFont* m_object; // 0x00
};

typedef CUnkPointerByCall<CUnkMenuFont> (CUnkMenuFonts::*CUnkGetFont)(const DaviString&);

// A pointer whose release is a call of 0x00403d90.
template <class T>
struct CUnkOwnPointer {
    CUnkOwnPointer(T* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    __forceinline ~CUnkOwnPointer()
    {
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
    }
    void operator=(T* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
        m_object = p_object;
    }
    T* operator->() const { return m_object; }
    T* Get() const { return m_object; }

    T* m_object; // 0x00
};

struct CUnkTriple3 {
    CUnkTriple3() {}
    CUnkTriple3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

struct CUnkBackColour {
    float m_red;
    float m_green;
    float m_blue;
};

extern CUnkBackColour g_unk0x0065c9e0; // ni_application_start.cpp: LIKELY black

struct CUnkPicturePlace;
struct CUnkVector4;

class CUnkBitField {
public:
    void Unk0x00403db0(unsigned short p_value, unsigned short p_mask, unsigned short p_shift); // tiny_methods.cpp
};

class CUnkPlain;

class CUnk0x00517f80 {
public:
    void Unk0x00517f80(CUnkPlain* p_value); // leaf_methods_assignments.cpp: takes another object
};

class NiProperty {
public:
    NiProperty(); // engine_and_menu_constructors.cpp
    virtual ~NiProperty();
    virtual void V04(), V08(), V0c(), V10(), V14(), V18(), V1c(), V20(), V24(), V28();
    virtual int Kind(); // vtable+0x2c

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }
    void SetBit(bool p_set, unsigned char p_bit);
    void SetField(unsigned short p_value, unsigned short p_mask, unsigned short p_shift)
    {
        reinterpret_cast<CUnkBitField*>(this)->Unk0x00403db0(p_value, p_mask, p_shift);
    }

    int m_refs; // 0x04
    char m_unk0x08[0x14 - 0x08];
    unsigned short m_flags; // 0x14
};

class CUnkPropertyA : public NiProperty {
public:
    CUnkPropertyA()
    {
        Unk0x004bf8f0(true, 0);
        Unk0x004bf8f0(true, 1);
        m_unk0x18 = 3;
    }
    virtual ~CUnkPropertyA();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    void Unk0x004bf8f0(bool p_set, unsigned char p_bit); // lazy_properties.cpp

    int m_unk0x18; // 0x18
};

inline void NiProperty::SetBit(bool p_set, unsigned char p_bit)
{
    reinterpret_cast<CUnkPropertyA*>(this)->Unk0x004bf8f0(p_set, p_bit);
}

class CUnkPropertyB : public NiProperty {
public:
    CUnkPropertyB()
    {
        m_unk0x18 = 0;
        m_unk0x1c = 1;
    }
    virtual ~CUnkPropertyB();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    int m_unk0x18; // 0x18
    int m_unk0x1c; // 0x1c
};

class NiAlphaProperty : public NiProperty {
public:
    NiAlphaProperty()
    {
        SetBit(false, 0);
        SetField(6, 0xf, 1);
        SetField(7, 0xf, 5);
        SetBit(false, 9);
        SetField(0, 7, 10);
        m_testReference = 0;
        m_unk0x1c = 1;
    }
    virtual ~NiAlphaProperty();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    unsigned char m_testReference; // 0x18
    int m_unk0x1c;                 // 0x1c
};

// LIKELY how a thing reflects light and how see-through it is: see node_fading.cpp and effect_fade_steps.cpp.
class CUnkFadeProperty {
public:
    CUnkFadeProperty(); // 0x0057fc70, the engine's
    virtual ~CUnkFadeProperty();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }
    void SetFourth(const CUnkBackColour& p_colour)
    {
        m_fourth = p_colour;
        m_changes++;
    }
    void SetValue(float p_value)
    {
        m_value = p_value;
        m_changes++;
    }

    int m_refs; // 0x04
    char m_unk0x08[0x40 - 0x08];
    CUnkBackColour m_fourth; // 0x40
    char m_unk0x4c[0x50 - 0x4c];
    float m_value; // 0x50
    int m_changes; // 0x54
    int m_unk0x58;
};

class CUnkPlacedRef;

// The properties of a polygon, one place for each kind.
class CUnkPlacedTable {
public:
    void Unk0x00409710(CUnkPlacedRef* p_item); // ref_setters.cpp

    // The same, put in place.
    void Put(NiProperty* p_item)
    {
        if (p_item) {
            m_items[p_item->Kind()].Unk0x00517f80(reinterpret_cast<CUnkPlain*>(p_item));
        }
    }

    int m_unk0x00;
    int m_unk0x04;
    struct Place : public CUnk0x00517f80 {
        NiProperty* m_object;
    } m_items[1]; // 0x08
};

class NiScreenPolygon {
public:
    NiScreenPolygon(unsigned short p_count, const CUnkTriple3* p_places, const CUnkPicturePlace* p_pictures,
        const CUnkVector4* p_colors); // 0x00591ae0, the engine's
    virtual ~NiScreenPolygon();

    void AddRef() { m_refs++; }
    void AddProperty(void* p_property) { m_properties->Unk0x00409710(static_cast<CUnkPlacedRef*>(p_property)); }
    void PutProperty(void* p_property) { m_properties->Put(static_cast<NiProperty*>(p_property)); }
    void Changed(unsigned short p_what) { m_flags |= p_what; }

    int m_refs;                    // 0x04
    CUnkPlacedTable* m_properties; // 0x08
    char m_unk0x0c[0x1c - 0x0c];
    unsigned short m_flags; // 0x1c
    char m_unk0x1e[0x24 - 0x1e];
};

// A pointer whose destructor is a call.
class CUnkHullPartPtr {
public:
    CUnkHullPartPtr(NiScreenPolygon* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkHullPartPtr(); // 0x00490a00

    NiScreenPolygon* m_object; // 0x00
};

class CUnkPartArray {
public:
    int Unk0x0043b3f0(const CUnkHullPartPtr& p_part); // part_array_growing.cpp
};

// The engine's camera.
class CUnkEngineCamera : public CUnkPlainCounted {
public:
    void AddPolygon(NiScreenPolygon* p_polygon)
    {
        if (!p_polygon) {
            Unk0x00557ae7("pkPoly", "..\\..\\..\\..\\..\\Release\\Libraries\\NiSdk\\Win32\\NiCamera.inl", 0x72);
        }
        {
            CUnkOwnPointer<NiScreenPolygon> held(p_polygon);
            m_polygons.Unk0x0043b3f0(reinterpret_cast<const CUnkHullPartPtr&>(held));
        }
        p_polygon->Changed(1);
    }
    // The same, with a call for the release of the pointer.
    void AddPolygonByCall(NiScreenPolygon* p_polygon)
    {
        if (!p_polygon) {
            Unk0x00557ae7("pkPoly", "..\\..\\..\\..\\..\\Release\\Libraries\\NiSdk\\Win32\\NiCamera.inl", 0x72);
        }
        m_polygons.Unk0x0043b3f0(CUnkHullPartPtr(p_polygon));
        p_polygon->Changed(1);
    }
    void SetPort(const CUnkScreenRect& p_port) { m_port = p_port; }

    char m_unk0x08[0x16c - 0x08];
    CUnkScreenRect m_port;    // 0x16c
    char m_unk0x17c[0x180 - 0x17c];
    CUnkPartArray m_polygons; // 0x180
    char m_unk0x181[0x1b0 - 0x181];
    CUnkOwnPointer<CUnkHudRenderer> m_renderer; // 0x1b0
};

// A camera of a scene.
class CDaviNiCamera : public CDaviRC {
public:
    CUnkEngineCamera* m_camera; // 0x08
};

// ni_scene.h has its members, but not its base and its constructor.
class CDaviNiScene : public CUnkInPlace {
public:
    CDaviNiScene(); // counted_constructors_two.cpp
    virtual ~CDaviNiScene();
    bool Unk0x0048a290(const DaviString& p_path, DaviString& p_error, void* p_owner); // scene_file_loading.cpp

    char m_unk0x08[0x14 - 0x08];
    CDaviNiCamera** m_cameras; // 0x14
    char m_unk0x18[0x30 - 0x18];
};

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp: a path
};

class CFixedProperty;

// The counted pointer whose destructor the linker folded with others.
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr(); // 0x0043b940

    void* Get() const { return m_object; }

    CFixedProperty* m_object; // 0x00
};

// In submission_state.h its base is the pointer to a CUnkMissionData. Here it is this one, because the original destroys it
// with a call of 0x0043b940.
class CUnkMissionRef : public CDaviRCPtr<CFixedProperty> {};
class CUnkPropertyRef1 : public CDaviRCPtr<CFixedProperty> {};

class CUnk0x0043fc80 {
public:
    CUnkMissionRef Unk0x0043fc80(int p_id); // form_button_texts.cpp: the row of that number

    void* Find(int p_id) { return Unk0x0043fc80(p_id).Get(); }
};

class CUnk0x0043fc60 {
public:
    CUnkPropertyRef1 Unk0x0043fc60(int p_index); // form_player_list.cpp: the row at that place

    void* Row(int p_index) { return Unk0x0043fc60(p_index).Get(); }
};

class CUnk0x00530cd0 {
public:
    int Unk0x00530cd0(); // trivial_methods.cpp: the number of a property
};

class CUnk0x0043fcc0 {
public:
    void* Unk0x0043fcc0(); // trivial_methods.cpp: the address of the member at 0x0c

    const DaviString& Text() { return *static_cast<const DaviString*>(Unk0x0043fcc0()); }
};

class CFixedPropIntList {
public:
    int Unk0x0043f280(int p_index); // fixed_property.cpp
    unsigned int Unk0x00556ea0();   // fixed_property.cpp: how many
};

// The rows of the tables of the game, as in submission_state.h.
struct CUnkMissionRow {
    char m_unk0x00[0x18];
    CFixedPropIntList* m_parts; // 0x18
};

struct CUnkPartRow {
    char m_unk0x00[0x24];
    CFixedPropIntList* m_briefings; // 0x24
};

struct CUnkSpeechRow {
    char m_unk0x00[0x1c];
    CUnk0x00530cd0* m_speaker; // 0x1c
};

struct CUnkSpeakerRow {
    char m_unk0x00[0x08];
    CUnk0x00530cd0* m_number; // 0x08
    char m_unk0x0c[0x18 - 0x0c];
    CUnk0x0043fcc0* m_name; // 0x18: a text, LIKELY the name; with "none" here the scene is not loaded
    CUnk0x0043fcc0* m_file; // 0x1c: the name of the file with the scene
};

struct CUnkRowCount {
    int m_unk0x00;
    int m_count; // 0x04
};

// What the application knows about the game that is played. CUnkTables of submission_state.h describes the tables from 0x08
// to 0x6c; they run to 0x7c (application_end.cpp), and m_speakers is the last.
struct CUnkSpeakerSetup {
    char m_unk0x00[0x20];
    CUnk0x0043fc80* m_missions; // 0x20
    CUnk0x0043fc80* m_parts;    // 0x24
    char m_unk0x28[0x38 - 0x28];
    CUnk0x0043fc80* m_speeches; // 0x38
    char m_unk0x3c[0x78 - 0x3c];
    CUnk0x0043fc60* m_speakers; // 0x78
    char m_unk0x7c[0x8c - 0x7c];
    int m_mission; // 0x8c
};

struct CUnkSpeakerApplication {
    char m_unk0x00[0x3ac];
    CUnkSpeakerSetup* m_setup; // 0x3ac
};

struct IniUse;

// The constructor of a row that the linker kept (0x004a8570, ini_statistics.cpp).
template <>
class DaviArray<IniUse*> {
public:
    DaviArray();

    int* m_items;   // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

class CUnkNumberRow {
public:
    void InsertAt(int p_index, int p_count, const int& p_item); // numbered_row_inserting.cpp
};

class CUnkNamedItem;
struct CUnkNumberedPair;

// The searches are made elsewhere, for other keys: the linker kept single copies.
template <class T, class K>
class DaviSortedArray {
public:
    int Search(const K& p_key, bool& p_found) const; // 0x004c5bc0 (node_type_finding.cpp), 0x0043bfb0 (pair_searches.cpp)
};

template <>
class DaviArray<CUnkNumberedPair> {
public:
    void Insert(CUnkNumberedPair* p_where, int p_count, const CUnkNumberedPair& p_item); // numbered_row_inserting.cpp
};

int Unk0x0040ac30(int p_number, int* p_key); // leaf_getters_50d.cpp: compares two numbers

// The numbers of the speakers, in their order and each only once.
class CUnkSpeakerNumbers : public DaviArray<IniUse*> {
public:
    typedef int (*Compare)(int p_number, int* p_key);

    CUnkSpeakerNumbers(Compare p_compare) : m_descending(0), m_compare(p_compare), m_unique(true) {}
    ~CUnkSpeakerNumbers()
    {
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    int Search(const int& p_key, bool& p_found) const
    {
        return reinterpret_cast<const DaviSortedArray<CUnkNamedItem*, DaviString>*>(this)->Search(
            reinterpret_cast<const DaviString&>(p_key), p_found);
    }
    int IndexOf(const int& p_key) const
    {
        bool found;
        int index = Search(p_key, found);
        return found ? index : -1;
    }
    void Add(const int& p_item)
    {
        bool found;
        int index = Search(p_item, found);
        if (m_unique && found) {
            return;
        }
        reinterpret_cast<CUnkNumberRow*>(this)->InsertAt(index, 1, p_item);
    }

    int m_descending;  // 0x0c
    Compare m_compare; // 0x10
    bool m_unique;     // 0x14
};

// The scene that goes with a speaker, and its first camera. The same bytes as CUnkNumberedPair of pair_searches.cpp.
struct CUnkSpeakerPicture {
    CUnkSpeakerPicture(int p_number, CDaviNiScene* p_scene, CUnkEngineCamera* p_camera)
        : m_number(p_number), m_scene(p_scene), m_camera(p_camera)
    {
    }

    int m_number;                              // 0x00
    CUnkPointerByCall<CDaviNiScene> m_scene;   // 0x04
    CUnkOwnPointer<CUnkEngineCamera> m_camera; // 0x08
};

class CUnkSpeakerPictures {
public:
    void Add(const CUnkSpeakerPicture& p_item, const int& p_key)
    {
        bool found;
        int index = reinterpret_cast<const DaviSortedArray<CUnkNumberedPair, DaviString>*>(this)->Search(
            reinterpret_cast<const DaviString&>(p_key), found);
        if (m_unique && found) {
            return;
        }
        reinterpret_cast<DaviArray<CUnkNumberedPair>*>(this)->Insert(
            reinterpret_cast<CUnkNumberedPair*>(m_items + index), 1, reinterpret_cast<const CUnkNumberedPair&>(p_item));
    }

    CUnkSpeakerPicture* m_items; // 0x00
    int m_count;                 // 0x04
    int m_capacity;              // 0x08
    int m_descending;            // 0x0c
    void* m_compare;             // 0x10: 0x00409920
    bool m_unique;               // 0x14
};

class CUnkSceneGroup;

// camera_static_constructors.cpp has the constructor, camera_row_destructors.cpp the destructor.
// Top and bottom are STRONGLY SUPPORTED: up is the larger y. 0x00487ee0 gives the same kind of polygon the upper edge of a
// letter as the larger y, and "TopLinePosition" is above "BottomLinePosition" with 0.11 and 0.04.
class CAppCameraPropertyStaticSubtitles : public CDaviCameraPropertyStatic {
public:
    CAppCameraPropertyStaticSubtitles();
    virtual ~CAppCameraPropertyStaticSubtitles();

    void Unk0x00409b20(const CUnkStepInfo* p_info);
    void Unk0x0040a280(const CUnkStepInfo* p_info);
    void Unk0x0040a7a0(const CUnkStepInfo* p_info);

    bool m_started;                                // 0x0c
    CUnkOwnPointer<NiScreenPolygon> m_topStrip;    // 0x10
    // 0x14: what is between the two strips. LIKELY drawn only at the start: after the first drawing 0x0040ac50 takes it out
    // of the camera's row (0x005711b0) and clears the flag at 0x58, which the constructor sets.
    CUnkOwnPointer<NiScreenPolygon> m_middle;
    CUnkOwnPointer<NiScreenPolygon> m_bottomStrip; // 0x18
    CUnkPointerByCall<CUnkFontLine> m_topLine;     // 0x1c
    CDaviRCPtr<CUnkFontLine> m_bottomLine;         // 0x20
    // Of the one who speaks now: what 0x08 of the scene points to, which 0x00409a80 animates, and its camera, which
    // 0x0040ac50 draws. 0x0040adc0 chooses them from m_pictures (numbered_pair_choice.cpp). Both are counted.
    CUnkSceneGroup* m_chosenScene;         // 0x24
    CUnkEngineCamera* m_chosenCamera;      // 0x28
    CDaviRCPtr<CUnkEngineCamera> m_camera; // 0x2c
    CUnkSpeakerPictures m_pictures;        // 0x30
    float m_stripSize;                     // 0x48: a part of the height of the screen
    char m_unk0x4c[0x5c - 0x4c];
};

// Reads "StripSize" and makes three polygons, those that are not there yet: a strip at the top, one at the bottom, and what
// is between them. All get the same four properties: black (LIKELY, as the colour at 0x0065c9e0), and without the two bits
// of the blending and of the depth buffer. The camera gets all three.
// Does not match yet: only the address of the 1.0 from which the size is taken differs, 0x0060e420 in the original. LIKELY
// the original has a literal here too: with the constant by name the compiler loads it later. movie_camera_trigger.cpp and
// 0x00428060 in down_force_steering.cpp have the same difference.
// Found by trying: the category in a variable of its own, here and in the two functions below, and Get() for the strips.
// FUNCTION: KNIGHTRIDER 0x00409b20
void CAppCameraPropertyStaticSubtitles::Unk0x00409b20(const CUnkStepInfo* p_info)
{
    CUnkMenuFonts* owner = p_info->m_application;
    CDaviSettingList* settings = reinterpret_cast<CUnk0x00483ec0*>(owner)->Unk0x00483ec0();
    CDaviSettingCategory* category = settings->Unk0x004dc210("Subtitles");
    m_stripSize = category->Unk0x004dca10("StripSize", "0.18")->Unk0x004dd850().ToFloat();

    CDaviRCPtr<CUnkFadeProperty> material = new CUnkFadeProperty;
    material->SetFourth(g_unk0x0065c9e0);
    material->SetValue(1.0f);
    CDaviRCPtr<NiAlphaProperty> alpha = new NiAlphaProperty;
    alpha->SetBit(false, 0);
    alpha->SetBit(false, 9);
    CDaviRCPtr<CUnkPropertyB> shading = new CUnkPropertyB;
    shading->m_unk0x18 = 0;
    shading->m_unk0x1c = 0;
    CDaviRCPtr<CUnkPropertyA> depth = new CUnkPropertyA;
    depth->SetBit(false, 0);
    depth->SetBit(false, 1);

    if (!m_topStrip.m_object) {
        CUnkTriple3* places = new CUnkTriple3[4];
        places[0] = CUnkTriple3(0.0f, 1.0f - m_stripSize, 0.0f);
        places[1] = CUnkTriple3(1.0f, 1.0f - m_stripSize, 0.0f);
        places[2] = CUnkTriple3(1.0f, 1.0f, 0.0f);
        places[3] = CUnkTriple3(0.0f, 1.0f, 0.0f);
        m_topStrip = new NiScreenPolygon(4, places, 0, 0);
        m_topStrip->AddProperty(material.Get());
        m_topStrip->AddProperty(shading.Get());
        m_topStrip->AddProperty(depth.Get());
        m_topStrip->AddProperty(alpha.Get());
        delete[] places;
    }
    if (!m_middle.m_object) {
        CUnkTriple3* places = new CUnkTriple3[4];
        places[0] = CUnkTriple3(0.0f, m_stripSize, 0.0f);
        places[1] = CUnkTriple3(1.0f, m_stripSize, 0.0f);
        places[2] = CUnkTriple3(1.0f, 1.0f - m_stripSize, 0.0f);
        places[3] = CUnkTriple3(0.0f, 1.0f - m_stripSize, 0.0f);
        m_middle = new NiScreenPolygon(4, places, 0, 0);
        m_middle->AddProperty(shading.Get());
        m_middle->AddProperty(depth.Get());
        m_middle->AddProperty(material.Get());
        m_middle->AddProperty(alpha.Get());
        delete[] places;
    }
    if (!m_bottomStrip.m_object) {
        CUnkTriple3* places = new CUnkTriple3[4];
        places[0] = CUnkTriple3(0.0f, 0.0f, 0.0f);
        places[1] = CUnkTriple3(1.0f, 0.0f, 0.0f);
        places[2] = CUnkTriple3(1.0f, m_stripSize, 0.0f);
        places[3] = CUnkTriple3(0.0f, m_stripSize, 0.0f);
        m_bottomStrip = new NiScreenPolygon(4, places, 0, 0);
        m_bottomStrip->PutProperty(shading.Get());
        m_bottomStrip->PutProperty(depth.Get());
        m_bottomStrip->PutProperty(material.Get());
        m_bottomStrip->PutProperty(alpha.Get());
        delete[] places;
    }
    m_camera->AddPolygonByCall(m_topStrip.Get());
    m_camera->AddPolygon(m_middle.Get());
    m_camera->AddPolygon(m_bottomStrip.Get());
}

// Reads from the section "Subtitles" where the two lines are and their font, loads the font when the application does not
// have it, and makes two empty white texts.
// Found by trying: a variable for each of the two positions, and the two ways in which the font is released.
// FUNCTION: KNIGHTRIDER 0x0040a280
void CAppCameraPropertyStaticSubtitles::Unk0x0040a280(const CUnkStepInfo* p_info)
{
    CUnkMenuFonts* owner = p_info->m_application;
    CDaviSettingList* settings = reinterpret_cast<CUnk0x00483ec0*>(owner)->Unk0x00483ec0();
    CDaviSettingCategory* category = settings->Unk0x004dc210("Subtitles");
    CDaviSettingInfo* first = category->Unk0x004dca10("TopLinePosition", "0.18,0.11");
    CUnkPanelPoint topPlace;
    topPlace = CUnkPanelPoint(first->Unk0x004dd930(0).ToFloat(), first->Unk0x004dd930(1).ToFloat());
    CDaviSettingInfo* second = category->Unk0x004dca10("BottomLinePosition", "0.18,0.04");
    CUnkPanelPoint bottomPlace;
    bottomPlace = CUnkPanelPoint(second->Unk0x004dd930(0).ToFloat(), second->Unk0x004dd930(1).ToFloat());
    DaviString fontName = category->Unk0x004dca10("FontName", "Atarian")->Unk0x004dd850();
    float size = category->Unk0x004dca10("FontSize", "1")->Unk0x004dd850().ToFloat();
    reinterpret_cast<CDaviIniDiskFile*>(settings)->Save();

    CDaviRCPtr<CUnkMenuFont> font = p_info->Application()->Unk0x00484510(fontName);
    if (!font.Get()) {
        CUnkMenuFonts* application = p_info->Application();
        application->m_rows.Unk0x00486f70(fontName + ".ini", application);
        reinterpret_cast<CUnkFontHeld&>(font) =
            (p_info->Application()->*reinterpret_cast<CUnkGetFont>(&CUnkMenuFonts::Unk0x00484510))(fontName);
    }

    m_topLine = new CUnkFontLine(1);
    {
        DaviString text("");
        m_topLine->Text()->Unk0x004875f0(&text, reinterpret_cast<const CDaviRCPtr<CUnkPanelFont>&>(font), topPlace, 0,
            size, CUnkPanelColor(1.0f, 1.0f, 1.0f, 1.0f), 0, CUnkPanelPoint(0.0f, 0.0f),
            CUnkPanelColor(0.0f, 1.0f, 1.0f, 0.0f), 0);
    }
    m_topLine->SetColour(CUnkColour(1.0f, 1.0f, 1.0f, 1.0f));
    m_bottomLine = new CUnkFontLine(1);
    {
        DaviString text("");
        m_bottomLine->Text()->Unk0x004875f0(&text, reinterpret_cast<const CDaviRCPtr<CUnkPanelFont>&>(font), bottomPlace,
            0, size, CUnkPanelColor(1.0f, 1.0f, 1.0f, 1.0f), 0, CUnkPanelPoint(0.0f, 0.0f),
            CUnkPanelColor(0.0f, 1.0f, 1.0f, 0.0f), 0);
    }
    m_bottomLine->SetColour(CUnkColour(1.0f, 1.0f, 1.0f, 1.0f));
    {
        DaviString text("");
        m_topLine->Text()->Unk0x00488630(&text);
    }
    {
        DaviString text("");
        m_bottomLine->Text()->Unk0x00488630(&text);
    }
}

// Collects the numbers of all who speak in the parts of this mission, and loads a scene for each of them that has a file.
// The first camera of the scene gets the part of the screen of "CharacterViewPort"; LIKELY the scene shows who speaks
// (0x0040adc0 chooses one of the scenes by the same number). What 0x0048a290 reports in the text "error" is not used.
// As in the original, a failed load is not noticed: the result is ignored and the first camera is read at once.
// FUNCTION: KNIGHTRIDER 0x0040a7a0
void CAppCameraPropertyStaticSubtitles::Unk0x0040a7a0(const CUnkStepInfo* p_info)
{
    CUnkMenuFonts* owner = p_info->m_application;
    CDaviSettingList* settings = reinterpret_cast<CUnk0x00483ec0*>(owner)->Unk0x00483ec0();
    CDaviSettingCategory* category = settings->Unk0x004dc210("Subtitles");
    CDaviSettingInfo* value = category->Unk0x004dca10("CharacterViewPort", "0.03,0.15,0.15,0.03");
    reinterpret_cast<CDaviIniDiskFile*>(settings)->Save();
    CUnkScreenRect port(value->Unk0x004dd930(0).ToFloat(), value->Unk0x004dd930(1).ToFloat(),
        value->Unk0x004dd930(2).ToFloat(), value->Unk0x004dd930(3).ToFloat());

    CUnkSpeakerNumbers numbers(Unk0x0040ac30);
    CUnkSpeakerSetup* setup = reinterpret_cast<CUnkSpeakerApplication*>(p_info->Application())->m_setup;
    CUnkMissionRow* mission = static_cast<CUnkMissionRow*>(setup->m_missions->Find(setup->m_mission));
    for (int i = 0; i < static_cast<int>(mission->m_parts->Unk0x00556ea0()); i++) {
        CUnkPartRow* part = static_cast<CUnkPartRow*>(setup->m_parts->Find(mission->m_parts->Unk0x0043f280(i)));
        for (int j = 0; j < static_cast<int>(part->m_briefings->Unk0x00556ea0()); j++) {
            CUnkSpeechRow* speech =
                static_cast<CUnkSpeechRow*>(setup->m_speeches->Find(part->m_briefings->Unk0x0043f280(j)));
            int number = speech->m_speaker->Unk0x00530cd0();
            if (numbers.IndexOf(number) < 0) {
                numbers.Add(number);
            }
        }
    }

    int count = static_cast<CUnkRowCount*>(reinterpret_cast<CUnk0x0043fcc0*>(setup->m_speakers)->Unk0x0043fcc0())->m_count;
    for (int k = 0; k < count; k++) {
        CUnkSpeakerRow* speaker = static_cast<CUnkSpeakerRow*>(setup->m_speakers->Row(k));
        int number = speaker->m_number->Unk0x00530cd0();
        if (numbers.IndexOf(number) >= 0) {
            const DaviString& name = speaker->m_name->Text();
            const DaviString& file = speaker->m_file->Text();
            if (strcmpi(name.Text(), "none") && strcmpi(file.Text(), "")) {
                CDaviRCPtr<CDaviNiScene> scene = new CDaviNiScene;
                DaviString error;
                scene->Unk0x0048a290(
                    reinterpret_cast<CUnk0x004844c0*>(p_info->Application())->Unk0x004844c0(file, "nif"), error,
                    reinterpret_cast<void*>(1));
                CDaviRCPtr<CUnkEngineCamera> camera = scene->m_cameras[0]->m_camera;
                camera->m_renderer = p_info->Application()->m_renderer;
                camera->SetPort(port);
                m_pictures.Add(CUnkSpeakerPicture(number, scene.Get(), camera.Get()), number);
            }
        }
    }
}
