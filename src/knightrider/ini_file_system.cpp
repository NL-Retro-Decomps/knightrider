#include "davi_array_insert.h"
#include "ini_file.h"

#include <string.h>

#pragma auto_inline(off)
// FUNCTION: KNIGHTRIDER 0x004ddb50
template <>
void DaviArray<CDaviRCPtr<CDaviIniRawTextEntry> >::Insert(
    CDaviRCPtr<CDaviIniRawTextEntry>* p_where, int p_count, const CDaviRCPtr<CDaviIniRawTextEntry>& p_item)
{
    static_cast<CUnkInsertRow<CDaviRCPtr<CDaviIniRawTextEntry> >*>(this)->InsertHere(p_where, p_count, p_item);
}
#pragma auto_inline(on)

// GLOBAL: KNIGHTRIDER 0x0065b610
CDaviIniFileSystem* CDaviIniFileSystem::s_default;

// FUNCTION: KNIGHTRIDER 0x004da780
void CDaviIniFileSystem::DestroyDefault()
{
    if (s_default) {
        delete s_default;
        s_default = 0;
    }
}

// FUNCTION: KNIGHTRIDER 0x004da860
CDaviRCPtr<CDaviIniFile> CDaviIniFileSystem::OpenDefault(const DaviString& p_name)
{
    return Default()->Open(p_name, true);
}

// FUNCTION: KNIGHTRIDER 0x004da900
CDaviIniFile* CDaviIniFileSystem::OpenDefaultRaw(const DaviString& p_name)
{
    return Default()->Open(p_name, true);
}

// FUNCTION: KNIGHTRIDER 0x004da990
CDaviIniFileSystem::CDaviIniFileSystem()
    : m_texts(CompareRawText), m_statistics(new CDaviIniStatistics), m_name("Default system")
{
}

// FUNCTION: KNIGHTRIDER 0x004da9f0
void CDaviIniFileSystem::RemoveUnused()
{
    int i = 0;
    while (i < m_files.Count()) {
        if (m_files[i]->Refs() > 0) {
            i++;
        }
        else {
            CloseAt(i);
        }
    }
}

inline bool ReadFile(CDaviIniFile* p_file, DaviString& p_text)
{
    CDaviIniFileReader reader(p_file->Name());
    if (!p_file->Parse(&reader)) {
        p_text = "";
        return false;
    }
    p_text = reader.Text();
    return true;
}

// Does not match yet: the compiler puts more functions in place here than in the game.
// A file that does not exist gives an empty one, unless p_create is false.
// FUNCTION: KNIGHTRIDER 0x004daa70
CDaviIniFile* CDaviIniFileSystem::Open(const DaviString& p_name, bool p_create)
{
    int index;
    if (FindFile(p_name, index)) {
        CDaviIniFile* open = m_files[index];
        if (open) {
            m_statistics->Find(open->Name())->m_asked++;
            return open;
        }
    }
    CDaviIniFile* file = new CDaviIniDiskFile(p_name);
    bool found;
    int kept = m_texts.Search(p_name, found);
    if (found && kept >= 0) {
        CDaviIniStringReader reader(m_texts[kept]->Text());
        file->Parse(&reader);
    }
    else {
        DaviString text;
        if (!ReadFile(file, text) && !p_create) {
            delete file;
            return 0;
        }
        IniSection* section = file->FindSection("CDaviIniFileSystem");
        if (section && section->GetBool("Keep", false)) {
            m_texts.Add(new CDaviIniRawTextEntry(p_name, text), p_name);
        }
    }
    m_files.Add(file);
    file->SetSystem(this);
    IniUse* use = m_statistics->FindOrAdd(file->Name());
    use->m_read++;
    use->m_asked++;
    return file;
}

// FUNCTION: KNIGHTRIDER 0x004daca0
CDaviIniFile* CDaviIniFileSystem::Open(const DaviString& p_name)
{
    return Open(p_name, true);
}

// FUNCTION: KNIGHTRIDER 0x004dacb0
CDaviRCPtr<CDaviIniFile> CDaviIniFileSystem::OpenCounted(const DaviString& p_name)
{
    return Open(p_name, true);
}

// FUNCTION: KNIGHTRIDER 0x004dacd0
bool CDaviIniFileSystem::FindFile(const DaviString& p_name, int& p_index) const
{
    for (int i = 0; i < m_files.Count(); i++) {
        if (strcmpi(m_files[i]->Name().Text(), p_name.Text()) == 0) {
            p_index = i;
            return true;
        }
    }
    p_index = -1;
    return false;
}

// A file that is still in use only leaves the list.
// FUNCTION: KNIGHTRIDER 0x004dad30
bool CDaviIniFileSystem::Close(const char* p_name)
{
    CDaviIniFile* file = FindFile(p_name);
    if (file) {
        if (file->Refs() > 0) {
            return Forget(file);
        }
        bool found = Forget(file);
        delete file;
        return found;
    }
    return false;
}

// The linker kept one copy of equal functions, so this also serves other classes.
// TEMPLATE: KNIGHTRIDER 0x004d9280
// DaviSortedArray<CDaviRCPtr<CDaviIniRawTextEntry>,DaviString>::Search

// TEMPLATE: KNIGHTRIDER 0x00401c20
// CDaviRC::DeleteThis

// TEMPLATE: KNIGHTRIDER 0x0043b5a0
// CDaviRCPtr<CFixedProperty>::operator=

// TEMPLATE: KNIGHTRIDER 0x0043b940
// CDaviRCPtr<CFixedProperty>::~CDaviRCPtr<CFixedProperty>

// SYNTHETIC: KNIGHTRIDER 0x0043c3d0
// CDaviRCPtr<CFixedProperty>::`scalar deleting destructor'

// TEMPLATE: KNIGHTRIDER 0x00401c40
// CDaviRC::Release


// TEMPLATE: KNIGHTRIDER 0x004a88d0
// DaviArray<CDaviIniFile *>::Remove
