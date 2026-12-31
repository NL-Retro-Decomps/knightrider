#ifndef DAVI_STRING_H
#define DAVI_STRING_H

#include <string.h>

// The class name is the game's (it is in the names of templates). Members and functions are ours.

// The text of a string, shared by every DaviString that has the same value.
struct DaviStringData {
    static DaviStringData* Create(const char* p_text, unsigned int p_capacity, unsigned int p_length);

    char* Text() { return reinterpret_cast<char*>(this + 1); }

    unsigned short m_refs;     // 0x00
    unsigned short m_length;   // 0x02
    unsigned short m_capacity; // 0x04
};

// The header with its text as a member.
struct DaviStringChars {
    unsigned short m_unk0x00[3];
    char m_text[1]; // 0x06
};

class DaviString {
public:
    DaviString();
    DaviString(const char* p_text);
    DaviString(const char* p_text, unsigned int p_start, unsigned int p_length);
    DaviString(const DaviString& p_other, unsigned int p_start, unsigned int p_length);
    DaviString(const DaviString& p_other);
    DaviString(char p_fill, unsigned int p_length);
    ~DaviString();

    DaviString& operator=(const DaviString& p_other);
    DaviString& operator=(const char* p_text);
    DaviString& operator+=(const DaviString& p_other);
    DaviString& operator+=(char p_char);
    DaviString& operator+=(const char* p_text);
    bool operator==(const DaviString& p_other) const;
    bool operator!=(const DaviString& p_other) const;
    DaviString operator+(const DaviString& p_other) const;
    DaviString operator+(const char* p_text) const;
    DaviString operator+(char p_char) const;
    friend DaviString operator+(const char* p_text, const DaviString& p_other);

    static DaviString Format(const char* p_format, ...);

    DaviString& Append(const char* p_text, unsigned int p_length);
    bool IsSpace() const;
    bool IsFloat() const;
    float ToFloat() const;
    int ToInt() const;
    bool IsInt() const;
    bool ToBool(bool p_default) const;
    bool ToBool() const;
    int Find(const DaviString& p_other, unsigned int p_start) const;
    int FindNoCase(const DaviString& p_other, unsigned int p_start) const;
    int TrimRight();
    int TrimLeft();
    DaviString Mid(unsigned int p_start, unsigned int p_length) const;
    void Remove(unsigned int p_start, unsigned int p_length);
    void SetAt(unsigned int p_index, char p_char);
    DaviString& MakeUpper();
    DaviString& MakeLower();

    const char* Text() const { return m_data->Text(); }
    unsigned int Length() const { return m_data->m_length; }

    // LIKELY the game has a comparison like this: reading the other text first gives the instructions of 0x004b4770,
    // 0x00438490, 0x004e0130 and 0x00509050. The name is ours.
    int CompareNoCase(const DaviString& p_other) const
    {
        const char* other = p_other.Text();
        return strcmpi(Text(), other);
    }

    // One character. LIKELY the game has an operator for this: reading through a member gives the instructions of
    // 0x004a1b40, and Text()[p_index] does not.
    char At(int p_index) const { return reinterpret_cast<const DaviStringChars*>(m_data)->m_text[p_index]; }

private:
    DaviString(DaviStringData* p_data) : m_data(p_data) {}

    static DaviStringData* Empty();
    void Set(const char* p_text);
    void Set(const char* p_text, unsigned int p_start, unsigned int p_length);
    void Release();
    void MakeUnique();

    static DaviStringData* s_empty;
    static bool s_formatting;

    DaviStringData* m_data; // 0x00
};

#endif
