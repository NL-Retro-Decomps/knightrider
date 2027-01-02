# Compiler problems

Small examples that stand on their own: no header of this project, one command each. Compile with `cl /c /O2 /Ob2 /ML /GR` of [the compiler](../COMPILER.md) and compare the function with the original, leaving out the bytes that the linker fills in. The names are ours.

## Open: the registers of `strcmpi` on two strings (0x4b4770)

The code has the right length and the same instructions, with other registers. `reccmp` calls it effective.

```cpp
#include <string.h>

struct StringData { int m_refs; short m_length; char m_text[1]; };
struct String {
    StringData* m_data;
    const char* Text() const { return m_data->m_text; }
};
struct Use { int m_unk0x00; int m_unk0x04; String m_name; };

int CompareUse(Use* p_use, const String& p_name)
{
    return strcmpi(p_use->m_name.Text(), p_name.Text());
}
```

Tried without a match: both texts in locals in either order, a reference to the member, an inline helper with strings or texts, and `&m_data->m_text[0]`.

## Open: the end of a three way comparison (0x4de7f0)

Ours is 138 bytes, the original 129. The original tests `result == 0` first, compares the two sizes, and shares its `return` blocks with the test of the sign.

```cpp
#include <string.h>

inline const unsigned int& Min(const unsigned int& p_a, const unsigned int& p_b)
{
    return p_a < p_b ? p_a : p_b;
}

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
```

CONFIRMED: with `if` statements instead of the one `return`, `ebx` and `ebp` are saved at the start of the function, which the original does not do. So the source is LIKELY one expression. More than ten forms of it gave no match.

## Partly solved: the maximum in `NextCapacity` (0x52ef10)

This form has other registers than the original:

```cpp
class Row {
public:
    int NextCapacity(int p_needed) const;
    void* m_items;
    int m_count;
    int m_capacity;
};

int Row::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    if (extra < m_count) {
        extra = m_count;
    }
    int capacity = m_count + extra;
    if (capacity > 0x1fffffff) {
        capacity = 0x1fffffff;
    }
    return capacity;
}
```

CONFIRMED: with `int capacity = m_count + (extra < m_count ? m_count : extra);` instead of the `if` and the sum, it matches.

It is not in `davi_array.h` yet. The template is put in place in other functions that do not match yet, and there the change lowers `CDaviIniStatistics::FindOrAdd` (0x4e04d0) from 63.7% to 43.3%, while `DaviArray::Insert` (0x4ddb50) rises from 49.9% to 67.6%.

## Open: one inline depth for two destructors (0x4db110)

`CDaviIniFile::~CDaviIniFile` matches with `#pragma inline_depth(3)`. In `ini_file.cpp` the deleting destructor of `CDaviIniDiskFile` (0x4db200), which matches now, then drops to 90.9%. No standalone example yet: it takes the classes of the file.

A file of its own for `CDaviIniFile::~CDaviIniFile` does not help. CONFIRMED by trying: the deleting destructors 0x4daed0 and 0x4db200 put this destructor in place and drop to 11.0% and 27.0% without it, and the destructor itself drops to 36.7% away from the rest of `ini_file.cpp`.

## Open: `CCommonDifficultySettings` (0x539e80)

Its deleting destructor calls `DaviArray::Clear`, ours calls what `Clear` calls: 223 bytes against 192. No inline depth from 2 to 8 gives it, while its two neighbours match with one ([COMPILER.md](../COMPILER.md)).

## Open: two registers in the focus walk of `CDaviMenuWindow` (0x4a5ed0 and five like it)

`menu_window_focus.cpp` holds the closest form. The original loads the focused control as `mov edx, [ecx + 8]`, `mov eax, [edx + 0x2b0]`, ours as `mov eax, [ecx + 8]` with the address added first; the last virtual call takes its table in `eax`, ours in `edx`. With a getter written out in the class of the controls `reccmp` reports an effective match, which does not count, and then 0x4a1f80 needs another getter. Six functions of 415 bytes follow from one solution: they differ only in the link (0x2b0, 0x2e8, 0x320, 0x358, 0x390).

What did bring it there, in order of effect: the branch without a focus as a member function of its own that is put in place; `IsAvailable` as an inline loop over `GetParent`, which returns a counted pointer by value; the destructor of the pointer to an object written out; `return` when the walk comes round and `break` when it finds a control.

## Solved: a store between `push` and `call` (0x50b200)

The original pushes `this`, stores a member and then calls. No special form is needed: the compiler orders two plain statements this way.

```cpp
class Owner;
class Target {
public:
    void Register(Owner* p_owner);
};
class Owner {
public:
    void Set(Target* p_target, int p_unused);
    char m_unk0x00[0xd0];
    Target* m_target; // 0xd0
};

void Owner::Set(Target* p_target, int p_unused)
{
    m_target = p_target;
    p_target->Register(this);
}
```

## Open: a zero that stays in a register in `DaviSortedArray::Search` (0x4e12a0 and four like it)

0x43be20, 0x43bfb0, 0x4d9280 and 0x53a730 have the same difference; all five come from one template (`davi_sorted_array.h`).

The original reads the count once, into `ebp`, where it stays as `last` (`dec ebp` follows later). It makes a zero in `eax` before the first test and uses it for four things: `cmp ebp, eax`, `p_found = false` and the result when the list is empty, and `first = 0` after that test. The second `p_found = false` writes a plain 0.

- Reading the count once, as `int last = Count();` with `last--` later, puts `this` and `last` in the right registers: 65.84% becomes 72.50%. CONFIRMED on a copy, not put in the source because it does not match yet.
- About 9,700 versions were compiled and none scored above 75.61%. In the last 4,824 the comparison with a zero in a register was looked for directly, and none had it. Tried were: other orders and types of the variables, results that return a variable, other loops, small inline functions, and an index check as in `checked_list.h`. Options of the compiler do not give it either (30 tried).
