#ifndef INI_FILE_H
#define INI_FILE_H

#include "davi_array.h"
#include "davi_memory.h"
#include "davi_rc.h"
#include "davi_string.h"
#include "ini_file_io.h"

#include <string.h>

// The class names CDaviIniFile and CDaviIniFileSystem are the game's. Members, functions and the other names
// are ours.

class CDaviIniFileSystem;

// One line of a section.
struct IniEntry {
    IniEntry(const DaviString& p_key, const DaviString& p_value)
    {
        static DaviString equals("=");
        m_text = p_key + equals + p_value;
    }

    DaviString Key() const
    {
        const char* equals = strchr(m_text.Text(), '=');
        return DaviString(m_text, 0, equals - m_text.Text());
    }
    DaviString Value() const { return DaviString(strchr(m_text.Text(), '=') + 1); }

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }
    void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }

    DaviString m_text; // 0x00
};

// SIZE 0x10
struct IniSection {
    IniSection(const DaviString& p_name) : m_name(p_name) {}
    ~IniSection();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }
    void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }

    DaviString m_name;             // 0x00
    DaviArray<IniEntry*> m_entries; // 0x04
};

// SIZE 0x28
// VTABLE: KNIGHTRIDER 0x00613b40
class CDaviIniFile : public CDaviRC {
public:
    CDaviIniFile(const DaviString& p_name);
    ~CDaviIniFile();

    bool Parse(CDaviIniFileReaderInterface* p_reader);
    bool Write(CDaviIniFileWriterInterface* p_writer);
    void WriteComments(CDaviIniFileWriterInterface* p_writer, const DaviString& p_text);
    IniSection* Section(int p_index) const;
    int SectionCount() const;
    IniSection* FindSection(const char* p_name) const;
    const DaviString& Name() const { return m_name; }
    void SetSystem(CDaviIniFileSystem* p_system) { m_system = p_system; }

protected:
    CDaviIniFileSystem* m_system;     // 0x08
    DaviString m_name;                // 0x0c
    DaviArray<IniSection*> m_sections; // 0x10
    DaviArray<DaviString> m_errors;    // 0x1c
};

// An ini file on the disk.
class CDaviIniDiskFile : public CDaviIniFile {
public:
    CDaviIniDiskFile(const DaviString& p_name) : CDaviIniFile(p_name) {}

    bool Save();
};

// SIZE 0x2c
class CDaviIniFileSystem {
public:
    CDaviIniFile* Open(const DaviString& p_name);
    CDaviIniFile* Open(const DaviString& p_name, bool p_create);
    void RemoveUnused();
    bool FindFile(const DaviString& p_name, int& p_index) const;

private:
    char m_unknown0x00[0x18];
    DaviArray<CDaviIniFile*> m_files; // 0x18
    CDaviRC* m_statistics;            // 0x24
    DaviString m_name;                // 0x28
};

#endif
