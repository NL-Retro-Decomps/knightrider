// Handing a counted pointer on to a virtual method. The names are ours.

#include "davi_rc_ptr.h"

class CDaviGameState {
public:
    virtual ~CDaviGameState();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
};

class CUnkStateMaker {
public:
    virtual void* Unk0x00(CDaviRCPtr<CDaviGameState> p_state, int p_first, int p_second, int p_third);

    void* Unk0x004bded0(CDaviRCPtr<CDaviGameState> p_state, int p_first, int p_second, int p_third);
};

// FUNCTION: KNIGHTRIDER 0x004bded0
void* CUnkStateMaker::Unk0x004bded0(CDaviRCPtr<CDaviGameState> p_state, int p_first, int p_second, int p_third)
{
    return Unk0x00(p_state, p_first, p_second, p_third);
}
