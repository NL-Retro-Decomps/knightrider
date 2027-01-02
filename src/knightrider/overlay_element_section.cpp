// Finding the settings of an element of an overlay. CDGOOverlayElementAnimableText is the game's name (from its RTTI), the other
// names are ours.

#include "davi_rc_ptr.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

DaviString Unk0x0048dda0(void* p_node); // small_forwards.cpp: the name of a node
DaviString Unk0x0048df10(void* p_from); // hundred_byte_methods.cpp: the text a node carries
int Unk0x00484500();                    // trivial_methods.cpp: the application

class CUnk0x004844c0 {
public:
    DaviString Unk0x004844c0(const DaviString& p_name, const DaviString& p_folder); // vehicle_factors.cpp: a path
};

class CUnkMemberSet {
public:
    bool Unk0x004dd9c0(CDaviIniRawTextEntry* p_member); // sorted_member_add.cpp

    char m_unk0x00[0x18];
};

// LIKELY the type of the element; only the set of files is known of it.
struct CUnkElementType {
    char m_unk0x00[0x18];
    CUnkMemberSet m_files; // 0x18
};

// As object_factory_methods.cpp has it, with the members that are used here.
class CDGOOverlayElementAnimableText {
public:
    IniSection* Unk0x004a12d0(CDaviIniFile*& p_file, DaviString p_section, bool& p_made);

    void* Node() const { return m_hasNode ? m_node : 0; }

    char m_unk0x00[0x6c];
    CUnkElementType* m_type; // 0x6c
    DaviString m_name;       // 0x70
    char m_unk0x74[0x94 - 0x74];
    bool m_hasNode; // 0x94
    void* m_node;   // 0x98
};

// Gives the section with this name, and the file that it is in. Without a file one is made of the text of the node, and p_made says
// that the caller has to delete it. When the file, made here or given by the caller, has the name of another one under "ini" in its
// section "general", the section is looked up there, with the name of the element and "_" before its own. That other file is kept by
// the type of the element. A section that is missing is made, by 0x004dc210 (ini_file.cpp).
// FUNCTION: KNIGHTRIDER 0x004a12d0
IniSection* CDGOOverlayElementAnimableText::Unk0x004a12d0(CDaviIniFile*& p_file, DaviString p_section, bool& p_made)
{
    p_made = false;
    if (!p_file) {
        DaviString name = Unk0x0048dda0(Node());
        DaviString text = Unk0x0048df10(Node());
        p_file = new CDaviIniFakeFile(name, text);
        p_made = true;
    }
    DaviString section(p_section);
    IniSection* general = p_file->FindSection("general");
    if (general) {
        IniEntry* entry = general->FindEntry("ini");
        if (entry) {
            DaviString path = reinterpret_cast<CUnk0x004844c0*>(Unk0x00484500())
                                  ->Unk0x004844c0(reinterpret_cast<CDaviSettingInfo*>(entry)->Unk0x004dd850(), "MenuIni");
            section = m_name + "_" + p_section;
            if (p_made) {
                delete p_file;
            }
            CDaviRCPtr<CDaviIniFile> file = CDaviIniFileSystem::OpenDefault(path);
            m_type->m_files.Unk0x004dd9c0(reinterpret_cast<CDaviIniRawTextEntry*>(file.Get()));
            p_file = file.Get();
            p_made = false;
        }
    }
    return reinterpret_cast<IniSection*>(reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210(section.Text()));
}
