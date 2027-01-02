// Rows that grow or are copied, and two walks over lists. All names are ours unless noted.

#include "davi_string.h"
#include "davi_array_insert.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

struct CUnkPair32 {
    int m_unk0x00;
    int m_unk0x04;
};

struct CUnkTriple32 {
    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
};

// The growth rule as the original has it in this row.
template <>
inline int DaviArray<CUnkPair32>::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (extra < m_count ? m_count : extra);
    if (capacity > 0x0fffffff) {
        capacity = 0x0fffffff;
    }
    return capacity;
}

// TEMPLATE: KNIGHTRIDER 0x005188e0
// DaviArray<CUnkPair32>::Reserve

// FUNCTION: KNIGHTRIDER 0x0043cb40
template <>
void DaviArray<CUnkPair32>::Insert(CUnkPair32* p_where, int p_count, const CUnkPair32& p_item)
{
    static_cast<CUnkInsertRow<CUnkPair32>*>(this)->InsertHere(p_where, p_count, p_item);
}

template class DaviArray<CUnkPair32>;

// TEMPLATE: KNIGHTRIDER 0x004fb510
// DaviArray<CDaviRCPtr<CUnkRowObject> >::Reserve
class CUnkRowObject : public CDaviRC {};

template class DaviArray<CDaviRCPtr<CUnkRowObject> >;

#pragma auto_inline(off)

// A growing row of which only the taking over of another row is known.
class CUnkTripleRow {
public:
    void Unk0x004b3e20(const CUnkTripleRow& p_other);
    void Drop()
    {
        operator delete(m_items);
        m_capacity = 0;
        m_count = 0;
        m_items = 0;
    }

    CUnkTriple32* m_items; // 0x00
    int m_count;           // 0x04
    int m_capacity;        // 0x08
};

class CUnkTripleHolder {
public:
    void Unk0x005130a0(const CUnkTripleRow& p_other);

    char m_unk0x00[0x2c];
    CUnkTripleRow m_unk0x2c; // 0x2c
};

// FUNCTION: KNIGHTRIDER 0x004b3e20
void CUnkTripleRow::Unk0x004b3e20(const CUnkTripleRow& p_other)
{
    int count = p_other.m_count;
    if (count) {
        m_items = (CUnkTriple32*) operator new(count * sizeof(CUnkTriple32));
        m_capacity = count;
        CopyItems(p_other.m_items, p_other.m_items + p_other.m_count, m_items);
        m_count = p_other.m_count;
    }
}

// FUNCTION: KNIGHTRIDER 0x005130a0
void CUnkTripleHolder::Unk0x005130a0(const CUnkTripleRow& p_other)
{
    if (&p_other != &m_unk0x2c) {
        m_unk0x2c.Drop();
        int count = p_other.m_count;
        if (count) {
            m_unk0x2c.m_items = (CUnkTriple32*) operator new(count * sizeof(CUnkTriple32));
            m_unk0x2c.m_capacity = count;
            CopyItems(p_other.m_items, p_other.m_items + p_other.m_count, m_unk0x2c.m_items);
            m_unk0x2c.m_count = p_other.m_count;
        }
    }
}

class CUnkPlainCounted {
public:
    virtual ~CUnkPlainCounted();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkCarriedSet {
public:
    void Unk0x0043b270(CDaviRCPtr<CUnkPlainCounted> p_value);
};

struct CUnkCarriedNode {
    CUnkPlainCounted* m_item; // 0x00
    CUnkCarriedNode* m_next;  // 0x04
};

struct CUnkCarriedList {
    char m_unk0x00[0xbc];
    CUnkCarriedNode m_first; // 0xbc
};

struct CUnkCarrier {
    char m_unk0x00[0xbc];
    CUnkCarriedSet m_unk0xbc; // 0xbc
};

// Hands every object of one list to the set of another owner, and counts them.
// FUNCTION: KNIGHTRIDER 0x0048e800
int Unk0x0048e800(CUnkCarriedList* p_from, CUnkCarrier* p_to)
{
    int count = 0;
    for (CUnkCarriedNode* node = &p_from->m_first; node; node = node->m_next) {
        // The counted pointer is gone at the end of this line: it counts the object up and down again, and deletes one
        // that nobody else counts. The original does the same, and uses the object after it.
        CUnkPlainCounted* value = CDaviRCPtr<CUnkPlainCounted>(node->m_item).Get();
        if (value) {
            p_to->m_unk0xbc.Unk0x0043b270(value);
            count++;
        }
    }
    return count;
}

class CEffectTextureJitter : public CDaviRC {
public:
    CEffectTextureJitter();

    char m_unk0x08[0x18];
};

struct IniSection;

class CUnkJitterSettings {
public:
    void Unk0x004f9a00(IniSection* p_section);
};

class CUnk0x004f7a70 {
public:
    void Unk0x004f7a70(IniSection* p_section);

    char m_unk0x00[0x48];
    CDaviRCPtr<CEffectTextureJitter> m_unk0x48; // 0x48
};

// FUNCTION: KNIGHTRIDER 0x004f7a70
void CUnk0x004f7a70::Unk0x004f7a70(IniSection* p_section)
{
    CEffectTextureJitter* jitter = new CEffectTextureJitter;
    m_unk0x48 = jitter;
    ((CUnkJitterSettings*) jitter)->Unk0x004f9a00(p_section);
}

#pragma auto_inline(on)

// An object that counts its own references and goes without the -1.
class CUnkKeptThing {
public:
    virtual ~CUnkKeptThing();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkKeptCounted : public CDaviRC {
};

// TEMPLATE: KNIGHTRIDER 0x004fb3b0
// DaviArray<CDaviRCPtr<CUnkKeptThing> >::operator=
// Taking the address makes the compiler write it out; this compiler has no other way for an operator.
typedef DaviArray<CDaviRCPtr<CUnkKeptThing> > CUnkThingRow;
void (CUnkThingRow::*g_copyThingRow)(const CUnkThingRow&) = &CUnkThingRow::operator=;

// TEMPLATE: KNIGHTRIDER 0x004fb460
// DaviArray<CDaviRCPtr<CUnkKeptCounted> >::operator=
typedef DaviArray<CDaviRCPtr<CUnkKeptCounted> > CUnkCountedRow;
void (CUnkCountedRow::*g_copyCountedRow)(const CUnkCountedRow&) = &CUnkCountedRow::operator=;

// A counted object that lets go of its holder when only that one and the pointer are left.
struct CUnkHolderCount {
    char m_unk0x00[4];
    int m_refs; // 0x04
};

struct CUnkHolder {
    virtual void Unk0x00(int p_count); // vtable+0x00
    CUnkHolderCount* m_unk0x04;        // 0x04
};

class CUnkAttached {
public:
    virtual ~CUnkAttached();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            m_refs = -1;
            delete this;
        }
    }

    int m_refs;           // 0x04
    CUnkHolder* m_holder; // 0x08
};

struct CUnkAttachedPtr {
    CUnkAttachedPtr(const CUnkAttachedPtr& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkAttachedPtr()
    {
        if (m_object) {
            CUnkHolder* holder = m_object->m_holder;
            if (holder) {
                if (holder->m_unk0x04) {
                    if (holder->m_unk0x04->m_refs - 1 == 1) {
                        holder->Unk0x00(holder->m_unk0x04->m_refs - 1);
                    }
                }
            }
        }
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkAttached* m_object; // 0x00
};

// TEMPLATE: KNIGHTRIDER 0x0043b6d0
// DaviArray<CUnkAttachedPtr>::Clear

// TEMPLATE: KNIGHTRIDER 0x004b38b0
// DaviArray<CUnkAttachedPtr>::Add

// SYNTHETIC: KNIGHTRIDER 0x00528020
// CUnkAttachedPtr::`scalar deleting destructor'

// TEMPLATE: KNIGHTRIDER 0x0043c220
// DaviArray<CUnkAttachedPtr>::Reserve
template class DaviArray<CUnkAttachedPtr>;

// A row of words whose copy is the function at 0x00518a80.
class CUnkValueRow : public DaviArray<int> {
public:
    CUnkValueRow(const CUnkValueRow& p_other) { Unk0x00518a80(p_other); }

    void Unk0x00518a80(const CUnkValueRow& p_other); // handlers_and_factories.cpp
};

// SYNTHETIC: KNIGHTRIDER 0x00518d80
// CUnkValueRow::`scalar deleting destructor'

// TEMPLATE: KNIGHTRIDER 0x00518850
// DaviArray<CUnkValueRow>::Reserve
template class DaviArray<CUnkValueRow>;

struct CUnkPoint {
    int m_unk0x00[3];
};

// A row of triples that copies itself in memory of exactly its size.
struct CUnkPointRow : public DaviArray<CUnkPoint> {
    CUnkPointRow(const CUnkPointRow& p_other)
    {
        int count = p_other.m_count;
        if (count) {
            m_items = (CUnkPoint*) operator new(count * sizeof(CUnkPoint));
            m_capacity = count;
            CopyItems(p_other.m_items, p_other.m_items + p_other.m_count, m_items);
            m_count = p_other.m_count;
        }
    }
};

// Moves rows of triples to memory that holds none yet, and gives the end of the copy.
// FUNCTION: KNIGHTRIDER 0x00518bf0
CUnkPointRow* Unk0x00518bf0(CUnkPointRow* p_from, CUnkPointRow* p_end, CUnkPointRow* p_to)
{
    for (; p_from != p_end; p_from++) {
        new (p_to) CUnkPointRow(*p_from);
        p_from->~CUnkPointRow();
        p_to++;
    }
    return p_to;
}

class CRaceMenuWindowTree {
public:
    CRaceMenuWindowTree(int p_unk0, int p_unk1, int p_unk2, CRaceMenuWindowTree* p_parent); // 0x0051bc00

    virtual void V00() {}

    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    CRaceMenuWindowTree* m_parent;              // 0x10
    DaviArray<CRaceMenuWindowTree*> m_children; // 0x14
};

// The growth is written here as the original has it in place.
template <>
inline int DaviArray<CRaceMenuWindowTree*>::NextCapacity(int p_needed) const
{
    int extra = p_needed - m_count;
    int capacity = m_count + (m_count > extra ? m_count : extra);
    if (capacity > 0x1fffffff) {
        capacity = 0x1fffffff;
    }
    return capacity;
}

class CUnkItemKeeper {
public:
    void Unk0x0051c3a0(int p_unk0, int p_unk1);

    int m_unk0x00[2];
    CRaceMenuWindowTree* m_last;                // 0x08
    DaviArray<CRaceMenuWindowTree*> m_items;    // 0x0c
};

// FUNCTION: KNIGHTRIDER 0x0051c3a0
void CUnkItemKeeper::Unk0x0051c3a0(int p_unk0, int p_unk1)
{
    CRaceMenuWindowTree* item = new CRaceMenuWindowTree(p_unk0, p_unk1, 0, 0);
    m_last = item;
    m_items.Add(item);
}

// A base without members, which this compiler still copies as one byte.
struct CUnkNoMembers {};

// A row of words that copies itself in memory of exactly its size.
struct CUnkWordRow : public DaviArray<int> {
    CUnkWordRow(const CUnkWordRow& p_other)
    {
        int count = p_other.m_count;
        if (count) {
            m_items = (int*) operator new(count * sizeof(int));
            m_capacity = count;
            CopyItems(p_other.m_items, p_other.m_items + p_other.m_count, m_items);
            m_count = p_other.m_count;
        }
    }
};

class CUnkNamedWords : public CUnkNoMembers {
public:
    CUnkNamedWords(const CUnkNamedWords& p_other);

    DaviString m_name;  // 0x00
    CUnkWordRow m_words; // 0x04
};

// FUNCTION: KNIGHTRIDER 0x00518240
CUnkNamedWords::CUnkNamedWords(const CUnkNamedWords& p_other)
    : CUnkNoMembers(p_other), m_name(p_other.m_name), m_words(p_other.m_words)
{
}

struct CUnkNamedValues : public CUnkNoMembers {
    DaviString m_name;     // 0x00
    CUnkValueRow m_values; // 0x04
};

// TEMPLATE: KNIGHTRIDER 0x00518a10
// DaviArray<CUnkNamedValues>::Clear

// SYNTHETIC: KNIGHTRIDER 0x00518ec0
// CUnkNamedValues::`scalar deleting destructor'

// TEMPLATE: KNIGHTRIDER 0x00518960
// DaviArray<CUnkNamedValues>::Reserve
template class DaviArray<CUnkNamedValues>;

// A region of a vehicle that morphs, 0x1c bytes: CUnkRecord0x005137a0, CUnkFullRecord, CUnkSortedEntry and CUnkLightSpot of
// other files are the same record (vehicle_morph_collecting.cpp adds to this row). Structs with this name in the files that
// are not about morphing, such as effect_updates.cpp and menu_named_entry.cpp, are something else.
struct CUnkNamedEntry : public CUnkNoMembers {
    int m_unk0x00;
    int m_unk0x04;
    DaviString m_name; // 0x08
    CUnkPoint m_point; // 0x0c
    int m_unk0x18;
};

// TEMPLATE: KNIGHTRIDER 0x005183b0
// DaviArray<CUnkNamedEntry>::Reserve
template class DaviArray<CUnkNamedEntry>;

// The destructor is in vehicle_link_destructor.cpp.
class CUnkVehicleLink {
public:
    CUnkVehicleLink(const CUnkVehicleLink& p_other) : m_target(p_other.m_target)
    {
        if (m_target) {
            m_target->m_refs++;
        }
    }
    ~CUnkVehicleLink();

    CUnkHolderCount* m_target; // 0x00
};

struct CUnkLinkEntry : public CUnkNoMembers {
    CUnkVehicleLink m_link; // 0x00
    int m_unk0x04;
};

// TEMPLATE: KNIGHTRIDER 0x00518310
// DaviArray<CUnkLinkEntry>::Reserve
template class DaviArray<CUnkLinkEntry>;

// An object that counts its own references, released by the function at 0x00403d90.
class CUnkOwnCounted {
public:
    void Unk0x00403d90(); // node_iterators.cpp

    char m_unk0x00[4];
    int m_refs; // 0x04
};

struct CUnkOwnedRef {
    CUnkOwnedRef(const CUnkOwnedRef& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->m_refs++;
        }
    }
    ~CUnkOwnedRef()
    {
        if (m_object) {
            m_object->Unk0x00403d90();
        }
    }

    CUnkOwnCounted* m_object; // 0x00
};

struct CUnkNumberAfterNothing {
    CUnkNoMembers m_none;
    int m_number;
};

// The copy is the function at 0x004fb390.
struct CUnkNamedValue0x004fb390 {
    CUnkNamedValue0x004fb390(const CUnkNamedValue0x004fb390& p_other);

    DaviString m_name; // 0x00
    int m_value;       // 0x04
};

struct CUnkOwnedPair {
    CUnkOwnedRef m_first;              // 0x00
    CUnkOwnedRef m_second;             // 0x04
    CUnkNumberAfterNothing m_unk0x08;  // 0x08
    CUnkNamedValue0x004fb390 m_unk0x10; // 0x10
};

// TEMPLATE: KNIGHTRIDER 0x004fb2c0
// DaviArray<CUnkOwnedPair>::Reserve
template class DaviArray<CUnkOwnedPair>;

struct CUnkFrame;

// The function is in movie_sequence.cpp.
class CUnkMovieSequence {
public:
    void Unk0x00432220(CUnkFrame* p_frame);
};

class CUnkSequenceSet {
public:
    void Unk0x00431ac0(CUnkFrame* p_frame);

    char m_unk0x00[0x34];
    DaviArray<CUnkAttachedPtr> m_items; // 0x34
};

// FUNCTION: KNIGHTRIDER 0x00431ac0
void CUnkSequenceSet::Unk0x00431ac0(CUnkFrame* p_frame)
{
    for (int i = 0; i < m_items.Count(); i++) {
        CUnkAttachedPtr item = m_items[i];
        reinterpret_cast<CUnkMovieSequence*>(item.m_object->m_holder)->Unk0x00432220(p_frame);
    }
}

#pragma auto_inline(off)
// An item adds itself to its parent.
// FUNCTION: KNIGHTRIDER 0x0051bc00
CRaceMenuWindowTree::CRaceMenuWindowTree(int p_unk0, int p_unk1, int p_unk2, CRaceMenuWindowTree* p_parent)
    : m_unk0x04(p_unk0), m_unk0x08(p_unk1), m_unk0x0c(p_unk2), m_parent(p_parent)
{
    if (m_parent) {
        m_parent->m_children.Add(this);
    }
}
#pragma auto_inline(on)
