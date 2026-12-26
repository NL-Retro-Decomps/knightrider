#include "davi_string.h"

#include "davi_memory.h"

#include <ctype.h>
#include <float.h>
#include <limits.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int ParseBool(const char* p_text);
const char* FindTextNoCase(const char* p_text, const char* p_find);

inline bool IsBool(int p_value)
{
    return p_value == 0 || p_value == 1;
}

inline bool IsTrue(int p_value)
{
    return p_value == 1 || p_value == 3;
}

// GLOBAL: KNIGHTRIDER 0x0065b600
DaviStringData* DaviString::s_empty;

// GLOBAL: KNIGHTRIDER 0x0065b604
bool DaviString::s_formatting;

// Marks that the shared buffer is in use. Nothing seems to read the mark.
struct FormatGuard {
    FormatGuard(bool& p_flag) : m_flag(p_flag) { m_flag = true; }
    ~FormatGuard() { m_flag = false; }

    bool& m_flag;
};

inline DaviStringData* DaviString::Empty()
{
    if (!s_empty) {
        s_empty = DaviStringData::Create(0, 0, 0);
    }
    s_empty->m_refs++;
    return s_empty;
}

inline void DaviString::Set(const char* p_text)
{
    unsigned int length = 0;
    if (p_text) {
        length = strlen(p_text);
    }
    if (length == 0) {
        m_data = Empty();
    }
    else {
        m_data = DaviStringData::Create(p_text, length, length);
    }
}

inline void DaviString::Set(const char* p_text, unsigned int p_start, unsigned int p_length)
{
    if (p_length == (unsigned int) -1) {
        p_length = strlen(p_text + p_start);
    }
    if (p_length == 0) {
        m_data = Empty();
    }
    else {
        m_data = DaviStringData::Create(p_text + p_start, p_length, p_length);
    }
}

inline void DaviString::Release()
{
    m_data->m_refs--;
    if (m_data->m_refs == 0) {
        unsigned int size = m_data->m_capacity + sizeof(DaviStringData);
        DaviMemory::Get()->Free(m_data, size);
    }
}

inline void DaviString::MakeUnique()
{
    if (m_data->m_refs > 1) {
        m_data->m_refs--;
        m_data = DaviStringData::Create(m_data->Text(), m_data->m_length, m_data->m_length);
    }
}

// FUNCTION: KNIGHTRIDER 0x004d9620
DaviString& DaviString::Append(const char* p_text, unsigned int p_length)
{
    unsigned int length = m_data->m_length;
    if (length + p_length + 1 <= m_data->m_capacity && m_data->m_refs == 1) {
        memmove(m_data->Text() + m_data->m_length, p_text, p_length);
        m_data->m_length += p_length;
        m_data->Text()[m_data->m_length] = 0;
        return *this;
    }
    DaviStringData* data = DaviStringData::Create(m_data->Text(), length + p_length, length);
    memcpy(data->Text() + data->m_length, p_text, p_length);
    data->m_length += p_length;
    data->Text()[data->m_length] = 0;
    Release();
    m_data = data;
    return *this;
}

// FUNCTION: KNIGHTRIDER 0x004d9700
DaviString DaviString::Format(const char* p_format, ...)
{
    FormatGuard guard(s_formatting);
    char buffer[2048];
    va_list args;
    va_start(args, p_format);
    buffer[sizeof(buffer) - 1] = 0;
    _vsnprintf(buffer, sizeof(buffer) - 1, p_format, args);
    return DaviString(buffer);
}

// FUNCTION: KNIGHTRIDER 0x004d97c0
bool DaviString::IsSpace() const
{
    for (unsigned int i = 0; i < m_data->m_length; i++) {
        unsigned char c = m_data->Text()[i];
        if (!isspace(c)) {
            return false;
        }
    }
    return true;
}

// FUNCTION: KNIGHTRIDER 0x004d9810
bool DaviString::IsFloat() const
{
    float value = FLT_MAX;
    return sscanf(m_data->Text(), "%f", &value) == 1 && value != FLT_MAX;
}

// FUNCTION: KNIGHTRIDER 0x004d9860
float DaviString::ToFloat() const
{
    return (float) atof(m_data->Text());
}

// FUNCTION: KNIGHTRIDER 0x004d9870
int DaviString::ToInt() const
{
    return atoi(m_data->Text());
}

// FUNCTION: KNIGHTRIDER 0x004d9880
bool DaviString::IsInt() const
{
    int value = INT_MAX;
    return sscanf(m_data->Text(), "%d", &value) == 1 && value != INT_MAX;
}

// FUNCTION: KNIGHTRIDER 0x004d98c0
bool DaviString::ToBool(bool p_default) const
{
    int value = ParseBool(m_data->Text());
    if (IsBool(value)) {
        return IsTrue(value);
    }
    return p_default;
}

// FUNCTION: KNIGHTRIDER 0x004d9900
bool DaviString::ToBool() const
{
    return IsTrue(ParseBool(m_data->Text()));
}

// FUNCTION: KNIGHTRIDER 0x004d9930
int DaviString::Find(const DaviString& p_other, unsigned int p_start) const
{
    if (p_start < m_data->m_length && p_other.m_data->m_length != 0) {
        const char* found = strstr(m_data->Text() + p_start, p_other.m_data->Text());
        if (found) {
            return found - m_data->Text();
        }
    }
    return -1;
}

// FUNCTION: KNIGHTRIDER 0x004d9980
int DaviString::FindNoCase(const DaviString& p_other, unsigned int p_start) const
{
    if (p_start < m_data->m_length && p_other.m_data->m_length != 0) {
        const char* found = FindTextNoCase(m_data->Text() + p_start, p_other.m_data->Text());
        if (found) {
            return found - m_data->Text();
        }
    }
    return -1;
}

// FUNCTION: KNIGHTRIDER 0x004d99d0
int DaviString::TrimRight()
{
    int count = 0;
    unsigned int start;
    for (int i = m_data->m_length - 1; i >= 0; i--) {
        unsigned char c = m_data->Text()[i];
        if (!isspace(c)) {
            break;
        }
        start = i;
        count++;
    }
    if (count > 0) {
        Remove(start, count);
    }
    return count;
}

// FUNCTION: KNIGHTRIDER 0x004d9a90
int DaviString::TrimLeft()
{
    int length = m_data->m_length;
    int count = 0;
    for (int i = 0; i < length; i++) {
        unsigned char c = m_data->Text()[i];
        if (!isspace(c)) {
            break;
        }
        count++;
    }
    if (count > 0) {
        Remove(0, count);
    }
    return count;
}

// FUNCTION: KNIGHTRIDER 0x004d9b40
DaviString DaviString::Mid(unsigned int p_start, unsigned int p_length) const
{
    return DaviString(m_data->Text(), p_start, p_length);
}

// FUNCTION: KNIGHTRIDER 0x004d9bb0
void DaviString::Remove(unsigned int p_start, unsigned int p_length)
{
    if (p_length == (unsigned int) -1) {
        p_length = m_data->m_length - p_start;
    }
    if (p_length > 0) {
        MakeUnique();
        memmove(m_data->Text() + p_start, m_data->Text() + p_start + p_length,
                m_data->m_length - p_start - p_length + 1);
        m_data->m_length -= p_length;
    }
}

// FUNCTION: KNIGHTRIDER 0x004d9c30
DaviString DaviString::operator+(const DaviString& p_other) const
{
    DaviString result(DaviStringData::Create(m_data->Text(), p_other.m_data->m_length + m_data->m_length, m_data->m_length));
    result.Append(p_other.m_data->Text(), p_other.m_data->m_length);
    return result;
}

// FUNCTION: KNIGHTRIDER 0x004d9cc0
DaviString DaviString::operator+(const char* p_text) const
{
    unsigned int length = strlen(p_text);
    DaviString result(DaviStringData::Create(m_data->Text(), m_data->m_length + length, m_data->m_length));
    result.Append(p_text, length);
    return result;
}

// FUNCTION: KNIGHTRIDER 0x004d9d50
DaviString DaviString::operator+(char p_char) const
{
    DaviString result(DaviStringData::Create(m_data->Text(), m_data->m_length + 1, m_data->m_length));
    result.Append(&p_char, 1);
    return result;
}

// FUNCTION: KNIGHTRIDER 0x004d9dd0
void DaviString::SetAt(unsigned int p_index, char p_char)
{
    if (!p_char) {
        if (p_index < m_data->m_length) {
            MakeUnique();
            m_data->Text()[m_data->m_length = p_index] = 0;
        }
    }
    else if (p_index < m_data->m_length) {
        MakeUnique();
        m_data->Text()[p_index] = p_char;
    }
    else {
        Append(&p_char, 1);
    }
}

// FUNCTION: KNIGHTRIDER 0x004d9e90
DaviString& DaviString::MakeUpper()
{
    unsigned int length = m_data->m_length;
    for (unsigned int i = 0; i < length; i++) {
        unsigned char c = m_data->Text()[i];
        if (islower(c)) {
            SetAt(i, toupper(c));
        }
    }
    return *this;
}

// FUNCTION: KNIGHTRIDER 0x004d9fa0
DaviString& DaviString::MakeLower()
{
    unsigned int length = m_data->m_length;
    for (unsigned int i = 0; i < length; i++) {
        unsigned char c = m_data->Text()[i];
        if (isupper(c)) {
            SetAt(i, tolower(c));
        }
    }
    return *this;
}

// FUNCTION: KNIGHTRIDER 0x004da0b0
DaviString::DaviString(char p_fill, unsigned int p_length)
{
    m_data = DaviStringData::Create(0, p_length + 1, 0);
    if (p_fill && p_length) {
        memset(m_data->Text(), p_fill, p_length);
        m_data->Text()[m_data->m_length = p_length] = 0;
    }
}

// FUNCTION: KNIGHTRIDER 0x004da130
DaviString operator+(const char* p_text, const DaviString& p_other)
{
    DaviString result(p_text);
    result.Append(p_other.m_data->Text(), p_other.m_data->m_length);
    return result;
}

// FUNCTION: KNIGHTRIDER 0x004da1e0
DaviString::DaviString()
{
    m_data = Empty();
}

// FUNCTION: KNIGHTRIDER 0x004da210
DaviString::DaviString(const char* p_text)
{
    Set(p_text);
}

// FUNCTION: KNIGHTRIDER 0x004da270
DaviString::DaviString(const char* p_text, unsigned int p_start, unsigned int p_length)
{
    Set(p_text, p_start, p_length);
}

// FUNCTION: KNIGHTRIDER 0x004da2e0
DaviString::DaviString(const DaviString& p_other, unsigned int p_start, unsigned int p_length)
{
    Set(p_other.m_data->Text(), p_start, p_length);
}

// FUNCTION: KNIGHTRIDER 0x004da350
DaviString::DaviString(const DaviString& p_other)
{
    m_data = p_other.m_data;
    m_data->m_refs++;
}

// FUNCTION: KNIGHTRIDER 0x004da360
DaviString::~DaviString()
{
    Release();
}

// FUNCTION: KNIGHTRIDER 0x004da3a0
DaviString& DaviString::operator=(const DaviString& p_other)
{
    if (&p_other != this) {
        Release();
        m_data = p_other.m_data;
        m_data->m_refs++;
    }
    return *this;
}

// FUNCTION: KNIGHTRIDER 0x004da3f0
DaviString& DaviString::operator=(const char* p_text)
{
    Release();
    Set(p_text);
    return *this;
}

// FUNCTION: KNIGHTRIDER 0x004da480
DaviString& DaviString::operator+=(const DaviString& p_other)
{
    return Append(p_other.m_data->Text(), p_other.m_data->m_length);
}

// FUNCTION: KNIGHTRIDER 0x004da4a0
DaviString& DaviString::operator+=(char p_char)
{
    if (p_char) {
        Append(&p_char, 1);
    }
    return *this;
}

// FUNCTION: KNIGHTRIDER 0x004da4c0
DaviString& DaviString::operator+=(const char* p_text)
{
    return Append(p_text, strlen(p_text));
}

// FUNCTION: KNIGHTRIDER 0x004da4f0
bool DaviString::operator==(const DaviString& p_other) const
{
    return m_data->m_length == p_other.m_data->m_length && strcmp(m_data->Text(), p_other.m_data->Text()) == 0;
}

// FUNCTION: KNIGHTRIDER 0x004da550
bool DaviString::operator!=(const DaviString& p_other) const
{
    return m_data->m_length != p_other.m_data->m_length || strcmp(m_data->Text(), p_other.m_data->Text()) != 0;
}
