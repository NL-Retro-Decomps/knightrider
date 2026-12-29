// Making a sound source for music and giving its number. The names are ours, except CSndSourceMusic.

#include <new.h>

struct CUnkTextRecord;

// The constructor is in sound_sources_and_lookups.cpp.
class CSndSourceMusic {
public:
    CSndSourceMusic();

    char m_unk0x00[0x54];
};

class CUnkRecordKeeper {
public:
    void Unk0x004d3510(const CUnkTextRecord& p_record, int p_unused); // leaf_methods_three.cpp
};

struct CUnkSoundNumber {
    CUnkSoundNumber(int p_value) : m_value(p_value) {}

    int m_value;
};

// As DaviArray, with everything put in place (see row_appends.cpp).
template <class T>
struct CUnkGrownRow {
    __forceinline void Add(const T& p_item)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > (int) (0x7fffffff / sizeof(T))) {
                capacity = 0x7fffffff / sizeof(T);
            }
            T* items = (T*) operator new(capacity * sizeof(T));
            T* target = items;
            T* end = m_items + m_count;
            for (T* source = m_items; source != end; source++, target++) {
                new (target) T(*source);
            }
            operator delete(m_items);
            m_capacity = capacity;
            m_items = items;
        }
        new (m_items + m_count) T(p_item);
        m_count++;
    }

    T* m_items;     // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

class CUnkMusicSources {
public:
    CUnkSoundNumber Unk0x004d2de0(const CUnkTextRecord& p_record);

    char m_unk0x00[0x1c];
    CUnkGrownRow<CSndSourceMusic*> m_sources; // 0x1c
};

// FUNCTION: KNIGHTRIDER 0x004d2de0
CUnkSoundNumber CUnkMusicSources::Unk0x004d2de0(const CUnkTextRecord& p_record)
{
    int number = m_sources.m_count;
    CSndSourceMusic* source = new CSndSourceMusic;
    reinterpret_cast<CUnkRecordKeeper*>(source)->Unk0x004d3510(p_record, number);
    m_sources.Add(source);
    return number;
}
