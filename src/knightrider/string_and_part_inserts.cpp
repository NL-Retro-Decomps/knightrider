// The insert of two rows: names and counted parts. The names of the classes are ours.

#include "davi_array.h"
#include "davi_string.h"

// TEMPLATE: KNIGHTRIDER 0x004e1360
// DaviArray<DaviString>::Insert
void (DaviArray<DaviString>::*g_insertNames)(DaviString*, int, const DaviString&) = &DaviArray<DaviString>::Insert;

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

// TEMPLATE: KNIGHTRIDER 0x004907d0
// DaviArray<CUnkHullPartPtr>::Insert
typedef DaviArray<CUnkHullPartPtr> CUnkHullParts;
void (CUnkHullParts::*g_insertParts)(CUnkHullPartPtr*, int, const CUnkHullPartPtr&) = &CUnkHullParts::Insert;
