// Linking the records of the fixed database: every property that refers to another record by its number gets a pointer
// to that record. The class names of the properties are the game's (from its RTTI), the others are ours.

#include <string.h>

#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"
#include "fixed_record.h"

extern DaviString g_unk0x00659648; // the type of a CFixedPropFK (static_names_split.cpp)
extern DaviString g_unk0x0065963c; // the type of a CFixedPropFKList (static_names_split.cpp)

// "Mission" is only the older name in our source: the record can be one of any table.
class CUnkMissionData : public CDaviRC {};

class CUnkMissionRef : public CDaviRCPtr<CUnkMissionData> {};

// The same object as the CUnkTableRefresher below: 0x0043ec50 calls 0x0043ee60 with its own this.
class CUnkMissionSource {
public:
    CUnkMissionRef Unk0x0043ee60(int p_first, int p_second); // leaf_methods_three.cpp: the record by table and number
};

// The getters that the program folded into one copy each (trivial_methods.cpp).
class CUnk0x0043fcc0 {
public:
    void* Unk0x0043fcc0(); // the row at 0x0c
};

class CUnk0x00530cd0 {
public:
    int Unk0x00530cd0(); // the number of a property
};

class CUnk0x004c9ac0 {
public:
    void* Unk0x004c9ac0(); // the name of the table that a CFixedPropFK refers to
};

class CUnk0x004caff0 {
public:
    void* Unk0x004caff0(); // the same of a CFixedPropFKList
};

class CUnk0x0048d0d0 {
public:
    void Unk0x0048d0d0(int p_unk); // trivial_methods.cpp: sets the pointer of a CFixedPropFK
};

// The rows of records and of properties.
template <class T>
struct CUnkLinkRow {
    T** m_items; // 0x00
    int m_count; // 0x04
};

class CUnkLinkedRecord {
public:
    CUnkLinkRow<CFixedProperty>* Properties()
    {
        return static_cast<CUnkLinkRow<CFixedProperty>*>(reinterpret_cast<CUnk0x0043fcc0*>(this)->Unk0x0043fcc0());
    }
};

class CUnkTableItem {
public:
    CUnkLinkRow<CUnkLinkedRecord>* Records()
    {
        return static_cast<CUnkLinkRow<CUnkLinkedRecord>*>(reinterpret_cast<CUnk0x0043fcc0*>(this)->Unk0x0043fcc0());
    }
};

class CUnkTableRefresher {
public:
    virtual int Value(CUnkTableItem* p_item);

    void Unk0x0043ec50();

    CUnkTableItem** m_items; // 0x04
    int m_count;             // 0x08
};

inline const DaviString& TypeOf(CFixedProperty* p_property)
{
    return *static_cast<const DaviString*>(p_property->Unk0x0043f070());
}

// FUNCTION: KNIGHTRIDER 0x0043ec50
void CUnkTableRefresher::Unk0x0043ec50()
{
    for (int i = 0; i < m_count; i++) {
        CUnkLinkRow<CUnkLinkedRecord>* records = m_items[i]->Records();
        for (int j = 0; j < records->m_count; j++) {
            CUnkLinkRow<CFixedProperty>* properties = records->m_items[j]->Properties();
            for (int k = 0; k < properties->m_count; k++) {
                if (!strcmp(TypeOf(properties->m_items[k]).Text(), g_unk0x00659648.Text())) {
                    CFixedProperty* property = properties->m_items[k];
                    reinterpret_cast<CUnk0x0048d0d0*>(property)->Unk0x0048d0d0(reinterpret_cast<int>(
                        reinterpret_cast<CUnkMissionSource*>(this)->Unk0x0043ee60(
                            reinterpret_cast<int>(reinterpret_cast<CUnk0x004c9ac0*>(property)->Unk0x004c9ac0()),
                            reinterpret_cast<CUnk0x00530cd0*>(property)->Unk0x00530cd0()).Get()));
                }
                else if (!strcmp(TypeOf(properties->m_items[k]).Text(), g_unk0x0065963c.Text())) {
                    CFixedPropFKList* list = static_cast<CFixedPropFKList*>(properties->m_items[k]);
                    for (int l = 0; l < static_cast<int>(list->Unk0x00556ea0()); l++) {
                        list->Unk0x0043f7f0(
                            reinterpret_cast<int>(reinterpret_cast<CUnkMissionSource*>(this)->Unk0x0043ee60(
                                reinterpret_cast<int>(reinterpret_cast<CUnk0x004caff0*>(list)->Unk0x004caff0()),
                                list->Unk0x0043f280(l)).Get()), l);
                    }
                }
            }
        }
    }
}
