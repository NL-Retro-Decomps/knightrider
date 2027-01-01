// The high scores begin again with those of (LIKELY) the game's fixed database, see fixed_record.h. CHighscores,
// CGameScore, CTrackScore, CScore and CFixedProperty are the game's names (from its RTTI); the other names are ours.

#define DAVI_RC_CALLS_RELEASE
#include "davi_array.h"
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

// Not an ini file: the original calls 0x004db2f0, which gives the member at 0x14. The linker folded that getter with
// CDaviIniFile::SectionCount, so it has that name here (as in main_state_videos.cpp).
class CDaviIniFile {
public:
    int SectionCount() const; // ini_file.cpp
};

class CFixedPropIntList {
public:
    unsigned int Unk0x00556ea0(); // fixed_property.cpp: the number of items
};

class CUnk0x0043fcc0 {
public:
    void* Unk0x0043fcc0(); // trivial_methods.cpp: the text of a property
};

class CUnk0x00530cd0 {
public:
    int Unk0x00530cd0(); // trivial_methods.cpp: the number of a property
};

class CFixedPropFKList {
public:
    int Unk0x0043f7e0(int p_index); // fixed_property.cpp

    int Count() { return reinterpret_cast<CFixedPropIntList*>(this)->Unk0x00556ea0(); }
};

// LIKELY records of the database (CFixedRecord, which is 0x18 bytes, so that their own properties begin at 0x18). The
// types of the properties follow from the getters that 0x00531c20 calls for them; the names of the rows are guessed.
struct CUnkScoreRow {
    char m_unk0x00[0x18];
    CUnk0x0043fcc0* m_name;  // 0x18
    CUnk0x00530cd0* m_value; // 0x1c

    const DaviString& Name() const { return *static_cast<DaviString*>(m_name->Unk0x0043fcc0()); }
};

struct CUnkGameScoreRow {
    char m_unk0x00[0x18];
    CFixedPropFKList* m_scores; // 0x18

    CUnkScoreRow* Score(int p_index) { return reinterpret_cast<CUnkScoreRow*>(m_scores->Unk0x0043f7e0(p_index)); }
};

struct CUnkTrackScoreRow {
    char m_unk0x00[0x18];
    CUnk0x00530cd0* m_key;      // 0x18: LIKELY the number of the track, as the scores are those of a CTrackScore
    CFixedPropFKList* m_scores; // 0x1c

    CUnkScoreRow* Score(int p_index) { return reinterpret_cast<CUnkScoreRow*>(m_scores->Unk0x0043f7e0(p_index)); }
};

// What has all high scores. Not a property but LIKELY a record too: its members at 0x18 and 0x1c are properties.
// CFixedProperty stands in for it, as in form_player_list.cpp, whose 0x0043fc60 gives it.
class CFixedProperty : public CDaviRC {
public:
    char m_unk0x08[0x18 - 0x08];
    CDaviIniFile* m_game;       // 0x18
    CFixedPropFKList* m_tracks; // 0x1c

    CUnkGameScoreRow* Game() const { return reinterpret_cast<CUnkGameScoreRow*>(m_game->SectionCount()); }
    CUnkTrackScoreRow* Track(int p_index) const
    {
        return reinterpret_cast<CUnkTrackScoreRow*>(m_tracks->Unk0x0043f7e0(p_index));
    }
};

// The destructor of this pointer is a call in one place, and in place in two others.
template <>
class CDaviRCPtr<CFixedProperty> {
public:
    ~CDaviRCPtr(); // 0x0043b940: ini_file_system.cpp

    CFixedProperty* Get() const { return m_object; }

    CFixedProperty* m_object; // 0x00
};

class CUnkPropertyRef1 : public CDaviRCPtr<CFixedProperty> {};

class CUnkPropertyReleased {
public:
    CUnkPropertyReleased(const CUnkPropertyReleased& p_other);
    ~CUnkPropertyReleased()
    {
        if (m_object) {
            m_object->Release();
        }
    }

    CFixedProperty* Get() const { return m_object; }

    CFixedProperty* m_object; // 0x00
};

class CUnk0x0043fc60;
// The same function: only the release of the copy that it gives back differs (as in main_state_videos.cpp).
typedef CUnkPropertyReleased (CUnk0x0043fc60::*CUnkPropertyGetter)(int p_index);

class CUnk0x0043fc60 {
public:
    CUnkPropertyRef1 Unk0x0043fc60(int p_index); // form_player_list.cpp

    // These two exist only for the match: the original releases the copy with a call of 0x0043b940 in one place, and in
    // place in the two others.
    CFixedProperty* Property(int p_index) { return Unk0x0043fc60(p_index).Get(); }
    CFixedProperty* PropertyReleased(int p_index)
    {
        return (this->*reinterpret_cast<CUnkPropertyGetter>(&CUnk0x0043fc60::Unk0x0043fc60))(p_index).Get();
    }
};

class CUnk0x00531710 {
public:
    void Unk0x00531710(const DaviString& p_value); // visitors.cpp: writes the text at 0x08
};

class CUnkFormSetting {
public:
    void Unk0x00531740(const int* p_value); // window_button_handlers.cpp: writes the number at 0x0c
};

class CScore : public CDaviRC {
public:
    CScore(); // twin_copies.cpp

    DaviString m_name; // 0x08
    int m_value;       // 0x0c
};

class CUnkRows0x00531840 {
public:
    void Unk0x00531840(); // row_clearers.cpp
};

class CUnkScoreTable {
public:
    void Unk0x00531890(const CScore& p_score); // score_adding.cpp
};

class CUnk0x00530990 {
public:
    void Unk0x00530990(const int& p_value); // small_methods.cpp: writes the number at 0x20
};

class CGameScore : public CDaviRC {
public:
    CGameScore(); // presence_wheel_and_score_constructors.cpp

    void Empty() { reinterpret_cast<CUnkRows0x00531840*>(this)->Unk0x00531840(); }

    char m_unk0x08[0x20 - 0x08];
};

class CTrackScore : public CGameScore {
public:
    CTrackScore(); // sibling_shapes.cpp

    // In place here, while the original calls CDaviRC::Release (0x00401c40) for the property.
    void Release()
    {
        if (--m_refs == 0) {
            DeleteThis();
        }
    }

    int m_key; // 0x20: 0x00531ee0 looks a table up by it
};

class CDaviGameState;

// The linker kept one copy constructor for all counted pointers (0x004b4340).
template <>
class CDaviRCPtr<CDaviGameState> {
public:
    CDaviRCPtr(const CDaviRCPtr<CDaviGameState>& p_other);

    CDaviGameState* m_object;
};

CDaviRCPtr<CDaviRC>* Unk0x004c9460(
    CDaviRCPtr<CDaviRC>* p_first,
    CDaviRCPtr<CDaviRC>* p_last,
    CDaviRCPtr<CDaviRC>* p_to); // leaf_methods_twelve.cpp

struct CUnkMenuValue;

// The linker kept one function that clears a row of counted pointers.
template <>
class DaviArray<CUnkMenuValue> {
public:
    void Clear(bool p_free); // menu_properties.cpp: 0x0043bee0
};

// As DaviArray, with the growing put in place.
struct CUnkTrackScores {
    void Clear(bool p_free) { reinterpret_cast<DaviArray<CUnkMenuValue>*>(this)->Clear(p_free); }

    void Add(const CDaviRCPtr<CTrackScore>& p_score)
    {
        if (m_count + 1 > m_capacity) {
            int capacity = m_count + (m_count > 1 ? m_count : 1);
            if (capacity > 0x1fffffff) {
                capacity = 0x1fffffff;
            }
            CDaviRCPtr<CDaviRC>* items =
                static_cast<CDaviRCPtr<CDaviRC>*>(operator new(capacity * sizeof(CDaviRCPtr<CDaviRC>)));
            Unk0x004c9460(m_items, m_items + m_count, items);
            operator delete(m_items);
            m_items = items;
            m_capacity = capacity;
        }
        new (m_items + m_count)
            CDaviRCPtr<CDaviGameState>(reinterpret_cast<const CDaviRCPtr<CDaviGameState>&>(p_score));
        m_count++;
    }

    CDaviRCPtr<CDaviRC>* m_items; // 0x00
    int m_count;                  // 0x04
    int m_capacity;               // 0x08
};

struct CUnkScoreOwner {
    char m_unk0x00[0x3c];
    CUnk0x0043fc60* m_tree; // 0x3c
};

class CHighscores {
public:
    void Unk0x00531c20(CUnkScoreOwner* p_owner);

    // The getter of m_score is the same folded function as above.
    CGameScore* Score() const
    {
        return reinterpret_cast<CGameScore*>(reinterpret_cast<const CDaviIniFile*>(this)->SectionCount());
    }

    char m_unk0x00[8];
    // 0x08: the scores of the tracks. CONFIRMED: 0x00531c20 puts new CTrackScores in it. leaf_methods_three.cpp has
    // CFixedProperty for the items.
    CUnkTrackScores m_tracks;
    CDaviRCPtr<CGameScore> m_score; // 0x14
};

// Empties the table of the game and fills it, and then makes a new table for each track.
// FUNCTION: KNIGHTRIDER 0x00531c20
void CHighscores::Unk0x00531c20(CUnkScoreOwner* p_owner)
{
    // With a local variable for this property, as below, two other locals get another place on the stack (tried).
    CUnkGameScoreRow* game = p_owner->m_tree->Property(0)->Game();
    CScore score;
    Score()->Empty();
    for (int i = 0; i < game->m_scores->Count(); i++) {
        reinterpret_cast<CUnk0x00531710*>(&score)->Unk0x00531710(game->Score(i)->Name());
        int value = game->Score(i)->m_value->Unk0x00530cd0();
        reinterpret_cast<CUnkFormSetting*>(&score)->Unk0x00531740(&value);
        reinterpret_cast<CUnkScoreTable*>(Score())->Unk0x00531890(score);
    }

    CFixedProperty* scores = p_owner->m_tree->PropertyReleased(0);
    int count = scores->m_tracks->Count();
    m_tracks.Clear(false);
    for (int j = 0; j < count; j++) {
        CDaviRCPtr<CTrackScore> track(new CTrackScore);
        scores = p_owner->m_tree->PropertyReleased(0);
        CUnkTrackScoreRow* row = scores->Track(j);
        track->Empty();
        int key = row->m_key->Unk0x00530cd0();
        reinterpret_cast<CUnk0x00530990*>(track.Get())->Unk0x00530990(key);
        for (int k = 0; k < row->m_scores->Count(); k++) {
            reinterpret_cast<CUnk0x00531710*>(&score)->Unk0x00531710(row->Score(k)->Name());
            int value = row->Score(k)->m_value->Unk0x00530cd0();
            reinterpret_cast<CUnkFormSetting*>(&score)->Unk0x00531740(&value);
            reinterpret_cast<CUnkScoreTable*>(track.Get())->Unk0x00531890(score);
        }
        m_tracks.Add(track);
    }
}
