// Reading the particle systems of a graphical vehicle from its settings. All names are ours.

#include "davi_array.h"
#include "davi_string.h"

// Of ini_file.h, which has the row below with its body.
struct IniSection {
    int GetInt(const char* p_key, int p_default) const;
    DaviString ReadString(const char* p_key, const char* p_default) const;
};

class CDaviIniFile {
public:
    DaviString ReadString(const char* p_section, const char* p_key, const char* p_default) const;
};

// A base without members, which this compiler still copies as one byte.
struct CUnkNoMembers {};

class CUnkValueRow : public DaviArray<int> {
public:
    void Unk0x00518a80(const CUnkValueRow& p_other); // handlers_and_factories.cpp: takes a copy
};

struct IniUse;

// The empty row, which the linker kept under the name of this one (ini_statistics.cpp).
template <>
class DaviArray<IniUse*> {
public:
    DaviArray();

    IniUse** m_items; // 0x00
    int m_count;      // 0x04
    int m_capacity;   // 0x08
};

// A particle system: the name of its settings and the wheels it is for.
struct CUnkNamedValues : public CUnkNoMembers {
    DaviString m_name;     // 0x00
    CUnkValueRow m_values; // 0x04
};

// The same, as its constructor and its reading of the wheels know it.
class CUnkFlagged : public CUnkNamedValues {
public:
    CUnkFlagged(const DaviString& p_name, bool p_prepared);        // string_holders.cpp
    int Unk0x00505540(const DaviString& p_names, bool p_flag);     // vehicle_steps_two.cpp
};

// The same, copied by a call.
class CUnkNamedWords : public CUnkNamedValues {
public:
    CUnkNamedWords(const CUnkNamedWords& p_other); // row_growth_and_walks.cpp
};

// The same, copied in place.
struct CUnkNamedCopy : public CUnkNoMembers {
    CUnkNamedCopy(const CUnkNamedValues& p_other)
        : CUnkNoMembers(p_other), m_name(p_other.m_name), m_values()
    {
        reinterpret_cast<CUnkValueRow*>(&m_values)->Unk0x00518a80(p_other.m_values);
    }

    DaviString m_name;
    DaviArray<IniUse*> m_values; // 0x04
};

// Ends an item a few inline steps deeper, past the default depth, so that it stays a call of the deleting destructor.
// The number of steps was found by trying.
inline void DestroyDeeper0(CUnkNamedValues* p_item) { DestroyItem(p_item); }
inline void DestroyDeeper1(CUnkNamedValues* p_item) { DestroyDeeper0(p_item); }
inline void DestroyDeeper2(CUnkNamedValues* p_item) { DestroyDeeper1(p_item); }
inline void DestroyDeeper3(CUnkNamedValues* p_item) { DestroyDeeper2(p_item); }
inline void DestroyDeeper4(CUnkNamedValues* p_item) { DestroyDeeper3(p_item); }

struct CUnkParticleRow {
    int NextCapacity() const
    {
        int extra = m_count > 1 ? m_count : 1;
        int capacity = m_count + extra;
        if (capacity > 0x7ffffff) {
            capacity = 0x7ffffff;
        }
        return capacity;
    }
    void Reserve(int p_capacity)
    {
        CUnkNamedValues* items = (CUnkNamedValues*) operator new(p_capacity * sizeof(CUnkNamedValues));
        CUnkNamedValues* to = items;
        CUnkNamedValues* end = m_items + m_count;
        for (CUnkNamedValues* from = m_items; from != end; from++) {
            new (to) CUnkNamedWords(*reinterpret_cast<const CUnkNamedWords*>(from));
            DestroyDeeper4(from);
            to++;
        }
        operator delete(m_items);
        m_items = items;
        m_capacity = p_capacity;
    }

    void Add(const CUnkNamedValues& p_item)
    {
        if (m_count + 1 > m_capacity) {
            Reserve(NextCapacity());
        }
        new (m_items + m_count) CUnkNamedCopy(p_item);
        m_count++;
    }

    CUnkNamedValues* m_items; // 0x00
    int m_count;              // 0x04
    int m_capacity;           // 0x08
};

// FUNCTION: KNIGHTRIDER 0x005055e0
void Unk0x005055e0(CDaviIniFile* p_file, IniSection* p_section, CUnkParticleRow* p_systems, bool p_wheels)
{
    int count = p_section->GetInt("count", 0);
    for (int i = 0; i < count; i++) {
        DaviString key = DaviString::Format("%s_%d", "particlesystem", i);
        DaviString section = p_section->ReadString(key.Text(), "none");
        DaviString name = p_file->ReadString(section.Text(), "inifile", "");
        CUnkFlagged system(name, p_wheels);
        if (p_wheels) {
            DaviString wheels = p_file->ReadString(section.Text(), "Wheels", "");
            if (wheels.Length()) {
                system.Unk0x00505540(wheels, true);
            }
        }
        p_systems->Add(system);
    }
}
