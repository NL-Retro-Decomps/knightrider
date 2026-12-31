// Finds the node of a scene whose settings give the wanted type. All names are ours, except those of the classes
// of the settings.

#include "davi_string.h"
#include "davi_setting.h"
#include "ini_file.h"

class CUnkRtti {
public:
    const char* m_name;
    const CUnkRtti* m_base; // 0x04
};

extern int g_unk0x0065cdb0; // the type of a group, of name_links.cpp

class CUnkNiObject {
public:
    virtual void Unk0x00();
    virtual const CUnkRtti* GetRtti() const; // vtable+0x04

    bool IsKindOf(const void* p_rtti) const
    {
        for (const CUnkRtti* rtti = GetRtti(); rtti; rtti = rtti->m_base) {
            if (rtti == p_rtti) {
                return true;
            }
        }
        return false;
    }
};

inline CUnkNiObject* Cast(const void* p_rtti, CUnkNiObject* p_object)
{
    return p_object ? (p_object->IsKindOf(p_rtti) ? p_object : 0) : 0;
}

class CUnkWalkedNode : public CUnkNiObject {
public:
    char m_unk0x04[0xe4 - 0x04];
    CUnkWalkedNode** m_children; // 0xe4
    int m_unk0xe8;
    unsigned int m_size; // 0xec
};

DaviString Unk0x0048dda0(void* p_node);                // small_forwards.cpp: the name of the node
DaviString Unk0x004a3060(void* p_node);               // small_forwards.cpp: its text

struct CUnkWantedType {
    char m_unk0x00[0x08];
    DaviString m_name; // 0x08
};

class CUnkNodeFinder {
public:
    CUnkWalkedNode* Unk0x004a2f10(CUnkWalkedNode* p_node);

    char m_unk0x00[0x3c];
    CUnkWantedType* m_wanted; // 0x3c
};

// FUNCTION: KNIGHTRIDER 0x004a2f10
CUnkWalkedNode* CUnkNodeFinder::Unk0x004a2f10(CUnkWalkedNode* p_node)
{
    CDaviIniFakeFile* file;
    {
        DaviString name = Unk0x0048dda0(p_node);
        DaviString text = Unk0x004a3060(p_node);
        file = new CDaviIniFakeFile(name, text);
    }
    bool found;
    {
        DaviString type = reinterpret_cast<CDaviSettingList*>(file)
                              ->Unk0x004dc210("General")
                              ->Unk0x004dca10("Type", "None")
                              ->Unk0x004dd850();
        delete file;
        found = type == m_wanted->m_name;
    }
    if (found) {
        return p_node;
    }
    for (unsigned int i = 0; i < p_node->m_size; i++) {
        CUnkWalkedNode* child = p_node->m_children[i];
        if (child && child->IsKindOf(&g_unk0x0065cdb0)) {
            CUnkWalkedNode* wanted =
                Unk0x004a2f10(static_cast<CUnkWalkedNode*>(Cast(&g_unk0x0065cdb0, child)));
            if (wanted) {
                return wanted;
            }
        }
    }
    return 0;
}
