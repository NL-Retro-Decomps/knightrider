#include "davi_setting.h"
#include "ini_file.h"

#include <stdio.h>

#include <ctype.h>
#include <string.h>

int CompareMemory(const void* p_a, unsigned int p_sizeA, const void* p_b, unsigned int p_sizeB, int p_exact);

// FUNCTION: KNIGHTRIDER 0x004dae90
CDaviIniFile::CDaviIniFile(const DaviString& p_name) : m_system(0), m_name(p_name)
{
}

// FUNCTION: KNIGHTRIDER 0x004dafe0
CDaviIniFakeFile::CDaviIniFakeFile(const DaviString& p_name, const DaviString& p_text) : CDaviIniFile(p_name)
{
    CDaviIniStringReader reader(p_text);
    Parse(&reader);
}

// SYNTHETIC: KNIGHTRIDER 0x004db050
// CDaviIniFakeFile::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x004db110
CDaviIniFile::~CDaviIniFile()
{
    for (int i = 0; i < m_sections.Count(); i++) {
        delete m_sections[i];
    }
    m_sections.Clear(false);
}

CDaviIniDiskFile::~CDaviIniDiskFile()
{
    if (m_system) {
        m_system->Forget(this);
    }
}

// SYNTHETIC: KNIGHTRIDER 0x004db200
// CDaviIniDiskFile::`scalar deleting destructor'

// FUNCTION: KNIGHTRIDER 0x004db2e0
IniSection* CDaviIniFile::Section(int p_index) const
{
    return m_sections[p_index];
}

// FUNCTION: KNIGHTRIDER 0x004db2f0
int CDaviIniFile::SectionCount() const
{
    return m_sections.Count();
}

// FUNCTION: KNIGHTRIDER 0x004db300
bool CDaviIniDiskFile::Save()
{
    CDaviIniFileWriter* writer = CDaviIniFileWriter::Create(m_name);
    bool written = Write(writer);
    delete writer;
    return written;
}

// FUNCTION: KNIGHTRIDER 0x004db330
void CDaviIniFile::WriteComments(CDaviIniFileWriterInterface* p_writer, const DaviString& p_text)
{
    DaviString line("");
    if (p_text.Length() > 0) {
        p_writer->WriteLine("");
        for (unsigned int i = 0; i < p_text.Length(); i++) {
            if (p_text.Text()[i] == '\n') {
                p_writer->WriteLine("// " + line);
                line = "";
            }
            else {
                line += p_text.Text()[i];
            }
        }
        p_writer->WriteLine("// " + line);
    }
}

// Does not match yet: two registers are swapped.
// FUNCTION: KNIGHTRIDER 0x004db420
bool CDaviIniFile::Write(CDaviIniFileWriterInterface* p_writer)
{
    if (!p_writer->Open()) {
        m_errors.Add(DaviString::Format("Cannot open file '%s'", m_name.Text()));
        return false;
    }
    for (int i = 0; i < m_sections.Count(); i++) {
        IniSection* section = m_sections[i];
        WriteComments(p_writer, "");
        DaviString line;
        line = DaviString::Format("[%s]", section->m_name.Text());
        p_writer->WriteLine(line);
        for (int j = 0; j < section->m_entries.Count(); j++) {
            IniEntry* entry = section->m_entries[j];
            WriteComments(p_writer, "");
            line = DaviString::Format("%s=%s", entry->Key().Text(), entry->Value().Text());
            p_writer->WriteLine(line);
        }
        p_writer->WriteLine("");
    }
    p_writer->Close();
    return true;
}

inline bool IsBlank(char p_char)
{
    return p_char == ' ' || p_char == '\t';
}

inline bool IsLineEnd(char p_char)
{
    return p_char == 0 || p_char == '\r' || p_char == '\n';
}

inline int TrimmedLength(const char* p_text, int p_length)
{
    while (p_length > 0 && IsBlank(p_text[p_length - 1])) {
        p_length--;
    }
    return p_length;
}

// Does not match yet: the arrays grow through a call where the game has the code in place, and the reverse.
// A line with an error is skipped. The result is only false when the file cannot be opened.
// FUNCTION: KNIGHTRIDER 0x004db650
bool CDaviIniFile::Parse(CDaviIniFileReaderInterface* p_reader)
{
    // The game makes these four and never uses them.
    DaviString unused1;
    DaviString unused2;
    DaviString unused3;
    DaviString unused4;
    bool result = true;
    if (!p_reader->Open()) {
        m_errors.Add(DaviString::Format("File not found '%s'", m_name.Text()));
        result = false;
    }
    else {
        int number = 0;
        IniSection* section = 0;
        const char* text = 0;
        while (p_reader->NextLine(&text)) {
            number++;
            while (IsBlank(*text)) {
                text++;
            }
            switch (*text) {
            case 0:
            case '\r':
            case '\n':
                break;
            case '/':
                while (*text == '/' || *text == ' ') {
                    text++;
                }
                while (!IsLineEnd(*text)) {
                    text++;
                }
                break;
            case '[': {
                text++;
                const char* start = text;
                while (*text != ']' && !IsLineEnd(*text)) {
                    text++;
                }
                DaviString name(start, 0, TrimmedLength(start, text - start));
                if (*text != ']') {
                    m_errors.Add(DaviString::Format("Syntax error at line %d; expected ']'", number));
                    break;
                }
                section = new IniSection(name);
                m_sections.Add(section);
                break;
            }
            default:
                if (isalnum((unsigned char) *text)) {
                    if (!section) {
                        m_errors.Add(DaviString::Format("Syntax error at line %d; setting without section", number));
                        break;
                    }
                    const char* start = text;
                    while (*text != '=' && !IsLineEnd(*text)) {
                        text++;
                    }
                    DaviString key(start, 0, TrimmedLength(start, text - start));
                    if (*text != '=') {
                        m_errors.Add(DaviString::Format("Syntax error at line %d; expected '='", number));
                        break;
                    }
                    do {
                        text++;
                    } while (IsBlank(*text) && !IsLineEnd(*text));
                    start = text;
                    while (!IsLineEnd(*text)) {
                        text++;
                    }
                    DaviString value(start, 0, TrimmedLength(start, text - start));
                    section->m_entries.Add(new IniEntry(key, value));
                }
                break;
            }
        }
        p_reader->Close();
    }
    return result;
}

// FUNCTION: KNIGHTRIDER 0x004dbc80
IniSection* CDaviIniFile::FindSection(const char* p_name) const
{
    for (int i = 0; i < m_sections.Count(); i++) {
        if (strcmpi(m_sections[i]->m_name.Text(), p_name) == 0) {
            return m_sections[i];
        }
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x004dc360
IniSection::~IniSection()
{
    for (int i = 0; i < m_entries.Count(); i++) {
        delete m_entries[i];
    }
    m_entries.Clear(false);
}

// FUNCTION: KNIGHTRIDER 0x004dd6f0
IniEntry* IniSection::FindEntry(const char* p_key) const
{
    unsigned int length = strlen(p_key);
    for (int i = 0; i < m_entries.Count(); i++) {
        const char* text = m_entries[i]->m_text.Text();
        int size = strchr(text, '=') - text;
        if (CompareMemory(text, size, p_key, length, 0) == 0) {
            return m_entries[i];
        }
    }
    return 0;
}

// FUNCTION: KNIGHTRIDER 0x004dc3d0
IniEntry* IniSection::FindOrAddBool(const char* p_key, bool p_default)
{
    return FindOrAdd(p_key, p_default ? "1" : "0");
}

// FUNCTION: KNIGHTRIDER 0x004dc5e0
IniEntry* IniSection::FindOrAddFloat(const char* p_key, float p_default, int p_digits)
{
    char text[64];
    sprintf(text, "%.*f", p_digits, p_default);
    return FindOrAdd(p_key, text);
}

// FUNCTION: KNIGHTRIDER 0x004dc800
IniEntry* IniSection::FindOrAddInt(const char* p_key, int p_default)
{
    char text[64];
    sprintf(text, "%d", p_default);
    return FindOrAdd(p_key, text);
}

// What the settings code calls a list is a file.
// FUNCTION: KNIGHTRIDER 0x004dc210
CDaviSettingCategory* CDaviSettingList::Unk0x004dc210(const char* p_name)
{
    CDaviIniFile* file = reinterpret_cast<CDaviIniFile*>(this);
    IniSection* section = file->FindSection(p_name);
    if (!section) {
        section = new IniSection(p_name);
        static_cast<IniSections&>(file->m_sections).Append(section);
    }
    return reinterpret_cast<CDaviSettingCategory*>(section);
}

// What the settings code calls a category and a setting are a section and its line.
// FUNCTION: KNIGHTRIDER 0x004dca10
CDaviSettingInfo* CDaviSettingCategory::Unk0x004dca10(const char* p_name, const char* p_default)
{
    IniSection* section = reinterpret_cast<IniSection*>(this);
    IniEntry* entry = section->FindEntry(p_name);
    if (!entry) {
        entry = new IniEntry(p_name, p_default);
        static_cast<IniEntries&>(section->m_entries).Append(entry);
    }
    return reinterpret_cast<CDaviSettingInfo*>(entry);
}

// FUNCTION: KNIGHTRIDER 0x004dcd70
int IniSection::GetInt(const char* p_key, int p_default) const
{
    IniEntry* entry = FindEntry(p_key);
    if (entry) {
        DaviString value(strchr(entry->m_text.Text(), '=') + 1);
        return value.ToInt();
    }
    return p_default;
}

// FUNCTION: KNIGHTRIDER 0x004dccc0
float IniSection::GetFloat(const char* p_key, float p_default) const
{
    IniEntry* entry = FindEntry(p_key);
    if (entry) {
        DaviString value(strchr(entry->m_text.Text(), '=') + 1);
        return value.ToFloat();
    }
    return p_default;
}

// FUNCTION: KNIGHTRIDER 0x004dce20
DaviString IniSection::ReadString(const char* p_key, const char* p_default) const
{
    IniEntry* entry = FindEntry(p_key);
    if (entry) {
        return entry->Value();
    }
    return DaviString(p_default);
}

// FUNCTION: KNIGHTRIDER 0x004dcec0
DaviString IniSection::ReadString(const char* p_key, const DaviString& p_default) const
{
    IniEntry* entry = FindEntry(p_key);
    if (entry) {
        return entry->Value();
    }
    return p_default;
}

// GLOBAL: KNIGHTRIDER 0x0065b608
// ?equals@?1??Assign@IniEntry@@QAEXABVDaviString@@0@Z@4V3@A

// GLOBAL: KNIGHTRIDER 0x0065b60c
// ??_B?1??Assign@IniEntry@@QAEXABVDaviString@@0@Z@51

// SYNTHETIC: KNIGHTRIDER 0x004dd810
// ?equals@?1??Assign@IniEntry@@QAEXABVDaviString@@0@Z@$AV2@A

// FUNCTION: KNIGHTRIDER 0x004dd760
void IniEntry::SetValue(const DaviString& p_value)
{
    Assign(Key(), p_value);
}

// FUNCTION: KNIGHTRIDER 0x004dcc10
bool IniSection::GetBool(const char* p_key, bool p_default) const
{
    IniEntry* entry = FindEntry(p_key);
    if (entry) {
        DaviString value(strchr(entry->m_text.Text(), '=') + 1);
        return value.ToBool();
    }
    return p_default;
}

// SYNTHETIC: KNIGHTRIDER 0x004dbc50
// IniEntry::`scalar deleting destructor'

// SYNTHETIC: KNIGHTRIDER 0x004daed0
// CDaviIniFile::`scalar deleting destructor'

// The linker kept one copy of equal functions, so these also serve other classes.

// SYNTHETIC: KNIGHTRIDER 0x0043c2d0
// DaviString::`scalar deleting destructor'

// TEMPLATE: KNIGHTRIDER 0x004b3c10
// DaviArray<IniEntry *>::Clear

// TEMPLATE: KNIGHTRIDER 0x0043bd00
// DaviArray<IniEntry *>::Reserve

// TEMPLATE: KNIGHTRIDER 0x0043b990
// DaviArray<DaviString>::Reserve

// TEMPLATE: KNIGHTRIDER 0x0052ef10
// DaviArray<IniSection *>::NextCapacity

// TEMPLATE: KNIGHTRIDER 0x0043b220
// DaviArray<DaviString>::Clear

// FUNCTION: KNIGHTRIDER 0x004dbf40
float CDaviIniFile::GetFloat(const char* p_section, const char* p_key, float p_default) const
{
    IniSection* section = FindSection(p_section);
    if (section) {
        return section->GetFloat(p_key, p_default);
    }
    return p_default;
}

// FUNCTION: KNIGHTRIDER 0x004dc030
int CDaviIniFile::GetInt(const char* p_section, const char* p_key, int p_default) const
{
    IniSection* section = FindSection(p_section);
    if (section) {
        return section->GetInt(p_key, p_default);
    }
    return p_default;
}

// FUNCTION: KNIGHTRIDER 0x004dbcd0
bool CDaviIniFile::GetBool(IniSection* p_section, const char* p_key, bool p_default) const
{
    if (p_section) {
        return p_section->GetBool(p_key, p_default);
    }
    return p_default;
}

// FUNCTION: KNIGHTRIDER 0x004dbd90
DaviString CDaviIniFile::ReadString(IniSection* p_section, const char* p_key, const char* p_default) const
{
    if (p_section) {
        return p_section->ReadString(p_key, p_default);
    }
    return DaviString(p_default);
}

// Does not match yet: one register is saved earlier here.
// FUNCTION: KNIGHTRIDER 0x004dc120
DaviString CDaviIniFile::ReadString(const char* p_section, const char* p_key, const char* p_default) const
{
    IniSection* section = FindSection(p_section);
    if (section) {
        return section->ReadString(p_key, p_default);
    }
    return DaviString(p_default);
}

class CUnkIniBools {
public:
    bool Unk0x004dbe50(const char* p_section, const char* p_key, bool p_value);
};

// A yes or no from the file, and p_value where the file does not say.
// Does not match yet: one register is saved earlier than in the original.
// FUNCTION: KNIGHTRIDER 0x004dbe50
bool CUnkIniBools::Unk0x004dbe50(const char* p_section, const char* p_key, bool p_value)
{
    IniSection* section = reinterpret_cast<CDaviIniFile*>(this)->FindSection(p_section);
    if (section) {
        IniEntry* entry = section->FindEntry(p_key);
        if (entry) {
            DaviString value(strchr(entry->m_text.Text(), '=') + 1);
            return value.ToBool();
        }
    }
    return p_value;
}
