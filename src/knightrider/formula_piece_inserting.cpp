// Putting one piece into the row of a formula a number of times (0x004dee20 does it at the front and at the end). The names
// are ours. That the row is that of CDaviInterpolatedFormula is STRONGLY SUPPORTED: 0x004dee20 and 0x004df0c0 keep it at
// 0x20 of the object that small_constructors.cpp makes. leaf_methods_three.cpp and option_readers_and_curves.cpp call that
// object CUnkCurve.

#include "davi_array.h"

// A piece: a place, a value and LIKELY the four numbers of the curve up to the next place (0x004dee20 fills them in).
// All six are really floats: 0x004dee20 reads and writes them with fld and fstp. They are ints here only because the functions
// below copy them as whole numbers. medium_passers.cpp has the same piece as CUnkKeyOf0x18, and leaf_methods_three.cpp has it
// under the two names used here.
struct CUnkSixInts {
    CUnkSixInts& Unk0x004df440(const CUnkSixInts& p_other); // tiny_methods2.cpp: takes the values of another

    int m_a;
    int m_b;
    int m_c;
    int m_d;
    int m_e;
    int m_f;
};

// The same piece, for the function where the original has the assignment in place. Two types only serve the match.
struct CUnkSixFields {
    CUnkSixFields& operator=(const CUnkSixFields& p_other)
    {
        m_a = p_other.m_a;
        m_b = p_other.m_b;
        m_c = p_other.m_c;
        m_d = p_other.m_d;
        m_e = p_other.m_e;
        m_f = p_other.m_f;
        return *this;
    }

    int m_a;
    int m_b;
    int m_c;
    int m_d;
    int m_e;
    int m_f;
};

void Unk0x004df9e0(const CUnkSixFields* p_value, int p_count, CUnkSixFields* p_out); // leaf_methods_three.cpp: AssignItems

inline void AssignPieces(const CUnkSixInts& p_item, int p_count, CUnkSixInts* p_to)
{
    for (; p_count-- > 0; p_to++) {
        p_to->Unk0x004df440(p_item);
    }
}

inline void MovePiecesUp(CUnkSixInts* p_from, CUnkSixInts* p_end, CUnkSixInts* p_to)
{
    while (p_from != p_end) {
        --p_to;
        --p_end;
        p_to->Unk0x004df440(*p_end);
    }
}

inline void AssignManyPieces(const CUnkSixInts& p_item, int p_count, CUnkSixInts* p_to)
{
    Unk0x004df9e0(reinterpret_cast<const CUnkSixFields*>(&p_item), p_count, reinterpret_cast<CUnkSixFields*>(p_to));
}

inline void AssignPieces(const CUnkSixFields& p_item, int p_count, CUnkSixFields* p_to)
{
    AssignItems(p_item, p_count, p_to);
}

inline void MovePiecesUp(CUnkSixFields* p_from, CUnkSixFields* p_end, CUnkSixFields* p_to)
{
    MoveItemsUp(p_from, p_end, p_to);
}

inline void AssignManyPieces(const CUnkSixFields& p_item, int p_count, CUnkSixFields* p_to)
{
    AssignItems(p_item, p_count, p_to);
}

template <class T>
inline T* NewItems(int p_count)
{
    return static_cast<T*>(operator new(p_count * sizeof(T)));
}

inline void FreeItems(void* p_items)
{
    operator delete(p_items);
}

template <class T>
inline T* CopyRow(const T* p_from, const T* p_end, T* p_to)
{
    for (; p_from != p_end; p_to++, p_from++) {
        new (p_to) T(*p_from);
    }
    return p_to;
}

// The insert of numbered_row_inserting.cpp.
template <class T>
class CUnkPieceRow : public DaviArray<T> {
public:
    int RoomFor(int p_count) const
    {
        int capacity = m_count + (p_count < m_count ? m_count : p_count);
        if (capacity > static_cast<int>(0x7fffffff / sizeof(T))) {
            capacity = 0x7fffffff / sizeof(T);
        }
        return capacity;
    }

    __forceinline void InsertHere(T* p_where, int p_count, const T& p_item)
    {
        T* end = m_items + m_count;
        if (m_count + p_count > m_capacity) {
            int capacity = RoomFor(p_count);
            T* items = NewItems<T>(capacity);
            T* to = CopyRow(m_items, p_where, items);
            to = FillItems(p_item, p_count, to);
            CopyRow(p_where, end, to);
            DestroyItems(m_items, end);
            FreeItems(m_items);
            m_items = items;
            m_count += p_count;
            m_capacity = capacity;
        }
        else {
            int tail = end - p_where;
            if (tail < p_count) {
                CopyRow(p_where, end, p_where + p_count);
                FillItems(p_item, p_count - tail, end);
                AssignPieces(p_item, tail, p_where);
                m_count += p_count;
            }
            else if (p_count > 0) {
                CopyRow(end - p_count, end, end);
                MovePiecesUp(p_where, end - p_count, end);
                AssignManyPieces(p_item, p_count, p_where);
                m_count += p_count;
            }
        }
    }
};

// The two differ only in how the place is given and in what the compiler put in place.
class CUnkPieceRowAt : public CUnkPieceRow<CUnkSixInts> {
public:
    void Unk0x004df470(int p_index, int p_count, const CUnkSixInts& p_item);
};

// FUNCTION: KNIGHTRIDER 0x004df470
void CUnkPieceRowAt::Unk0x004df470(int p_index, int p_count, const CUnkSixInts& p_item)
{
    InsertHere(m_items + p_index, p_count, p_item);
}

class CUnkPieceRowWhere : public CUnkPieceRow<CUnkSixFields> {
public:
    void Unk0x004df6c0(CUnkSixFields* p_where, int p_count, const CUnkSixFields& p_item);
};

// FUNCTION: KNIGHTRIDER 0x004df6c0
void CUnkPieceRowWhere::Unk0x004df6c0(CUnkSixFields* p_where, int p_count, const CUnkSixFields& p_item)
{
    InsertHere(p_where, p_count, p_item);
}
