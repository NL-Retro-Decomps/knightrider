// Reads the sets of colours of a vehicle. The words of the settings are the game's, the names are ours.

#include "davi_array.h"
#include "davi_setting.h"
#include "davi_string.h"
#include "ini_file.h"

float __cdecl Unk0x004dea20(const char* p_text, char p_separator, int p_unk); // small_families.cpp

// The one of sibling_shapes.cpp: the parts of a text, with a comma between them.
class CUnkSeparatedText {
public:
    CUnkSeparatedText(const DaviString& p_text);
    float Number(int p_index) const { return Unk0x004dea20(m_text.Text(), m_separator, p_index); }

    DaviString m_text; // 0x00
    char m_separator;  // 0x04
};

// Here a colour: red, green and blue. The name is that of leaf_methods_three.cpp, which has the growing of a row of them; there
// the three are whole numbers.
struct CUnkTriple {
    CUnkTriple() {}
    CUnkTriple(float p_r, float p_g, float p_b) : r(p_r), g(p_g), b(p_b) {}

    float r;
    float g;
    float b;
};

// A row of colours. The linker kept the growing in leaf_methods_three.cpp (0x004b3e90): only with the whole class declared
// here the compiler calls it.
template <>
class DaviArray<CUnkTriple> {
public:
    DaviArray() : m_items(0), m_count(0), m_capacity(0) {}
    ~DaviArray()
    {
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    void Reserve(int p_capacity);

    void Append(const CUnkTriple& p_colour)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (m_count > 1 ? m_count : 1);
            if (capacity > 0xaaaaaaa) {
                capacity = 0xaaaaaaa;
            }
            Reserve(capacity);
        }
        new (m_items + m_count) CUnkTriple(p_colour);
        m_count++;
    }

    CUnkTriple* m_items; // 0x00
    int m_count;         // 0x04
    int m_capacity;      // 0x08
};

typedef DaviArray<CUnkTriple> CUnkColourSet;

// A set as the row of sets keeps it.
class CUnkThreeWordRow {
public:
    CUnkThreeWordRow(const CUnkThreeWordRow& p_other); // row_copies.cpp

    void* m_items;  // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

struct CUnkPointRow;
CUnkPointRow* Unk0x00518bf0(CUnkPointRow* p_from, CUnkPointRow* p_end, CUnkPointRow* p_to); // row_growth_and_walks.cpp

class CUnkColourSets {
public:
    __forceinline void Append(const CUnkThreeWordRow& p_set)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (m_count > 1 ? m_count : 1);
            if (capacity > 0xaaaaaaa) {
                capacity = 0xaaaaaaa;
            }
            CUnkThreeWordRow* sets = (CUnkThreeWordRow*) operator new(capacity * sizeof(CUnkThreeWordRow));
            Unk0x00518bf0(reinterpret_cast<CUnkPointRow*>(m_items), reinterpret_cast<CUnkPointRow*>(m_items + m_count),
                reinterpret_cast<CUnkPointRow*>(sets));
            operator delete(m_items);
            m_items = sets;
            m_capacity = capacity;
        }
        new (m_items + m_count) CUnkThreeWordRow(p_set);
        m_count++;
    }

    CUnkThreeWordRow* m_items; // 0x00
    int m_count;               // 0x04
    int m_capacity;            // 0x08
};

class CUnkLoadedObject {
public:
    void Unk0x00505030(CDaviIniDiskFile* p_file);

    char m_unk0x00[0xcc];
    CUnkColourSets m_colourSets; // 0xcc
};

static inline IniSection* Section(CDaviIniDiskFile* p_file, const char* p_name)
{
    return reinterpret_cast<IniSection*>(reinterpret_cast<CDaviSettingList*>(p_file)->Unk0x004dc210(p_name));
}

// Section "colorsets" says how many sets there are. The sets are in the sections "colorset_0" and so on, each with its colours
// in "color_1" and so on. Each number is multiplied by 1/255, so LIKELY the colours run to 255 in the file. The default "1,1,1" is
// multiplied too, so a colour that is missing is almost black.
// Found by trying: the three numbers are read before they are multiplied.
// FUNCTION: KNIGHTRIDER 0x00505030
void CUnkLoadedObject::Unk0x00505030(CDaviIniDiskFile* p_file)
{
    char name[] = "colorsets";
    int setCount = Section(p_file, name)->GetIntOrAdd("setcount", 0);
    for (int i = 0; i < setCount; i++) {
        CUnkColourSet set;
        DaviString setName = DaviString::Format("colorset_%d", i);
        IniSection* section = Section(p_file, setName.Text());
        int count = section->GetIntOrAdd("arraycount", 0);
        for (int j = 0; j < count; j++) {
            DaviString key = DaviString::Format("color_%d", j + 1);
            DaviString text = reinterpret_cast<CDaviSettingCategory*>(section)->Unk0x004dca10(key.Text(), "1,1,1")->Unk0x004dd850();
            CUnkSeparatedText parts(text);
            float red = parts.Number(0);
            float green = parts.Number(1);
            float blue = parts.Number(2);
            CUnkTriple colour(red * (1.0f / 255.0f), green * (1.0f / 255.0f), blue * (1.0f / 255.0f));
            set.Append(colour);
        }
        m_colourSets.Append(reinterpret_cast<CUnkThreeWordRow&>(set));
    }
}
