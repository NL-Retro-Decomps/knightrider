// The models that were loaded before: each is kept under its path, and who asks for it gets a copy. The names are ours.

#include "davi_array.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#include <string.h>

// Counted like a CDaviRC, but the release leaves the count alone before the delete.
class CUnkFreedItem {
public:
    virtual ~CUnkFreedItem();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkLoadSource;
CDaviRCPtr<CUnkFreedItem> Unk0x00489070(const DaviString& p_path);     // group_loads.cpp: loads a model
CDaviRCPtr<CUnkFreedItem> Unk0x0048e8b0(CUnkLoadSource* p_source);     // group_loads.cpp: a copy of it

// The pointer that the next one takes.
struct CUnkShapePointer {
    CUnkShapePointer(const CDaviRCPtr<CUnkFreedItem>& p_model) : m_object(p_model.Get())
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkShapePointer();

    CUnkFreedItem* m_object;
};

int Unk0x00489d50(CUnkShapePointer p_node, int p_kind, bool p_unk); // scene_effect_changing.cpp

// The CUnkThreeNames of record_copies.cpp.
struct CUnkThreeNames {
    DaviString m_path;                 // 0x00
    DaviString m_second;               // 0x04
    DaviString m_third;                // 0x08
    CDaviRCPtr<CUnkFreedItem> m_model; // 0x0c
};

class CUnkThreeNamesRows : public DaviArray<CUnkThreeNames> {
public:
    void Unk0x00490070(const CUnkThreeNames& p_item); // record_copies.cpp: adds it
};


static __forceinline bool SameText(const DaviString& p_first, const DaviString& p_second)
{
    const char* second = p_second.Text();
    return _strcmpi(p_first.Text(), second) == 0;
}

class CUnkModelLoader {
public:
    CDaviRCPtr<CUnkFreedItem> Unk0x004896a0(const DaviString& p_path, bool p_drop);

    int Find(const DaviString& p_path, const DaviString& p_second = "", const DaviString& p_third = "") const
    {
        for (int i = 0; i < m_models.Count(); i++) {
            if (SameText(m_models[i].m_path, p_path) && SameText(m_models[i].m_second, p_second) &&
                SameText(m_models[i].m_third, p_third)) {
                return i;
            }
        }
        return -1;
    }

    char m_unk0x00[0x15];
    bool m_direct; // 0x15: load it again each time
    char m_unk0x16[2];
    CUnkThreeNamesRows m_models; // 0x18
};

// FUNCTION: KNIGHTRIDER 0x004896a0
CDaviRCPtr<CUnkFreedItem> CUnkModelLoader::Unk0x004896a0(const DaviString& p_path, bool p_drop)
{
    if (m_direct) {
        return Unk0x00489070(p_path);
    }
    int index = Find(p_path);
    if (index == -1) {
        CDaviRCPtr<CUnkFreedItem> model = Unk0x00489070(p_path);
        if (!model.Get()) {
            return 0;
        }
        if (p_drop) {
            Unk0x00489d50(model, 6, true);
        }
        CUnkThreeNames kept;
        kept.m_path = p_path;
        kept.m_model = model;
        m_models.Unk0x00490070(kept);
        index = m_models.Count() - 1;
    }
    return Unk0x0048e8b0(reinterpret_cast<CUnkLoadSource*>(m_models[index].m_model.Get()));
}
