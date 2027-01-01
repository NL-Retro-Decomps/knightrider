// Finding the type of game object that the settings of a node name. All names are ours.

#include "davi_sorted_array.h"
#include "ini_file.h"

#include <string.h>

DaviString Unk0x0048dda0(void* p_node); // small_forwards.cpp: the name of the node
DaviString Unk0x0048df10(void* p_from); // hundred_byte_methods.cpp: the settings of the node

extern const char g_unk0x00610d8c[]; // the empty text, of sound_and_pad_settings.cpp

// A type of game objects, STRONGLY SUPPORTED as CDaviGameObjectType of object_types.h; see game_level_type_adding.cpp.
class CUnkNamedItem;

// The node of the engine, as far as it is counted.
class NiNode {
public:
    virtual ~NiNode();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

// The same object as CDaviGameLevel in game_level_constructor.cpp.
class CUnkLevelTypes {
public:
    CUnkNamedItem* Unk0x004b5300(CDaviRCPtr<NiNode> p_node, CDaviIniFile** p_file, int p_unused);

    CUnkNamedItem* Find(const DaviString& p_name)
    {
        int index = m_types.IndexOf(p_name);
        if (index < 0) {
            return 0;
        }
        return m_types[index];
    }

    char m_unk0x00[0x18];
    DaviSortedArray<CUnkNamedItem*, DaviString> m_types; // 0x18
};

// The file is made from the settings of the node; the caller gets it when it asks for it.
// FUNCTION: KNIGHTRIDER 0x004b5300
CUnkNamedItem* CUnkLevelTypes::Unk0x004b5300(CDaviRCPtr<NiNode> p_node, CDaviIniFile** p_file, int p_unused)
{
    DaviString name = Unk0x0048dda0(p_node.Get());
    DaviString text = Unk0x0048df10(p_node.Get());
    CDaviIniFakeFile* file = new CDaviIniFakeFile(name, text);
    DaviString type = file->ReadString("General", "Type", g_unk0x00610d8c);
    CUnkNamedItem* found = 0;
    if (strcmp(type.Text(), "") != 0) {
        found = Find(type);
    }
    if (p_file) {
        *p_file = file;
    }
    else {
        delete file;
    }
    if (!found) {
        return 0;
    }
    return found;
}

// The place of a name in a row that is sorted by name. Named here so that the calls to it pair.
// Does not match yet: other registers.
// TEMPLATE: KNIGHTRIDER 0x004c5bc0
// DaviSortedArray<CUnkNamedItem *,DaviString>::Search
