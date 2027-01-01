// Whether the node of an effect is hidden by what is in front of it, and hides what is behind it, as the settings say.
// The setting names are the program's texts; all names are ours.

#include "davi_memory.h"
#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "ini_file.h"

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

// The property for the depth buffer, kind 11. That bit 0 is the test and bit 1 the write is CONFIRMED by 0x004e95e0.
class CUnkPropertyA : public CUnkNiProperty {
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

    bool Tests() const { return (m_flags & 1) != 0; }
    bool Writes() const { return (m_flags & 2) != 0; }
    void SetTest(bool p_on)
    {
        if (p_on) {
            m_flags |= 1;
        }
        else {
            m_flags &= ~1;
        }
    }
    void SetWrite(bool p_on)
    {
        if (p_on) {
            m_flags |= 2;
        }
        else {
            m_flags &= ~2;
        }
    }

    int m_unk0x18; // 0x18
};

// The declarations of property_remover.cpp, as far as they are needed here.
struct CUnkRtti;

class CUnkEngineObject {
public:
    virtual ~CUnkEngineObject();
    virtual const CUnkRtti* GetKind() const; // 0x04

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkEnginePtr {
public:
    CUnkEnginePtr(const CUnkEnginePtr& p_other);
    ~CUnkEnginePtr()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkEngineObject* m_object; // 0x00
};

class CUnkSceneObject : public CUnkEngineObject {
public:
    CUnkEnginePtr Unk0x0056aed0(int p_type); // the engine's: takes the property of a kind off
};

// The properties that count for a node, its own and those of the nodes above it (LIKELY).
struct CUnkNodeProperties {
    char m_unk0x00[0x34];
    CUnkPropertyA* m_depth; // 0x34
};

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

class CUnkCarriedSet {
public:
    void Unk0x0043b270(CDaviRCPtr<CUnkPlainCounted> p_value); // leaf_methods_three.cpp: puts one in

    void* m_item;
    void* m_next;
};

class CUnkSceneNodeTimer {
public:
    void Unk0x0056b1f0(); // leaf_methods_three.cpp
};

class CUnkDepthNode {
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
    virtual void Unk0x60();
    virtual void Unk0x64();
    virtual void Unk0x68();
    virtual void Unk0x6c();
    virtual void Unk0x70();
    virtual void Unk0x74();
    virtual CUnkEnginePtr Properties(); // 0x78

    char m_unk0x04[0xbc - 0x04];
    CUnkCarriedSet m_properties; // 0xbc
};

// The counted pointer to the property.
struct CUnkDepthPointer {
    CUnkDepthPointer(CUnkPropertyA* p_object) : m_object(p_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkDepthPointer()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkPropertyA* m_object; // 0x00
};

// Gives the node a property of its own. What the settings do not say stays as it was for the node.
// FUNCTION: KNIGHTRIDER 0x004e95e0
void Unk0x004e95e0(void* p_unk, IniSection* p_section)
{
    IniEntry* writeEntry = p_section->FindEntry("ZBufferWrite");
    IniEntry* testEntry = p_section->FindEntry("ZBufferTest");
    if (!writeEntry && !testEntry) {
        return;
    }
    CUnkDepthNode* node = static_cast<CUnkDepthNode*>(p_unk);
    bool write = true;
    bool test = true;
    // The counted pointer that this gives is gone at the end of the statement, so the properties are released before
    // they are read. The original does so too.
    CUnkNodeProperties* properties = reinterpret_cast<CUnkNodeProperties*>(node->Properties().m_object);
    if (properties && properties->m_depth) {
        write = properties->m_depth->Writes();
        test = properties->m_depth->Tests();
    }
    if (writeEntry) {
        write = reinterpret_cast<CDaviSettingInfo*>(writeEntry)->Unk0x004dd850().ToBool();
    }
    if (testEntry) {
        test = reinterpret_cast<CDaviSettingInfo*>(testEntry)->Unk0x004dd850().ToBool();
    }
    CUnkDepthPointer depth(new CUnkPropertyA);
    depth.m_object->SetWrite(write);
    depth.m_object->SetTest(test);
    reinterpret_cast<CUnkSceneObject*>(node)->Unk0x0056aed0(11);
    node->m_properties.Unk0x0043b270(reinterpret_cast<CUnkPlainCounted*>(depth.m_object));
    reinterpret_cast<CUnkSceneNodeTimer*>(node)->Unk0x0056b1f0();
}
