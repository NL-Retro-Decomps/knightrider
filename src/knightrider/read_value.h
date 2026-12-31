#ifndef READ_VALUE_H
#define READ_VALUE_H

// Reads a value through an inline function, as a getter does. LIKELY the original has a small getter in the places
// where this is used: with one the compiler loads the value at the call and in the register of the original, without
// one it does so earlier or in another register (0x0053ecf0 is a short example). WHICH class such a getter belongs to
// is not known. The names are ours.
template <class T>
inline T ReadValue(const T& p_value)
{
    return p_value;
}

template <class T>
inline const T& ReadReference(const T& p_value)
{
    return p_value;
}

#endif
