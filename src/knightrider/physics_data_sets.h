#ifndef PHYSICS_DATA_SETS_H
#define PHYSICS_DATA_SETS_H

// The values from which the physics makes the vehicles: a set for each kind of vehicle, with a table and a template for
// each of its upgrades. CPhysicalVehicleTemplate is the game's name (from its RTTI), the other names are ours.

#include "davi_array.h"
#include "davi_string.h"

#include <stdio.h>

class CDaviIniFile;
class CDaviSettingList;
class CPhysicalVehicleTemplate;
class CUnkValueTable;

extern const bool g_unk0x0065ad65;

// The log of a set. level_node_and_log_methods.cpp has the functions that are not in place.
class CUnkLogFile {
public:
    void Unk0x004c5140(); // closes it
    void Unk0x004c5160(); // opens it
    void Unk0x004c51a0(const DaviString& p_line);

    void SetPath(const DaviString& p_path)
    {
        if (g_unk0x0065ad65 && p_path != m_path) {
            if (m_file) {
                fclose(m_file);
                m_file = 0;
            }
            m_path = p_path;
            m_file = 0;
            m_enabled = true;
            m_unk0x08 = 0;
        }
    }
    void Write(const DaviString& p_line)
    {
        if (g_unk0x0065ad65) {
            if (!m_file) {
                Unk0x004c5160();
            }
            if (m_file) {
                fprintf(m_file, "%s\n", p_line.Text());
                if (m_unk0x08 > 10) {
                    Unk0x004c5140();
                    m_unk0x08 = 0;
                }
            }
        }
    }

    DaviString m_path; // 0x00
    FILE* m_file;      // 0x04
    int m_unk0x08;
    bool m_enabled; // 0x0c
};

// A row of pointers that grows in place.
template <class T>
struct CUnkSetRow {
    CUnkSetRow() : m_items(0), m_count(0), m_capacity(0) {}

    void Append(const T& p_item)
    {
        int extra = 1;
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            T* items = static_cast<T*>(operator new(capacity * sizeof(T)));
            CopyItems(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) T(p_item);
        m_count++;
    }

    // Found by trying: written out here, the store of the old pointer at 0x004c4768 is missing.
    void Clear() { reinterpret_cast<DaviArray<T>*>(this)->Clear(true); }

    T* m_items;     // 0x00
    int m_count;    // 0x04
    int m_capacity; // 0x08
};

// The values of one kind of vehicle. LIKELY the game's CPhysicsDataSet: 0x004c26a0 logs under that name.
class CUnkPhysicsSet {
public:
    bool Unk0x004c26a0(const DaviString& p_name, CDaviIniFile* p_file);
    CUnkValueTable* Unk0x004c29c0(const DaviString& p_path);                 // physics_data_sets_reading.cpp: reads one table
    bool Unk0x004c3480(CUnkValueTable* p_table, CDaviSettingList* p_settings, const DaviString& p_group,
                       const DaviString& p_key); // physics_element_loading.cpp: adds one value to a table
    bool Unk0x004c38e0(int p_upgrade, CPhysicalVehicleTemplate* p_template); // vehicle_template_reading.cpp

    bool IsValid(int p_index) const { return p_index >= 0 && p_index <= m_tables.m_count; }

    bool m_unk0x00;
    CUnkSetRow<CUnkValueTable*> m_tables; // 0x04
    char m_unk0x10[0x100 - 0x10];
    CUnkSetRow<CPhysicalVehicleTemplate*> m_templates; // 0x100
    int m_upgrades;                                    // 0x10c
    int m_unk0x110;
    DaviString m_name; // 0x114
    CUnkLogFile m_log; // 0x118
};

// All sets, read when the first one is asked for. physical_vehicle_wheels.cpp has a declaration of its own.
class CUnkPhysicsSets {
public:
    // What 0x004c48a0 does, written out: 0x004c0ab0 has it in place here, and only 0x004c05f0 calls it.
    CUnkPhysicsSets() : m_unk0x00(false), m_done(false)
    {
        Unk0x004c48b0();
        m_done = true;
    }

    static CUnkPhysicsSets* Get();

    void Unk0x004c48a0(); // level_node_and_log_methods.cpp: reads the sets and sets m_done
    bool Unk0x004c48b0(); // physics_data_sets_reading.cpp: reads the sets

    int Find(const DaviString& p_name) const
    {
        for (int i = 0; i < m_sets.m_count; i++) {
            DaviString name = m_sets.m_items[i]->m_name;
            if (p_name == name) {
                return i;
            }
        }
        return -1;
    }

    void Add(CUnkPhysicsSet* const& p_set);                                            // physics_data_sets_reading.cpp
    CPhysicalVehicleTemplate* Template(const DaviString& p_name, int p_upgrade) const; // physical_vehicle_making.cpp

    bool m_unk0x00;                     // 0x00
    CUnkSetRow<CUnkPhysicsSet*> m_sets; // 0x04
    int m_unk0x10;                      // 0x10
    bool m_done;                        // 0x14
};

extern CUnkPhysicsSets* g_unk0x0065ad60; // both are in physical_vehicle_wheels.cpp
extern bool g_unk0x0065ad64;

inline CUnkPhysicsSets* CUnkPhysicsSets::Get()
{
    if (!g_unk0x0065ad60) {
        g_unk0x0065ad60 = new CUnkPhysicsSets;
        g_unk0x0065ad64 = true;
    }
    return g_unk0x0065ad60;
}

#endif
