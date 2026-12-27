// The class name CDaviRaceChunkVizMgr is the game's (from its RTTI). The other names are ours.

class ChunkVizRef {
public:
    virtual ~ChunkVizRef();

    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

private:
    int m_refs; // 0x04
};

class CDaviRaceChunkVizMgr {
public:
    void Unk0x004b0810(ChunkVizRef* p_ref);
    void Unk0x004b08d0(ChunkVizRef* p_ref, int p_unused);
};

// FUNCTION: KNIGHTRIDER 0x004b0810
void CDaviRaceChunkVizMgr::Unk0x004b0810(ChunkVizRef* p_ref)
{
    if (p_ref) {
        p_ref->Release();
    }
}

// FUNCTION: KNIGHTRIDER 0x004b08d0
void CDaviRaceChunkVizMgr::Unk0x004b08d0(ChunkVizRef* p_ref, int p_unused)
{
    if (p_ref) {
        p_ref->Release();
    }
}
