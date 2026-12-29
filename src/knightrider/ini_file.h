#ifndef INI_FILE_H
#define INI_FILE_H

#include "davi_array.h"
#include "davi_memory.h"
#include "davi_rc.h"
#include "davi_string.h"
#include "davi_rc_ptr.h"
#include "davi_sorted_array.h"
#include "ini_file_io.h"
#include "ini_raw_text.h"
#include "ini_statistics.h"

#include <string.h>

// The class names CDaviIniFile and CDaviIniFileSystem are the game's. Members, functions and the other names
// are ours.

class CDaviIniFileSystem;

// One line of a section.
struct IniEntry {
    IniEntry(const DaviString& p_key, const DaviString& p_value)
    {
        Assign(p_key, p_value);
    }

    void Assign(const DaviString& p_key, const DaviString& p_value)
    {
        static DaviString equals("=");
        m_text = p_key + equals + p_value;
    }

    void SetValue(const DaviString& p_value);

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

// The lines of a section, with their own way to add one: the count grows by itself or by one, whichever is
// more, and the growing is put in place.
class IniEntries : public DaviArray<IniEntry*> {
public:
    __forceinline void Append(IniEntry* const& p_entry)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (1 < m_count ? m_count : 1);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            Reserve(capacity);
        }
        new (m_items + m_count) IniEntry*(p_entry);
        m_count++;
    }
};

// SIZE 0x10
struct IniSection {
    IniSection(const DaviString& p_name) : m_name(p_name) {}
    ~IniSection();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }
    void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }

    IniEntry* FindEntry(const char* p_key) const;
    bool GetBool(const char* p_key, bool p_default) const;
    int GetInt(const char* p_key, int p_default) const;
    float GetFloat(const char* p_key, float p_default) const;
    DaviString ReadString(const char* p_key, const char* p_default) const;
    DaviString ReadString(const char* p_key, const DaviString& p_default) const;
    IniEntry* FindOrAdd(const char* p_key, const char* p_default);
    IniEntry* FindOrAddBool(const char* p_key, bool p_default);
    DaviString GetString(const char* p_key, const char* p_default);
    DaviString GetString(const char* p_key, const DaviString& p_default);
    IniEntry* FindOrAddFloat(const char* p_key, float p_default, int p_digits);
    IniEntry* FindOrAddInt(const char* p_key, int p_default);
    bool GetBoolOrAdd(const char* p_key, bool p_default);
    float GetFloatOrAdd(const char* p_key, float p_default);
    int GetIntOrAdd(const char* p_key, int p_default);

    DaviString m_name;             // 0x00
    DaviArray<IniEntry*> m_entries; // 0x04
};

// The line with this key, which is added with the default value when the section does not have it.
__forceinline IniEntry* IniSection::FindOrAdd(const char* p_key, const char* p_default)
{
    IniEntry* entry = FindEntry(p_key);
    if (!entry) {
        entry = new IniEntry(p_key, p_default);
        static_cast<IniEntries&>(m_entries).Append(entry);
    }
    return entry;
}

// The sections of a file, with the same way to add one as the lines of a section have.
class IniSections : public DaviArray<IniSection*> {
public:
    __forceinline void Append(IniSection* const& p_section)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (1 < m_count ? m_count : 1);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            Reserve(capacity);
        }
        new (m_items + m_count) IniSection*(p_section);
        m_count++;
    }
};

// SIZE 0x28
// VTABLE: KNIGHTRIDER 0x00613b40
class CDaviIniFile : public CDaviRC {
    friend class CDaviSettingList;

public:
    CDaviIniFile(const DaviString& p_name);
    ~CDaviIniFile();

    bool Parse(CDaviIniFileReaderInterface* p_reader);
    bool Write(CDaviIniFileWriterInterface* p_writer);
    void WriteComments(CDaviIniFileWriterInterface* p_writer, const DaviString& p_text);
    IniSection* Section(int p_index) const;
    int SectionCount() const;
    IniSection* FindSection(const char* p_name) const;
    float GetFloat(const char* p_section, const char* p_key, float p_default) const;
    int GetInt(const char* p_section, const char* p_key, int p_default) const;
    bool GetBool(IniSection* p_section, const char* p_key, bool p_default) const;
    DaviString ReadString(IniSection* p_section, const char* p_key, const char* p_default) const;
    DaviString ReadString(const char* p_section, const char* p_key, const char* p_default) const;
    const DaviString& Name() const { return m_name; }
    void SetSystem(CDaviIniFileSystem* p_system) { m_system = p_system; }

protected:
    CDaviIniFileSystem* m_system;     // 0x08
    DaviString m_name;                // 0x0c
    DaviArray<IniSection*> m_sections; // 0x10
    DaviArray<DaviString> m_errors;    // 0x1c
};

// An ini file on the disk.
// VTABLE: KNIGHTRIDER 0x00613b38
class CDaviIniDiskFile : public CDaviIniFile {
public:
    CDaviIniDiskFile(const DaviString& p_name) : CDaviIniFile(p_name) {}
    ~CDaviIniDiskFile();

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }
    void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }

    bool Save();
};

// An ini file made from a text.
// VTABLE: KNIGHTRIDER 0x00613b48
class CDaviIniFakeFile : public CDaviIniFile {
public:
    CDaviIniFakeFile(const DaviString& p_name, const DaviString& p_text);

    void* operator new(unsigned int p_size) { return DaviMemory::Get()->Allocate(p_size); }
    void operator delete(void* p_block, unsigned int p_size) { DaviMemory::Get()->Free(p_block, p_size); }
};

// The files that are open. Files with "Keep" in their section "CDaviIniFileSystem" also stay in memory as text.
// SIZE 0x2c
class CDaviIniFileSystem {
public:
    CDaviIniFileSystem();
    // The game has an empty loop over the files that are still in use. LIKELY it warned about them in a debug build.
    ~CDaviIniFileSystem()
    {
        RemoveUnused();
        int count = m_files.Count();
        for (int i = 0; i < count; i++) {
        }
    }

    static void DestroyDefault();
    static CDaviRCPtr<CDaviIniFile> OpenDefault(const DaviString& p_name);
    static CDaviIniFile* OpenDefaultRaw(const DaviString& p_name);

    CDaviIniFile* Open(const DaviString& p_name);
    CDaviRCPtr<CDaviIniFile> OpenCounted(const DaviString& p_name);
    CDaviIniFile* Open(const DaviString& p_name, bool p_create);
    bool Close(const char* p_name);
    void RemoveUnused();
    bool FindFile(const DaviString& p_name, int& p_index) const;

    bool FindFile(CDaviIniFile* p_file, int& p_index) const
    {
        for (int i = 0; i < m_files.Count(); i++) {
            if (m_files[i] == p_file) {
                p_index = i;
                return true;
            }
        }
        p_index = -1;
        return false;
    }

    // Takes a file out of the list, but does not delete it.
    bool Forget(CDaviIniFile* p_file)
    {
        int index;
        if (FindFile(p_file, index)) {
            m_files[index]->SetSystem(0);
            m_files.Remove(index, 1);
            return true;
        }
        return false;
    }

private:
    friend class CUnk0x0042a7e0;
    friend class CUnkDetailSettings;
    friend class CUnkCar;

    void CloseAt(int p_index)
    {
        m_files[p_index]->SetSystem(0);
        delete m_files[p_index];
        m_files.Remove(p_index, 1);
    }

public:
    static CDaviIniFileSystem* Default()
    {
        if (!s_default) {
            s_default = new CDaviIniFileSystem;
        }
        return s_default;
    }

private:
    CDaviIniFile* FindFile(const DaviString& p_name) const
    {
        for (int i = 0; i < m_files.Count(); i++) {
            if (strcmpi(m_files[i]->Name().Text(), p_name.Text()) == 0) {
                return m_files[i];
            }
        }
        return 0;
    }

    static CDaviIniFileSystem* s_default;

    DaviSortedArray<CDaviRCPtr<CDaviIniRawTextEntry>, DaviString> m_texts; // 0x00
    DaviArray<CDaviIniFile*> m_files;                                      // 0x18
    CDaviRCPtr<CDaviIniStatistics> m_statistics;                           // 0x24
    DaviString m_name;                                                     // 0x28
};

#endif
