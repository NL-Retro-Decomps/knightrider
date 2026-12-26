// Between DaviMem::CDefaultAllocator and CDaviInterpolatedFormula. The names are ours.

#include <ctype.h>
#include <string.h>

template <class T>
inline const T& Min(const T& p_a, const T& p_b)
{
    return p_a < p_b ? p_a : p_b;
}

inline unsigned char ToUpper(unsigned char p_char)
{
    if (p_char >= 'a' && p_char <= 'z') {
        return p_char - ('a' - 'A');
    }
    return p_char;
}

inline bool IsSlash(unsigned char p_char)
{
    return p_char == '/' || p_char == '\\';
}

// FUNCTION: KNIGHTRIDER 0x004de730
const char* FindTextNoCase(const char* p_text, const char* p_find)
{
    int find = strlen(p_find);
    int length = strlen(p_text);
    if (find > length) {
        return 0;
    }
    for (int i = 0; i <= length - find; i++) {
        const unsigned char* text = (const unsigned char*) p_text + i;
        const unsigned char* wanted = (const unsigned char*) p_find;
        while (*text && *wanted && toupper(*text) == toupper(*wanted)) {
            text++;
            wanted++;
        }
        if (!*wanted) {
            return p_text + i;
        }
    }
    return 0;
}

// Does not match yet: the last comparisons are laid out differently.
// FUNCTION: KNIGHTRIDER 0x004de7f0
int CompareMemory(const void* p_a, unsigned int p_sizeA, const void* p_b, unsigned int p_sizeB, int p_exact)
{
    if (!p_a) {
        return p_b ? -1 : 0;
    }
    if (!p_b) {
        return 1;
    }
    unsigned int size = Min(p_sizeA, p_sizeB);
    int result;
    if (p_exact == 1) {
        result = memcmp(p_a, p_b, size);
    }
    else {
        result = _memicmp(p_a, p_b, size);
    }
    return result ? (result < 0 ? -1 : 1) : (p_sizeA < p_sizeB ? -1 : (p_sizeA > p_sizeB ? 1 : result));
}

// FUNCTION: KNIGHTRIDER 0x004de880
int CompareText(const char* p_a, const char* p_b, int p_exact)
{
    if (!p_a) {
        return p_b ? -1 : 0;
    }
    if (!p_b) {
        return 1;
    }
    if (!p_exact) {
        return strcmpi(p_a, p_b);
    }
    return strcmp(p_a, p_b);
}

// Compares two paths without regard to case. '/' and '\\' are the same.
// Does not match yet: one jump goes to the other of two equal pieces of code.
// FUNCTION: KNIGHTRIDER 0x004de8f0
int ComparePath(const char* p_a, const char* p_b)
{
    const char* text = p_a;
    int other = p_b - p_a;
    for (;;) {
        unsigned char a = ToUpper(*text);
        unsigned char b = ToUpper(text[other]);
        if (a != b) {
            if (!a) {
                return -1;
            }
            if (!b) {
                return 1;
            }
            if (!IsSlash(a) || !IsSlash(b)) {
                return a < b ? -1 : 1;
            }
            text++;
        }
        else {
            if (!a) {
                return 0;
            }
            text++;
        }
    }
}
