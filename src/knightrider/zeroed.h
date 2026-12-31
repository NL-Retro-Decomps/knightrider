#ifndef ZEROED_H
#define ZEROED_H

// Members that are set by a constructor of their own. The names are ours.
// LIKELY the game has such members in the classes that use these: the compiler orders the stores of their constructors
// as in the original with them, and in another order without (0x00404000 is a short example). LIKELY they are counted
// pointers (CDaviRCPtr), as in 0x004a0da0, or numbers of sounds and the like. WHICH members of a class are such
// objects is not known: we use the smallest set that gives the order of the original.
template <class T>
class CUnkZeroed {
public:
    CUnkZeroed() : m_value(0) {}

    void operator=(T p_value) { m_value = p_value; }
    operator T() const { return m_value; }
    T operator->() const { return m_value; }

private:
    T m_value; // 0x00
};

// The same, for a member that starts at a value.
template <class T>
class CUnkPreset {
public:
    CUnkPreset(T p_value) : m_value(p_value) {}

    void operator=(T p_value) { m_value = p_value; }
    operator T() const { return m_value; }

private:
    T m_value; // 0x00
};

#endif
