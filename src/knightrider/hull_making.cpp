// What makes a hull for a node of the scene. CGOHullType, CGOHull, CDaviGameObject and NiAlphaProperty are the game's names
// (from its RTTI); CUnkPropertyB is its NiVertexColorProperty (vtable 0x0060e4d8). The names of the settings are the game's
// too; the other names are ours.

#include "davi_memory.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"

DaviString Unk0x0048dda0(void* p_node); // small_forwards.cpp: the name of the node

struct CUnkBackColour {
    float m_red;
    float m_green;
    float m_blue;
};

extern CUnkBackColour g_unk0x0065c9e0; // ni_application_start.cpp: LIKELY black

class CUnk0x00483ec0 {
public:
    CDaviSettingList* Unk0x00483ec0(); // hundred_byte_methods.cpp: the settings of the application
};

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

class CUnkBitField {
public:
    void Unk0x00403db0(unsigned short p_value, unsigned short p_mask, unsigned short p_shift); // tiny_methods.cpp
};

class CUnkPropertyA {
public:
    void Unk0x004bf8f0(bool p_set, unsigned char p_bit); // lazy_properties.cpp: sets or clears a flag
};

// The engine's base of a property, as in lazy_properties.cpp.
class CUnkNiBase {
public:
    CUnkNiBase(); // 0x0058c0f0
    virtual ~CUnkNiBase();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0x14 - 0x08];
};

class CUnkNiProperty : public CUnkNiBase {
public:
    CUnkNiProperty() : m_flags(0) {}

    unsigned short m_flags; // 0x14
};

class CUnkPropertyB : public CUnkNiProperty {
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

// As in particle_blend_properties.cpp, which explains the two factors and has the table.
enum BlendFactor {
    BlendFactor_One = 0,
    BlendFactor_SourceAlpha = 6,
    BlendFactor_InverseSourceAlpha = 7
};

class NiAlphaProperty : public CUnkNiProperty {
public:
    NiAlphaProperty()
    {
        SetBit(false, 0);
        SetField(BlendFactor_SourceAlpha, 0xf, 1);
        SetField(BlendFactor_InverseSourceAlpha, 0xf, 5);
        SetBit(false, 9);
        SetField(0, 7, 10);
        m_testReference = 0;
        m_unk0x1c = 1;
    }
    virtual ~NiAlphaProperty();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }

    void SetBit(bool p_set, unsigned char p_bit)
    {
        reinterpret_cast<CUnkPropertyA*>(this)->Unk0x004bf8f0(p_set, p_bit);
    }
    void SetField(unsigned short p_value, unsigned short p_mask, unsigned short p_shift)
    {
        reinterpret_cast<CUnkBitField*>(this)->Unk0x00403db0(p_value, p_mask, p_shift);
    }
    void SetBlending() { m_flags |= 1; }
    void ClearTesting() { m_flags &= ~(1 << 9); }
    void SetSource(unsigned short p_factor) { m_flags = (m_flags & ~(0xf << 1)) | (p_factor << 1); }
    void SetTarget(unsigned short p_factor) { m_flags = (m_flags & ~(0xf << 5)) | (p_factor << 5); }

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
    void SetThird(const CUnkBackColour& p_colour)
    {
        m_third = p_colour;
        m_changes++;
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
    char m_unk0x08[0x34 - 0x08];
    CUnkBackColour m_third;  // 0x34
    CUnkBackColour m_fourth; // 0x40
    char m_unk0x4c[0x50 - 0x4c];
    float m_value; // 0x50
    int m_changes; // 0x54
    int m_unk0x58;
};

// The pointer of a hull to it. Its release is a call.
struct CUnkMaterialPointer {
    void operator=(CUnkFadeProperty* p_object)
    {
        if (p_object) {
            p_object->AddRef();
        }
        if (m_object) {
            reinterpret_cast<CUnkOwnCounted*>(m_object)->Unk0x00403d90();
        }
        m_object = p_object;
    }
    CUnkFadeProperty* operator->() const { return m_object; }
    CUnkFadeProperty* Get() const { return m_object; }

    CUnkFadeProperty* m_object; // 0x00
};

class CUnkCarriedSet {
public:
    void Unk0x0043b270(CDaviRCPtr<CUnkPlainCounted> p_value); // leaf_methods_three.cpp: puts one in
};

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b1f0(); // leaf_methods_three.cpp
};

// A node of the engine.
class CDaviGameState : public CUnkPlainCounted {
public:
    void Carry(void* p_property) { m_properties.Unk0x0043b270(static_cast<CUnkPlainCounted*>(p_property)); }

    char m_unk0x08[0xbc - 0x08];
    CUnkCarriedSet m_properties; // 0xbc
};

class CUnkNiNode;

class CUnkNodeCleaner {
public:
    void Unk0x00436a00(CUnkNiNode* p_node); // node_property_clearing.cpp: takes away the properties of the node
};

class CDaviGameObjectSPOSimWait {
public:
    void Unk0x004b7820(CDaviGameState* p_node, int p_unk); // effect_factory_methods.cpp
};

class CDaviGameObject {
public:
    virtual ~CDaviGameObject();

    void Unk0x004b9740(void* p_unk, bool p_value); // trigger_factory_methods.cpp

    char m_unk0x04[0x3c - 0x04];
    int m_unk0x3c; // 0x3c
    char m_unk0x40[0xc4 - 0x40];
};

class CLeaf0x00436cf0 {
public:
    void Unk0x00436cf0(); // leaf_getters_100.cpp
};

class CLeaf0x00436d10 {
public:
    void Unk0x00436d10(); // leaf_getters_100.cpp
};

class CUnkPeriod {
public:
    void Unk0x00436d60(); // tiny_methods.cpp: goes back to the short one
};

// object_constructors.cpp has the constructor.
class CGOHull : public CDaviGameObject {
public:
    DaviString m_name;              // 0xc4
    bool m_visible;                 // 0xc8
    CUnkMaterialPointer m_material; // 0xcc
    char m_unk0xd0[0xd8 - 0xd0];
    float m_opacityMax;    // 0xd8
    float m_opacityMin;    // 0xdc
    float m_scanFrequency; // 0xe0
    float m_idleFrequency; // 0xe4
};

class CUnk0x004bdeb0 {
public:
    void* Unk0x004bdeb0(int p_unk); // small_methods.cpp: makes the object with this name
};

// object_types.h has the other members and the table.
class CGOHullType {
public:
    CDaviGameObject* Unk0x004364b0(CDaviRCPtr<CDaviGameState> p_passed, CDaviSettingList* p_file, int p_unused,
        CUnk0x00483ec0* p_application);

    int Number() const { return m_number; }

    char m_unk0x00[0x0c];
    int m_number; // 0x0c
};

// Makes the hull of a node. The section "Hull" of p_file says its name and whether it is there from the start; the section
// "Hulls" of the settings of the application has what all hulls share: how much is seen of them, how often they blink (LIKELY)
// and their colour. The node loses the properties it had and gets three new ones: the colour, which LIKELY starts as not
// seen at all (0x50 is 0), and the two that are needed to blend it.
// FUNCTION: KNIGHTRIDER 0x004364b0
CDaviGameObject* CGOHullType::Unk0x004364b0(CDaviRCPtr<CDaviGameState> p_passed, CDaviSettingList* p_file, int p_unused,
    CUnk0x00483ec0* p_application)
{
    // A quirk of the original: the name is passed as it is, without Text(), so that %s gets the address of what stands before
    // the letters. popup_marker_creating.cpp has the same.
    DaviString name = DaviString::Format("%s_%d", Unk0x0048dda0(p_passed.Get()), Number());
    CDaviGameObject* object = static_cast<CDaviGameObject*>(
        reinterpret_cast<CUnk0x004bdeb0*>(this)->Unk0x004bdeb0(reinterpret_cast<int>(&name)));
    reinterpret_cast<CDaviGameObjectSPOSimWait*>(object)->Unk0x004b7820(p_passed.Get(), object->m_unk0x3c);
    CGOHull* hull = dynamic_cast<CGOHull*>(object);

    hull->m_name = p_file->Unk0x004dc210("Hull")->Unk0x004dca10("Identifier", "NoName")->Unk0x004dd850();
    // In one statement: found by trying, the original keeps the value before it lets the text go.
    bool visible = hull->m_visible = p_file->Unk0x004dc210("Hull")->Unk0x004dca10("Visible", "0")->Unk0x004dd850().ToBool();
    // These two change 0xc8 only when it has the other value, so here they do nothing.
    if (visible) {
        reinterpret_cast<CLeaf0x00436cf0*>(hull)->Unk0x00436cf0();
    }
    else {
        reinterpret_cast<CLeaf0x00436d10*>(hull)->Unk0x00436d10();
    }
    hull->m_opacityMin = p_application->Unk0x00483ec0()
                             ->Unk0x004dc210("Hulls")
                             ->Unk0x004dca10("OpacityMin", "0.0")
                             ->Unk0x004dd850()
                             .ToFloat();
    hull->m_opacityMax = p_application->Unk0x00483ec0()
                             ->Unk0x004dc210("Hulls")
                             ->Unk0x004dca10("OpacityMax", "1.0")
                             ->Unk0x004dd850()
                             .ToFloat();
    hull->m_scanFrequency = p_application->Unk0x00483ec0()
                                ->Unk0x004dc210("Hulls")
                                ->Unk0x004dca10("ScanFrequency", "5.0")
                                ->Unk0x004dd850()
                                .ToFloat();
    hull->m_idleFrequency = p_application->Unk0x00483ec0()
                                ->Unk0x004dc210("Hulls")
                                ->Unk0x004dca10("IdleFrequency", "1.0")
                                ->Unk0x004dd850()
                                .ToFloat();
    CUnkBackColour colour;
    colour.m_red =
        p_application->Unk0x00483ec0()->Unk0x004dc210("Hulls")->Unk0x004dca10("R", "0.0")->Unk0x004dd850().ToFloat();
    colour.m_green =
        p_application->Unk0x00483ec0()->Unk0x004dc210("Hulls")->Unk0x004dca10("G", "1.0")->Unk0x004dd850().ToFloat();
    colour.m_blue =
        p_application->Unk0x00483ec0()->Unk0x004dc210("Hulls")->Unk0x004dca10("B", "0.0")->Unk0x004dd850().ToFloat();

    reinterpret_cast<CUnkNodeCleaner*>(this)->Unk0x00436a00(reinterpret_cast<CUnkNiNode*>(p_passed.Get()));
    hull->m_material = new CUnkFadeProperty;
    hull->m_material->SetThird(g_unk0x0065c9e0);
    hull->m_material->SetFourth(colour);
    hull->m_material->SetValue(0.0f);
    p_passed->Carry(hull->m_material.Get());

    CDaviRCPtr<CUnkPropertyB> shading = new CUnkPropertyB;
    shading->m_unk0x18 = 0;
    shading->m_unk0x1c = 0;
    p_passed->Carry(shading.Get());

    CDaviRCPtr<NiAlphaProperty> alpha = new NiAlphaProperty;
    alpha->SetBlending();
    alpha->SetSource(BlendFactor_SourceAlpha);
    alpha->SetTarget(BlendFactor_One);
    alpha->ClearTesting();
    p_passed->Carry(alpha.Get());

    reinterpret_cast<CUnkSceneNodeTimer*>(p_passed.Get())->Unk0x0056b1f0();
    hull->Unk0x004b9740(p_passed.Get(), true);
    reinterpret_cast<CUnkPeriod*>(hull)->Unk0x00436d60();
    return object;
}
