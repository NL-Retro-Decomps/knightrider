// CGOPopUpMarker: the game's name (data/classes.tsv). All other names here are ours.
// The classes hold only what the function in this file needs; the padding lands the members at their offsets.

class CUnkPopUpMarkerList; // popup_marker_targets.cpp: the objects that 0x004256b0 goes through

class CUnkPopUpMarkerEvent { // name guessed: the argument of VUnk0x3c
public:
    void* m_unk0x00;
    void* m_unk0x04;
    void* m_unk0x08;
    CUnkPopUpMarkerList* m_unk0x0c; // name guessed
};

class CGOPopUpMarker {
public:
    char m_unk0x00[0xc4];
    char m_unk0xc4; // name guessed: a flag VUnk0x3c clears

    void VUnk0x3c(CUnkPopUpMarkerEvent* p_unk); // name guessed: vtable 0x0060f218 slot 15
    void Unk0x4256b0(CUnkPopUpMarkerList* p_unk); // popup_marker_targets.cpp
};

// FUNCTION: KNIGHTRIDER 0x00425900
void CGOPopUpMarker::VUnk0x3c(CUnkPopUpMarkerEvent* p_unk)
{
    m_unk0xc4 = 0;
    Unk0x4256b0(p_unk->m_unk0x0c);
}
