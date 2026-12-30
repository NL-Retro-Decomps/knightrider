// Whether the type that a file of a node names is the one asked for. All names are ours.

#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

DaviString Unk0x0048dda0(void* p_node);        // small_forwards.cpp
int Unk0x0048df10(void* p_to, void* p_from);   // the text of the node's file, as it is declared elsewhere
typedef DaviString (*CUnkTextOfNode)(void*); // how it is used here

struct CUnkTypedName {
    char m_unk0x00[0x08];
    DaviString m_type; // 0x08
};

static inline CDaviIniFakeFile* OpenTextFile(const DaviString& p_name, const DaviString& p_text)
{
    return new CDaviIniFakeFile(p_name, p_text);
}

class CUnkTypeCheck {
public:
    bool Unk0x004a2e40(void* p_node);

    char m_unk0x00[0x3c];
    CUnkTypedName* m_wanted; // 0x3c
};

// FUNCTION: KNIGHTRIDER 0x004a2e40
bool CUnkTypeCheck::Unk0x004a2e40(void* p_node)
{
    CDaviIniFakeFile* file = OpenTextFile(Unk0x0048dda0(p_node),
                                          reinterpret_cast<CUnkTextOfNode>(&Unk0x0048df10)(p_node));
    DaviString type = reinterpret_cast<CDaviSettingList*>(file)
                          ->Unk0x004dc210("General")
                          ->Unk0x004dca10("Type", "None")
                          ->Unk0x004dd850();
    delete file;
    return type == m_wanted->m_type;
}
