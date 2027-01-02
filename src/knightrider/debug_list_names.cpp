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

struct CUnkNumberedItem {
    CDebugMenuItem* Item() const { return m_item; }
    int Number() const { return m_number; }

    CDebugMenuItem* m_item; // 0x00
    int m_number;           // 0x04
};

class CUnkNameLists {
public:
    void Unk0x00417be0(int p_unused);

    char m_unk0x00[0x11c];
    CUnkNumberedItem m_firstItem; // 0x11c
    char m_unk0x124[0x13c - 0x124];
    CUnkNumberedItem m_secondItem; // 0x13c
};

// FUNCTION: KNIGHTRIDER 0x00417be0
void CUnkNameLists::Unk0x00417be0(int p_unused)
{
    CUnkNamedObjects* objects = reinterpret_cast<CUnkNamedObjects*>(this);
    CDebugMenuItemToggleList* list = dynamic_cast<CDebugMenuItemToggleList*>(m_firstItem.Item());
    list->Unk0x00421240(objects->Unk0x00417e20(m_firstItem.m_number));
    list = dynamic_cast<CDebugMenuItemToggleList*>(m_secondItem.Item());
    list->Unk0x00421240(objects->Unk0x00418000(m_secondItem.m_number));
}
