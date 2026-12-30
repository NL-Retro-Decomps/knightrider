// Making the campaigns anew. CCampaigns is the game's name (from its RTTI); the other names are ours.

#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"

class CFixedProperty : public CDaviRC {};

// The one destructor that all these counted pointers share (ini_file_system.cpp).
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr();

    CFixedProperty* m_object; // 0x00
};

class CCampaign : public CDaviRC {
public:
    CCampaign(void* p_unk); // counted_deleting_destructors.cpp

    char m_unk0x08[0x34 - 0x08];
};

CDaviRCPtr<CDaviRC>* Unk0x004c9460(
    CDaviRCPtr<CDaviRC>* p_first,
    CDaviRCPtr<CDaviRC>* p_last,
    CDaviRCPtr<CDaviRC>* p_to); // leaf_methods_twelve.cpp

// As DaviArray, with everything put in place.
struct CUnkCampaignRow {
    void Empty()
    {
        CDaviRCPtr<CFixedProperty>* end = reinterpret_cast<CDaviRCPtr<CFixedProperty>*>(m_items) + m_count;
        for (CDaviRCPtr<CFixedProperty>* item = reinterpret_cast<CDaviRCPtr<CFixedProperty>*>(m_items); item != end;
             item++) {
            item->~CDaviRCPtr<CFixedProperty>();
        }
        m_count = 0;
    }

    void Add(const CDaviRCPtr<CCampaign>& p_campaign)
    {
        if (m_count + 1 > m_capacity) {
            int extra = 1;
            int capacity = m_count + (m_count > extra ? m_count : extra);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CDaviRCPtr<CDaviRC>* items = (CDaviRCPtr<CDaviRC>*) operator new(capacity * 4);
            Unk0x004c9460(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count) CDaviRCPtr<CCampaign>(p_campaign);
        m_count++;
    }

    CDaviRCPtr<CDaviRC>* m_items; // 0x00
    int m_count;                  // 0x04
    int m_capacity;               // 0x08
};

class CCampaigns {
public:
    void Unk0x00530cf0(void* p_unk);

    char m_unk0x00[8];
    CUnkCampaignRow m_campaigns; // 0x08
    int m_current;               // 0x14
};

// FUNCTION: KNIGHTRIDER 0x00530cf0
void CCampaigns::Unk0x00530cf0(void* p_unk)
{
    m_campaigns.Empty();
    for (int i = 0; i < 8; i++) {
        m_campaigns.Add(new CCampaign(p_unk));
    }
    m_current = 0;
}
