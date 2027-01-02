// The insert of two rows: names and counted parts. The names of the classes are ours.

#include "davi_array_insert.h"
#include "davi_string.h"

// FUNCTION: KNIGHTRIDER 0x004e1360
template <>
void DaviArray<DaviString>::Insert(DaviString* p_where, int p_count, const DaviString& p_item)
{
    static_cast<CUnkInsertRow<DaviString>*>(this)->InsertHere(p_where, p_count, p_item);
}

// The counted pointer of target_settings.cpp, with its copy in place.
struct CUnkPartCount {
    int m_unk0x00;
    int m_refs; // 0x04
};

class CUnkHullPartPtr {
public:
    CUnkHullPartPtr(const CUnkHullPartPtr& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->m_refs++;
        }
    }
    ~CUnkHullPartPtr();
    void operator=(const CUnkHullPartPtr& p_other);

    CUnkPartCount* m_object;
};

// FUNCTION: KNIGHTRIDER 0x004907d0
template <>
void DaviArray<CUnkHullPartPtr>::Insert(CUnkHullPartPtr* p_where, int p_count, const CUnkHullPartPtr& p_item)
{
    static_cast<CUnkInsertRow<CUnkHullPartPtr>*>(this)->InsertHere(p_where, p_count, p_item);
}
