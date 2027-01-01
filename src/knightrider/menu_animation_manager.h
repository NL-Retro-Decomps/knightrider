#ifndef MENU_ANIMATION_MANAGER_H
#define MENU_ANIMATION_MANAGER_H

// Adding a reference to the animations of a menu control: by a call, and with that work put in place. Files that need
// the whole DaviArray include davi_array.h first. The names beginning with CDavi, and DaviArray, are the game's (from
// its RTTI and the names of its templates); members, functions and the other names are ours.

#include "menu_edit_controls.h"

class CDaviIniFile;

template <class T>
class DaviArray;

// The linker kept this copy for all rows of pointers.
template <>
class DaviArray<CDaviIniFile*> {
public:
    void Add(CDaviIniFile* const& p_item); // row_appends.cpp

    CDaviIniFile** m_items; // 0x00
    int m_count;            // 0x04
    int m_capacity;         // 0x08
};

struct CUnkOwnedEntry;

class CUnkRowOwner {
public:
    void Unk0x00490d00(CUnkOwnedEntry* p_entry); // row_appends.cpp: adds a reference to the animations
};

// Its table is 0x00610fb4. Only what is used here.
class CDaviMenuAnimationManager : public CDaviMenuObject {
public:
    void Add(CDaviMenuAnimationRef* p_ref)
    {
        reinterpret_cast<CUnkRowOwner*>(this)->Unk0x00490d00(reinterpret_cast<CUnkOwnedEntry*>(p_ref));
    }
    // The same, put in place where the original does so.
    void AddHere(CDaviMenuAnimationRef* p_ref)
    {
        if (p_ref) {
            p_ref->m_animation = this;
            m_refs.Add(reinterpret_cast<CDaviIniFile* const&>(p_ref));
        }
    }

    char m_unk0x08[0x1c - 0x08];
    DaviArray<CDaviIniFile*> m_refs; // 0x1c
};

#endif
