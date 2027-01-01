// Adds a type of sound to the list of sound_types_reading.cpp. All names are ours.

#include <new.h>
#include "davi_string.h"

class CUnkTwoTexts;

class CLeaf0x004d4460 {
public:
    void Unk0x004d4460(); // leaf_getters_50d.cpp: releases the texts
};

struct CUnkTextRecord {
    CUnkTextRecord(const CUnkTextRecord& p_other); // leaf_methods_three.cpp
    ~CUnkTextRecord() { reinterpret_cast<CLeaf0x004d4460*>(this)->Unk0x004d4460(); }

    int m_unk0x00[12];
};

struct CUnkRecordKind {
    CUnkRecordKind(const CUnkRecordKind& p_other) : m_value(p_other.m_value) { m_value = p_other.m_value; }

    char m_value;
};

struct CUnkPlacedRecord {
    CUnkPlacedRecord(const CUnkPlacedRecord& p_other) : m_kind(p_other.m_kind), m_name(p_other.m_name),
        m_unk0x08(p_other.m_unk0x08), m_unk0x0c(p_other.m_unk0x0c), m_unk0x10(p_other.m_unk0x10),
            m_unk0x14(p_other.m_unk0x14), m_unk0x18(p_other.m_unk0x18), m_unk0x1c(p_other.m_unk0x1c),
                m_unk0x20(p_other.m_unk0x20), m_unk0x24(p_other.m_unk0x24), m_unk0x28(p_other.m_unk0x28),
                    m_unk0x2c(p_other.m_unk0x2c)
    {
    }

    CUnkRecordKind m_kind;
    DaviString m_name;
    int m_unk0x08;
    int m_unk0x0c;
    int m_unk0x10;
    int m_unk0x14;
    int m_unk0x18;
    DaviString m_unk0x1c;
    DaviString m_unk0x20;
    int m_unk0x24;
    int m_unk0x28;
    int m_unk0x2c;
};

struct CUnkTextRecords {
    void Add(const CUnkPlacedRecord& p_item)
    {
        int extra = 1;
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > (int) (0x7fffffff / sizeof(CUnkTextRecord))) {
                capacity = 0x7fffffff / sizeof(CUnkTextRecord);
            }
            CUnkTextRecord* items = (CUnkTextRecord*) operator new(capacity * sizeof(CUnkTextRecord));
            CUnkTextRecord* target = items;
            CUnkTextRecord* end = m_items + m_count;
            for (CUnkTextRecord* source = m_items; source != end; source++, target++) {
                new (target) CUnkTextRecord(*source);
                source->~CUnkTextRecord();
            }
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CUnkPlacedRecord(p_item);
        m_count++;
    }

    CUnkTextRecord* m_items;
    int m_count;
    int m_capacity;
};

class CUnk0x004d4790 {
public:
    void Unk0x004d44e0(const CUnkTwoTexts& p_type);

    CUnkTextRecords m_types;
};

// FUNCTION: KNIGHTRIDER 0x004d44e0
void CUnk0x004d4790::Unk0x004d44e0(const CUnkTwoTexts& p_type)
{
    m_types.Add(reinterpret_cast<const CUnkPlacedRecord&>(p_type));
}
