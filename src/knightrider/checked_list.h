// A list that looks at its index first, as the list of sounds in the sound engine does (g_unk0x0065b5f4, 0x1c). The test
// does nothing in the release build, but it decides in which order the compiler loads the index and the list: see "A check
// that is gone" in docs/COMPILER.md. DaviArray does not have it: with the test there, 42 functions stop matching.
// The names and the exact test are ours.
#ifndef CHECKED_LIST_H
#define CHECKED_LIST_H

inline void CheckIndex(bool) {}

template <class T>
struct CheckedList {
    T* m_items;  // 0x00
    int m_count; // 0x04

    T& operator[](int p_index) const
    {
        CheckIndex(p_index >= 0 && p_index < m_count);
        return m_items[p_index];
    }
};

#endif
