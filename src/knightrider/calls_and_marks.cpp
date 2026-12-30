// Running the stored method calls, stepping a shown entry and marking the rows in view. The names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CUnkCalledTarget {};

typedef void (CUnkCalledTarget::*CUnkTargetMethod)(int);

class CUnkMethodCall : public CDaviRC {
public:
    void Unk0x0049dca0(int p_value); // animation_ref_forwards.cpp

    void Invoke(int p_value)
    {
        if (m_object && m_method) {
            (reinterpret_cast<CUnkCalledTarget*>(m_object + m_offset)->*m_method)(p_value);
        }
    }

    // A release that keeps the deleting a call.
    void Drop()
    {
        if (--m_refs == 0) {
            void (CDaviRC::*deleteThis)() = &CDaviRC::DeleteThis;
            (this->*deleteThis)();
        }
    }

    CUnkTargetMethod m_method; // 0x08
    int m_offset;              // 0x0c
    char* m_object;            // 0x10
};

// A held call that releases through the function itself, so that the call stays a call.
class CUnkHeldCall {
public:
    CUnkHeldCall(const CDaviRCPtr<CUnkMethodCall>& p_call) : m_object(p_call.Get())
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkHeldCall()
    {
        if (m_object) {
            void (CDaviRC::*release)() = &CDaviRC::Release;
            (m_object->*release)();
        }
    }

    CUnkMethodCall* m_object; // 0x00
};

class CUnkDroppedCall {
public:
    CUnkDroppedCall(const CDaviRCPtr<CUnkMethodCall>& p_call) : m_object(p_call.Get())
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkDroppedCall()
    {
        if (m_object) {
            m_object->Drop();
        }
    }

    CUnkMethodCall* m_object; // 0x00
};

class CUnkCallLists {
public:
    void Unk0x004a18c0();
    void Unk0x004a19b0();

    char m_unk0x00[0x08];
    int m_value; // 0x08
    char m_unk0x0c[0x14 - 0x0c];
    DaviArray<CDaviRCPtr<CUnkMethodCall> > m_always; // 0x14
    DaviArray<CDaviRCPtr<CUnkMethodCall> > m_alwaysToo; // 0x20
    bool m_wasOn; // 0x2c
    bool m_on;    // 0x2d
    DaviArray<CDaviRCPtr<CUnkMethodCall> > m_whenOn;  // 0x30
    DaviArray<CDaviRCPtr<CUnkMethodCall> > m_whenOff;    // 0x3c
    DaviArray<CDaviRCPtr<CUnkMethodCall> > m_whenOffToo; // 0x48
    DaviArray<CDaviRCPtr<CUnkMethodCall> > m_whenOnToo;  // 0x54
};

// FUNCTION: KNIGHTRIDER 0x004a18c0
void CUnkCallLists::Unk0x004a18c0()
{
    if (m_on) {
        int value = m_value;
        for (int i = 0; i < m_whenOn.Count(); i++) {
            CUnkHeldCall call = m_whenOn[i];
            if (call.m_object) {
                call.m_object->Invoke(value);
            }
        }
    }
    else {
        int value = m_value;
        for (int i = 0; i < m_whenOff.Count(); i++) {
            CUnkDroppedCall call = m_whenOff[i];
            if (call.m_object) {
                call.m_object->Invoke(value);
            }
        }
    }
    int value = m_value;
    for (int i = 0; i < m_always.Count(); i++) {
        CUnkHeldCall call = m_always[i];
        if (call.m_object) {
            call.m_object->Unk0x0049dca0(value);
        }
    }
    m_wasOn = m_on;
}

// The same over the other three lists.
// Does not match yet: the original holds the entry of the last list on the stack and releases it by a call.
// FUNCTION: KNIGHTRIDER 0x004a19b0
void CUnkCallLists::Unk0x004a19b0()
{
    if (m_on) {
        int value = m_value;
        for (int i = 0; i < m_whenOnToo.Count(); i++) {
            CUnkHeldCall call = m_whenOnToo[i];
            if (call.m_object) {
                call.m_object->Invoke(value);
            }
        }
    }
    else {
        int value = m_value;
        for (int i = 0; i < m_whenOffToo.Count(); i++) {
            CUnkDroppedCall call = m_whenOffToo[i];
            if (call.m_object) {
                call.m_object->Invoke(value);
            }
        }
    }
    int value = m_value;
    for (int i = 0; i < m_alwaysToo.Count(); i++) {
        CDaviRCPtr<CUnkMethodCall> call = m_alwaysToo[i];
        if (call.Get()) {
            call->Invoke(value);
        }
    }
}

class CUnkListedMark : public CDaviRC {
public:
    char m_unk0x08[0x69 - 0x08];
    bool m_inView; // 0x69
    char m_unk0x6a[0x6c - 0x6a];
    int m_id; // 0x6c
};

class CUnkViewList {
public:
    void Unk0x0048c2e0();

    CDaviRCPtr<CUnkListedMark> Find(int p_id)
    {
        CDaviRCPtr<CUnkListedMark> found;
        int count = m_entries.Count();
        for (int i = 0; i < count; i++) {
            CDaviRCPtr<CUnkListedMark>& entry = m_entries[i];
            if (entry->m_id == p_id) {
                found = entry;
            }
        }
        return found;
    }

    char m_unk0x00[0x0c];
    DaviArray<CDaviRCPtr<CUnkListedMark> > m_entries; // 0x0c
    char m_unk0x18[0x84 - 0x18];
    int m_shown; // 0x84
    char m_unk0x88[0x9c - 0x88];
    DaviArray<int> m_order; // 0x9c
    int m_first;            // 0xa8
};

// Marks every entry that is in view.
// Does not match yet: the original keeps the object and the counters in other registers.
// FUNCTION: KNIGHTRIDER 0x0048c2e0
void CUnkViewList::Unk0x0048c2e0()
{
    int count = m_order.Count();
    for (int i = 0; i < count; i++) {
        bool inView = i >= m_first && i < m_shown + m_first;
        CDaviRCPtr<CUnkListedMark> entry = Find(m_order[i]);
        entry->m_inView = inView;
    }
}

class CUnkCounted : public CDaviRC {};

// A counted pointer as the cursor gives it.
class CUnkCountedRef {
public:
    CUnkCountedRef(const CUnkCountedRef& p_other) : m_object(p_other.m_object)
    {
        if (m_object) {
            m_object->AddRef();
        }
    }
    ~CUnkCountedRef()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CUnkCounted* m_object; // 0x00
};

class CUnkCursor {
public:
    CUnkCountedRef Unk0x00420c00(); // small_tables.cpp
};

class CUnkShownPage : public CDaviRC {
public:
    CDaviRCPtr<CUnkShownPage> Next() const { return m_next; }

    char m_unk0x08[0x94 - 0x08];
    CDaviRCPtr<CUnkShownPage> m_next; // 0x94
};

class CUnkPageStepper {
public:
    void Unk0x00421cd0(int p_step);

    char m_unk0x00[0x2c];
    CDaviRCPtr<CUnkShownPage> m_page; // 0x2c
};

// Does not match yet: the original calls the deleting in some of the releases only.
// FUNCTION: KNIGHTRIDER 0x00421cd0
void CUnkPageStepper::Unk0x00421cd0(int p_step)
{
    CUnkCountedRef chosen = reinterpret_cast<CUnkCursor*>(m_page.Get())->Unk0x00420c00();
    switch (p_step) {
    case 1:
        m_page = reinterpret_cast<CUnkShownPage*>(chosen.m_object);
        break;
    case 2: {
        CUnkShownPage* page = m_page.Get();
        if (page->m_next.Get()) {
            CDaviRCPtr<CUnkShownPage> next;
            next = page->Next();
            m_page = next;
        }
        break;
    }
    }
}
