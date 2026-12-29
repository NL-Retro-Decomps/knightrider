// Putting the current names into two lists of the debug menu. The names are ours, except the class names.

#include "davi_string.h"

class CDebugMenuItem {
public:
    virtual ~CDebugMenuItem();
};

class CDebugMenuItemToggleList : public CDebugMenuItem {
public:
    void Unk0x00421240(const DaviString& p_name); // leaf_methods_settings.cpp
};

class CUnkNamedObjects {
public:
    DaviString Unk0x00417e20(int p_number) const; // named_object_lookups.cpp
    DaviString Unk0x00418000(int p_number) const; // named_object_lookups.cpp
};

class CUnkNameLists {
public:
    void Unk0x00417be0(int p_unused);
    int First() const { return m_first; }
    int Second() const { return m_second; }

    char m_unk0x00[0x11c];
    CDebugMenuItem* m_firstItem; // 0x11c
    int m_first;                 // 0x120
    char m_unk0x124[0x13c - 0x124];
    CDebugMenuItem* m_secondItem; // 0x13c
    int m_second;                 // 0x140
};

// Does not match yet: the original loads the number before the address of the text.
// FUNCTION: KNIGHTRIDER 0x00417be0
void CUnkNameLists::Unk0x00417be0(int p_unused)
{
    CUnkNamedObjects* objects = reinterpret_cast<CUnkNamedObjects*>(this);
    CDebugMenuItemToggleList* list = dynamic_cast<CDebugMenuItemToggleList*>(m_firstItem);
    list->Unk0x00421240(objects->Unk0x00417e20(First()));
    list = dynamic_cast<CDebugMenuItemToggleList*>(m_secondItem);
    list->Unk0x00421240(objects->Unk0x00418000(Second()));
}
