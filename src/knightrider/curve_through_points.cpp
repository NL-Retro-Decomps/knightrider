// Putting a point in a curve, and working out the curve between the points. The names are ours. The object is STRONGLY
// SUPPORTED to be a CDaviInterpolatedFormula: see formula_piece_inserting.cpp, which has the inserts that are called here.

#include "davi_array.h"

// What leaf_methods_three.cpp, small_tables.cpp, key_feedback_and_index.cpp and physics_and_race_steps.cpp call a piece.
struct CUnkSixInts;
struct CUnkSixFields;
struct CUnkSixValues;
struct CUnkBlock24;
CUnkBlock24* Unk0x004df960(const CUnkBlock24* p_first, const CUnkBlock24* p_last, CUnkBlock24* p_to); // small_tables.cpp
CUnkSixInts* Unk0x004df9a0(const CUnkSixInts& p_value, int p_count, CUnkSixInts* p_out);              // leaf_methods_three.cpp
void Unk0x004df9e0(const CUnkSixFields* p_value, int p_count, CUnkSixFields* p_out);                  // leaf_methods_three.cpp
void Unk0x004dfa30(CUnkSixValues* p_first, CUnkSixValues* p_last, CUnkSixValues* p_end); // key_feedback_and_index.cpp

struct CUnkSixInts {
    CUnkSixInts& Unk0x004df440(const CUnkSixInts& p_other); // tiny_methods2.cpp: takes the values of another

    int m_values[6];
};

// A point, and the four numbers of the curve from there to the next one.
struct CUnkCurvePiece {
    CUnkCurvePiece(float p_time, float p_value, float p_cube = 0.0f, float p_square = 0.0f, float p_slope = 0.0f, float p_start = 0.0f)
        : m_cube(p_cube), m_square(p_square), m_slope(p_slope), m_start(p_start)
    {
        m_time = p_time;
        m_value = p_value;
    }

    float m_time;   // 0x00
    float m_value;  // 0x04
    float m_cube;   // 0x08
    float m_square; // 0x0c
    float m_slope;  // 0x10
    float m_start;  // 0x14
};

class CUnkPieceRowAt {
public:
    void Unk0x004df470(int p_index, int p_count, const CUnkSixInts& p_item); // formula_piece_inserting.cpp
};

class CUnkPieceRowWhere {
public:
    void Unk0x004df6c0(CUnkSixFields* p_where, int p_count, const CUnkSixFields& p_item); // formula_piece_inserting.cpp
};

class CUnkCurvePieces {
public:
    int Unk0x004df360(const float& p_at, bool* p_found) const; // physics_and_race_steps.cpp: the search
};

inline CUnkCurvePiece* CopyPieces(const CUnkCurvePiece* p_from, const CUnkCurvePiece* p_end, CUnkCurvePiece* p_to)
{
    return reinterpret_cast<CUnkCurvePiece*>(Unk0x004df960(reinterpret_cast<const CUnkBlock24*>(p_from),
        reinterpret_cast<const CUnkBlock24*>(p_end), reinterpret_cast<CUnkBlock24*>(p_to)));
}

inline CUnkCurvePiece* FillPieces(const CUnkCurvePiece& p_item, int p_count, CUnkCurvePiece* p_to)
{
    return reinterpret_cast<CUnkCurvePiece*>(
        Unk0x004df9a0(reinterpret_cast<const CUnkSixInts&>(p_item), p_count, reinterpret_cast<CUnkSixInts*>(p_to)));
}

inline void AssignPieces(const CUnkCurvePiece& p_item, int p_count, CUnkCurvePiece* p_to)
{
    Unk0x004df9e0(reinterpret_cast<const CUnkSixFields*>(&p_item), p_count, reinterpret_cast<CUnkSixFields*>(p_to));
}

inline void MovePiecesUp(CUnkCurvePiece* p_from, CUnkCurvePiece* p_end, CUnkCurvePiece* p_to)
{
    Unk0x004dfa30(reinterpret_cast<CUnkSixValues*>(p_from), reinterpret_cast<CUnkSixValues*>(p_end),
        reinterpret_cast<CUnkSixValues*>(p_to));
}

inline void* NewPieces(int p_count)
{
    return operator new(p_count * sizeof(CUnkCurvePiece));
}

inline void FreePieces(void* p_items)
{
    operator delete(p_items);
}

// As DaviSortedArray of davi_sorted_array.h. The original put other parts of it in place in each of the two functions below.
class CUnkSortedPieces {
public:
    typedef int (*Compare)(CUnkCurvePiece p_item, const float& p_key);

    int Count() const { return m_count; }
    CUnkCurvePiece& operator[](int p_index) { return m_items[p_index]; }
    const CUnkCurvePiece& operator[](int p_index) const { return m_items[p_index]; }
    CUnkCurvePiece* End() { return m_items + m_count; }

    __forceinline int Search(const float& p_key, bool& p_found) const
    {
        if (Count() == 0) {
            p_found = false;
            return 0;
        }
        int first = 0;
        int up = m_descending ? 1 : -1;
        p_found = false;
        int last = Count() - 1;
        int middle;
        int order;
        do {
            middle = (first + last) / 2;
            order = m_compare((*this)[middle], p_key);
            if (order == 0) {
                p_found = true;
            }
            else {
                order = order < 0 ? -1 : 1;
                if (order == up) {
                    first = middle + 1;
                }
                else {
                    last = middle - 1;
                }
            }
        } while (!p_found && first <= last);
        if (!p_found && order == up) {
            return middle + 1;
        }
        return middle;
    }

    int RoomFor(int p_count) const
    {
        int capacity = m_count + (p_count < m_count ? m_count : p_count);
        if (capacity > static_cast<int>(0x7fffffff / sizeof(CUnkCurvePiece))) {
            capacity = 0x7fffffff / sizeof(CUnkCurvePiece);
        }
        return capacity;
    }

    __forceinline void Insert(CUnkCurvePiece* p_where, int p_count, const CUnkCurvePiece& p_item)
    {
        CUnkCurvePiece* end = m_items + m_count;
        if (m_count + p_count > m_capacity) {
            int capacity = RoomFor(p_count);
            CUnkCurvePiece* items = static_cast<CUnkCurvePiece*>(NewPieces(capacity));
            CUnkCurvePiece* to = CopyPieces(m_items, p_where, items);
            to = FillPieces(p_item, p_count, to);
            CopyPieces(p_where, end, to);
            DestroyItems(m_items, end);
            FreePieces(m_items);
            m_items = items;
            m_count += p_count;
            m_capacity = capacity;
        }
        else {
            int tail = end - p_where;
            if (tail < p_count) {
                CopyPieces(p_where, end, p_where + p_count);
                FillPieces(p_item, p_count - tail, end);
                AssignPieces(p_item, tail, p_where);
                m_count += p_count;
            }
            else if (p_count > 0) {
                CopyPieces(end - p_count, end, end);
                MovePiecesUp(p_where, end - p_count, end);
                AssignPieces(p_item, p_count, p_where);
                m_count += p_count;
            }
        }
    }

    // Does nothing when there is a piece at this time already.
    __forceinline bool Add(const CUnkCurvePiece& p_item, const float& p_key)
    {
        bool found;
        int index = Search(p_key, found);
        if (m_unique && found) {
            return false;
        }
        Insert(m_items + index, 1, p_item);
        return true;
    }

    int Find(const float& p_key, bool* p_found) const
    {
        return reinterpret_cast<const CUnkCurvePieces*>(this)->Unk0x004df360(p_key, p_found);
    }

    void AddFirst(const CUnkCurvePiece& p_item)
    {
        float time;
        reinterpret_cast<int&>(time) = reinterpret_cast<const int&>(p_item.m_time);
        bool found;
        int index = Find(time, &found);
        if (!m_unique || !found) {
            reinterpret_cast<CUnkPieceRowAt*>(this)->Unk0x004df470(index, 1, reinterpret_cast<const CUnkSixInts&>(p_item));
        }
    }

    void AddLast(const CUnkCurvePiece& p_item)
    {
        float time;
        reinterpret_cast<int&>(time) = reinterpret_cast<const int&>(p_item.m_time);
        bool found;
        int index = Find(time, &found);
        if (!m_unique || !found) {
            reinterpret_cast<CUnkPieceRowWhere*>(this)->Unk0x004df6c0(
                reinterpret_cast<CUnkSixFields*>(m_items + index), 1, reinterpret_cast<const CUnkSixFields&>(p_item));
        }
    }

    __forceinline void RemoveLast(int p_index)
    {
        CUnkCurvePiece* to = m_items + p_index;
        CUnkCurvePiece* end = m_items + m_count;
        for (CUnkCurvePiece* from = m_items + p_index + 1; from != end; from++) {
            reinterpret_cast<CUnkSixInts*>(to)->Unk0x004df440(*reinterpret_cast<const CUnkSixInts*>(from));
            to++;
        }
        DestroyItems(End() - 1, End());
        m_count--;
    }

    __forceinline void RemoveFirst(int p_index)
    {
        CUnkCurvePiece* to = m_items + p_index;
        CUnkCurvePiece* end = m_items + m_count;
        for (CUnkCurvePiece* from = m_items + p_index + 1; from != end; from++) {
            to->m_time = from->m_time;
            to->m_value = from->m_value;
            to->m_cube = from->m_cube;
            to->m_square = from->m_square;
            to->m_slope = from->m_slope;
            to->m_start = from->m_start;
            to++;
        }
        DestroyItems(End() - 1, End());
        m_count--;
    }

private:
    CUnkCurvePiece* m_items; // 0x00
    int m_count;             // 0x04
    int m_capacity;          // 0x08
    int m_descending;        // 0x0c
    Compare m_compare;       // 0x10
    bool m_unique;           // 0x14
};

class CUnkCurve {
public:
    bool Unk0x004df0c0(float p_time, float p_value);
    void Unk0x004dee20();

    char m_unk0x00[0x04];
    float m_low;  // 0x04
    float m_high; // 0x08
    char m_unk0x0c[0x20 - 0x0c];
    CUnkSortedPieces m_pieces; // 0x20
    bool m_ready;              // 0x38
};

// Works out the curve between each two points, as a Catmull-Rom spline. For the two at the ends it needs a point more, so it
// adds one there and takes it away again.
// Does not match yet: one addition and the zeros of the second added piece stand in another order.
// FUNCTION: KNIGHTRIDER 0x004dee20
void CUnkCurve::Unk0x004dee20()
{
    CUnkCurvePiece first(m_pieces[0].m_time - 1.0f, m_pieces[0].m_value);
    m_pieces.AddFirst(first);
    CUnkCurvePiece& end = m_pieces[m_pieces.Count() - 1];
    CUnkCurvePiece last(end.m_time + 1.0f, end.m_value);
    m_pieces.AddLast(last);
    for (unsigned int i = 1; i < m_pieces.Count() - 2; i++) {
        CUnkCurvePiece& piece = m_pieces[i];
        float before = m_pieces[i - 1].m_value;
        float to = m_pieces[i + 1].m_value;
        float from;
        reinterpret_cast<int&>(from) = reinterpret_cast<int&>(piece.m_value);
        float after = m_pieces[i + 2].m_value;
        piece.m_cube = (3.0f * from - before - 3.0f * to + after) * 0.5f;
        piece.m_square = (2.0f * before - 5.0f * from + 4.0f * to - after) * 0.5f;
        piece.m_slope = (to - before) * 0.5f;
        piece.m_start = (from + from) * 0.5f;
    }
    m_pieces.RemoveLast(m_pieces.Count() - 1);
    m_pieces.RemoveFirst(0);
    m_ready = true;
}

// Puts a point in the curve, unless its time is outside the limits. Gives true also when that time has a point already.
// Does not match yet: two registers, and the moment at which the new memory is stored.
// FUNCTION: KNIGHTRIDER 0x004df0c0
bool CUnkCurve::Unk0x004df0c0(float p_time, float p_value)
{
    if (m_low > p_time || m_high < p_time) {
        return false;
    }
    CUnkCurvePiece piece(p_time, p_value);
    m_pieces.Add(piece, p_time);
    m_ready = false;
    return true;
}