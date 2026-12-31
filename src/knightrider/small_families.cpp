// Small families of functions. The class and function names are ours; a STUB is not written yet.

#include <stdlib.h>
#include "davi_rc.h"
#include "davi_rc_ptr.h"
#include "davi_string.h"

#include "davi_setting.h"

#include <string.h>

#pragma auto_inline(off)

int ParseBool(const char* p_text);

// FUNCTION: KNIGHTRIDER 0x00432430
void __stdcall Unk0x00432430(CDaviSettingList* p_list)
{
    CDaviSettingCategory* category = p_list->Unk0x004dc210("StaticCamera");
    category->Unk0x004dca10("Name", 0)->Unk0x004b9a60("Name for this static camera, used in the movie trigger");
}

// FUNCTION: KNIGHTRIDER 0x00432720
void __stdcall Unk0x00432720(CDaviSettingList* p_list)
{
    CDaviSettingCategory* category = p_list->Unk0x004dc210("StaticCameraTarget");
    category->Unk0x004dca10("Name", 0)->Unk0x004b9a60("Name for this static camera target, used in the movie trigger (by the static camera)");
}

// FUNCTION: KNIGHTRIDER 0x00433320
void __stdcall Unk0x00433320(CDaviSettingList* p_list)
{
    CDaviSettingCategory* category = p_list->Unk0x004dc210("ScanObject");
    category->Unk0x004dca10("Name", 0)->Unk0x004b9a60("Name for this static camera, used in the movie trigger");
}

class CUnk0x00506a20 {
public:
    void Unk0x00506a20(int p_unk);
    void Unk0x00506a40(char p_value, int p_index);
    void Unk0x00506a70(int p_unk);
    void Unk0x00506a90(char p_value, int p_index);
    void Unk0x00506ac0(int p_unk);
    void Unk0x00506ae0(char p_value, int p_index);
    void Unk0x00506b10(int p_unk);
    void Unk0x00506b30(char p_value, int p_index);
    void Unk0x00506b60(char p_value, int p_index);

    char m_unk0x000[0x1d4];
    char m_changed;     // 0x1d4
    char m_unk0x1d5[4]; // 0x1d5
    char m_unk0x1d9[4]; // 0x1d9
    char m_unk0x1dd[4]; // 0x1dd
    char m_unk0x1e1[4]; // 0x1e1
    char m_unk0x1e5[4]; // 0x1e5
};

// FUNCTION: KNIGHTRIDER 0x00506a40
void CUnk0x00506a20::Unk0x00506a40(char p_value, int p_index)
{
    if (m_unk0x1d5[p_index] != p_value) {
        m_unk0x1d5[p_index] = p_value;
        m_changed = 1;
    }
}

// FUNCTION: KNIGHTRIDER 0x00506a20
void CUnk0x00506a20::Unk0x00506a20(int p_unk)
{
    for (int i = 0; i < 4; i++) {
        Unk0x00506a40(p_unk, i);
    }
}

// FUNCTION: KNIGHTRIDER 0x00506a90
void CUnk0x00506a20::Unk0x00506a90(char p_value, int p_index)
{
    if (m_unk0x1d9[p_index] != p_value) {
        m_unk0x1d9[p_index] = p_value;
        m_changed = 1;
    }
}

// FUNCTION: KNIGHTRIDER 0x00506a70
void CUnk0x00506a20::Unk0x00506a70(int p_unk)
{
    for (int i = 0; i < 4; i++) {
        Unk0x00506a90(p_unk, i);
    }
}

// FUNCTION: KNIGHTRIDER 0x00506ae0
void CUnk0x00506a20::Unk0x00506ae0(char p_value, int p_index)
{
    if (m_unk0x1e1[p_index] != p_value) {
        m_unk0x1e1[p_index] = p_value;
        m_changed = 1;
    }
}

// FUNCTION: KNIGHTRIDER 0x00506ac0
void CUnk0x00506a20::Unk0x00506ac0(int p_unk)
{
    for (int i = 0; i < 4; i++) {
        Unk0x00506ae0(p_unk, i);
    }
}

// FUNCTION: KNIGHTRIDER 0x00506b30
void CUnk0x00506a20::Unk0x00506b30(char p_value, int p_index)
{
    if (m_unk0x1e5[p_index] != p_value) {
        m_unk0x1e5[p_index] = p_value;
        m_changed = 1;
    }
}

// FUNCTION: KNIGHTRIDER 0x00506b10
void CUnk0x00506a20::Unk0x00506b10(int p_unk)
{
    for (int i = 0; i < 4; i++) {
        Unk0x00506b30(p_unk, i);
    }
}

// FUNCTION: KNIGHTRIDER 0x00506b60
void CUnk0x00506a20::Unk0x00506b60(char p_value, int p_index)
{
    if (m_unk0x1dd[p_index] != p_value) {
        m_unk0x1dd[p_index] = p_value;
        m_changed = 1;
    }
}

class CUnk0x00546f50 {
public:
    void Unk0x00546f50(int p_unk);
    void Unk0x0053df70(int p_unk);
};

class CUnk0x0053ba90 {
public:
    bool Unk0x0053ba90(); // small_leaves2.cpp
};

class CUnkFade {
public:
    void Unk0x0053bc20(float p_time);
    void Fade(float p_time) { Unk0x0053bc20(p_time); }
};

class CAppMenuWindowInGame {
public:
    void Unk0x004a5d60(void* p_unk);
};

// FUNCTION: KNIGHTRIDER 0x0053df70
void CUnk0x00546f50::Unk0x0053df70(int p_unk)
{
    float* time = reinterpret_cast<float*>(p_unk);
    reinterpret_cast<CAppMenuWindowInGame*>(this)->Unk0x004a5d60(time);
    if (reinterpret_cast<CUnk0x0053ba90**>(this)[0x2c8 / 4]->Unk0x0053ba90()) {
        reinterpret_cast<CUnkFade**>(this)[0x2c8 / 4]->Fade(*time);
    }
}

// FUNCTION: KNIGHTRIDER 0x00546f50
void CUnk0x00546f50::Unk0x00546f50(int p_unk)
{
    Unk0x0053df70(p_unk);
}

class CUnkCallee0x0053b9a0 { // name guessed
public:
    bool Unk0x0053b9a0(int p_unk);
};

class CUnk0x0053dff0 { // name guessed
public:
    void Unk0x0053dff0(int p_unk);

    char m_unk0x00[0x176];
    bool m_ready; // 0x176
    char m_unk0x177[0x2c8 - 0x177];
    CUnkCallee0x0053b9a0* m_unk0x2c8; // 0x2c8
};

// FUNCTION: KNIGHTRIDER 0x0053dff0
void CUnk0x0053dff0::Unk0x0053dff0(int p_unk)
{
    if (m_ready) {
        m_unk0x2c8->Unk0x0053b9a0(0);
    }
}

class CUnk0x0053e010 { // name guessed
public:
    void Unk0x0053e010(int p_unk);

    char m_unk0x00[0x176];
    bool m_ready; // 0x176
    char m_unk0x177[0x2c8 - 0x177];
    CUnkCallee0x0053b9a0* m_unk0x2c8; // 0x2c8
};

// FUNCTION: KNIGHTRIDER 0x0053e010
void CUnk0x0053e010::Unk0x0053e010(int p_unk)
{
    if (m_ready) {
        m_unk0x2c8->Unk0x0053b9a0(1);
    }
}

class CUnk0x0053e030 { // name guessed
public:
    void Unk0x0053e030(int p_unk);

    char m_unk0x00[0x176];
    bool m_ready; // 0x176
    char m_unk0x177[0x2c8 - 0x177];
    CUnkCallee0x0053b9a0* m_unk0x2c8; // 0x2c8
};

// FUNCTION: KNIGHTRIDER 0x0053e030
void CUnk0x0053e030::Unk0x0053e030(int p_unk)
{
    if (m_ready) {
        m_unk0x2c8->Unk0x0053b9a0(3);
    }
}

class CUnk0x0053e050 { // name guessed
public:
    void Unk0x0053e050(int p_unk);

    char m_unk0x00[0x176];
    bool m_ready; // 0x176
    char m_unk0x177[0x2c8 - 0x177];
    CUnkCallee0x0053b9a0* m_unk0x2c8; // 0x2c8
};

// FUNCTION: KNIGHTRIDER 0x0053e050
void CUnk0x0053e050::Unk0x0053e050(int p_unk)
{
    if (m_ready) {
        m_unk0x2c8->Unk0x0053b9a0(2);
    }
}

class CUnk0x0053e070 { // name guessed
public:
    void Unk0x0053e070(int p_unk);

    char m_unk0x00[0x176];
    bool m_ready; // 0x176
    char m_unk0x177[0x2c8 - 0x177];
    CUnkCallee0x0053b9a0* m_unk0x2c8; // 0x2c8
};

// FUNCTION: KNIGHTRIDER 0x0053e070
void CUnk0x0053e070::Unk0x0053e070(int p_unk)
{
    if (m_ready) {
        m_unk0x2c8->Unk0x0053b9a0(4);
    }
}

class CUnk0x0053e090 { // name guessed
public:
    void Unk0x0053e090(int p_unk);

    char m_unk0x00[0x176];
    bool m_ready; // 0x176
    char m_unk0x177[0x2c8 - 0x177];
    CUnkCallee0x0053b9a0* m_unk0x2c8; // 0x2c8
};

// FUNCTION: KNIGHTRIDER 0x0053e090
void CUnk0x0053e090::Unk0x0053e090(int p_unk)
{
    if (m_ready) {
        m_unk0x2c8->Unk0x0053b9a0(5);
    }
}

class CUnk0x0053e0b0 { // name guessed
public:
    void Unk0x0053e0b0(int p_unk);

    char m_unk0x00[0x176];
    bool m_ready; // 0x176
    char m_unk0x177[0x2c8 - 0x177];
    CUnkCallee0x0053b9a0* m_unk0x2c8; // 0x2c8
};

// FUNCTION: KNIGHTRIDER 0x0053e0b0
void CUnk0x0053e0b0::Unk0x0053e0b0(int p_unk)
{
    if (m_ready) {
        m_unk0x2c8->Unk0x0053b9a0(6);
    }
}

class CUnk0x0053e0d0 { // name guessed
public:
    void Unk0x0053e0d0(int p_unk);

    char m_unk0x00[0x176];
    bool m_ready; // 0x176
    char m_unk0x177[0x2c8 - 0x177];
    CUnkCallee0x0053b9a0* m_unk0x2c8; // 0x2c8
};

// FUNCTION: KNIGHTRIDER 0x0053e0d0
void CUnk0x0053e0d0::Unk0x0053e0d0(int p_unk)
{
    if (m_ready) {
        m_unk0x2c8->Unk0x0053b9a0(7);
    }
}

// What the menu asks a window for, as far as used here.
struct RaceMenuResult {
    int m_unk0x00;
    char m_unk0x04[8];
    int m_unk0x0c;
    int m_unk0x10;
};

class CRaceMenuWindow {
public:
    void Unk0x0051dd80(RaceMenuResult* p_result);
};

class CUnk0x00547230 {
public:
    void Unk0x00547230(RaceMenuResult* p_result);
    void Unk0x0053e670(RaceMenuResult* p_result);

    char m_unk0x00[0x284];
    unsigned int m_kind; // 0x284
};

#pragma auto_inline(off)
// What kind of choice the window is for decides what it answers; the other kinds leave it to the base window.
// FUNCTION: KNIGHTRIDER 0x0053e670
void CUnk0x00547230::Unk0x0053e670(RaceMenuResult* p_result)
{
    switch (m_kind) {
    case 1:
        p_result->m_unk0x0c = 3;
        p_result->m_unk0x10 = -1;
        p_result->m_unk0x00 = 0;
        break;
    case 0:
        p_result->m_unk0x00 = 4;
        break;
    case 2:
    case 3:
    case 12:
        p_result->m_unk0x00 = 2;
        break;
    case 13:
        p_result->m_unk0x00 = 3;
        break;
    default:
        reinterpret_cast<CRaceMenuWindow*>(this)->Unk0x0051dd80(p_result);
        break;
    }
}

// FUNCTION: KNIGHTRIDER 0x00547230
void CUnk0x00547230::Unk0x00547230(RaceMenuResult* p_result)
{
    Unk0x0053e670(p_result);
}

class CUnk0x00552a30 {
public:
    void Unk0x00552a30(int p_unk);
    void Unk0x00552e00(int p_unk);
};

// FUNCTION: KNIGHTRIDER 0x00552e00
void CUnk0x00552a30::Unk0x00552e00(int p_unk)
{
    CDaviSettingCategory* settings = reinterpret_cast<CDaviSettingCategory*>(p_unk);
    reinterpret_cast<CDaviSettingInfo*>(this)->Unk0x004b9a60(*reinterpret_cast<DaviString*>(settings));
    *reinterpret_cast<DaviString*>(reinterpret_cast<char*>(this) + 0xc8) =
        settings->Unk0x004dca10("OverlayEntity", "None")->Unk0x004dd850();
}

// FUNCTION: KNIGHTRIDER 0x00552a30
void CUnk0x00552a30::Unk0x00552a30(int p_unk)
{
    Unk0x00552e00(p_unk);
}

class CUnk0x00552a40 {
public:
    void Unk0x00552a40(int p_unk);
    void Unk0x00552d20(int p_unk);
};

// STUB: KNIGHTRIDER 0x00552d20
void CUnk0x00552a40::Unk0x00552d20(int p_unk)
{
}

// FUNCTION: KNIGHTRIDER 0x00552a40
void CUnk0x00552a40::Unk0x00552a40(int p_unk)
{
    Unk0x00552d20(p_unk);
}

class CUnk0x004dd880 {
public:
    float Unk0x004dd880(int p_unk);
    int Unk0x004dd8b0(int p_unk);
    int Unk0x004dd8e0(int p_unk);

    char* m_line;
};

inline void FieldOf(const char* p_text, char p_separator, int p_field, const char*& p_start, int& p_length)
{
    p_start = p_text;
    for (int i = 0; i != p_field; i++) {
        const char* found = strchr(p_start, p_separator);
        if (!found) {
            p_length = 0;
            p_start = p_text + strlen(p_text);
            return;
        }
        p_start = found + 1;
    }
    const char* end = p_start;
    while (*end && *end != p_separator) {
        end++;
    }
    p_length = end - p_start;
}

// FUNCTION: KNIGHTRIDER 0x004dea20
float __cdecl Unk0x004dea20(const char* p_text, char p_separator, int p_unk)
{
    char buffer[101];
    const char* start;
    int length;
    FieldOf(p_text, p_separator, p_unk, start, length);
    if (length >= 100) {
        memcpy(buffer, start, 99);
        buffer[100] = 0;
    }
    else {
        memcpy(buffer, start, length + 1);
    }
    return static_cast<float>(atof(buffer));
}

// FUNCTION: KNIGHTRIDER 0x004dd880
float CUnk0x004dd880::Unk0x004dd880(int p_unk)
{
    const char* value = strchr(m_line + 6, '=') + 1;
    return Unk0x004dea20(value, ',', p_unk);
}

// FUNCTION: KNIGHTRIDER 0x004dead0
int __cdecl Unk0x004dead0(const char* p_text, char p_separator, int p_unk)
{
    char buffer[101];
    const char* start;
    int length;
    FieldOf(p_text, p_separator, p_unk, start, length);
    if (length >= 100) {
        memcpy(buffer, start, 99);
        buffer[100] = 0;
    }
    else {
        memcpy(buffer, start, length + 1);
    }
    return atoi(buffer);
}

// FUNCTION: KNIGHTRIDER 0x004dd8b0
int CUnk0x004dd880::Unk0x004dd8b0(int p_unk)
{
    const char* value = strchr(m_line + 6, '=') + 1;
    return Unk0x004dead0(value, ',', p_unk);
}

// FUNCTION: KNIGHTRIDER 0x004deb80
int __cdecl Unk0x004deb80(const char* p_text, char p_separator, int p_unk)
{
    char buffer[101];
    const char* start;
    int length;
    FieldOf(p_text, p_separator, p_unk, start, length);
    if (length >= 100) {
        memcpy(buffer, start, 99);
        buffer[100] = 0;
    }
    else {
        memcpy(buffer, start, length + 1);
    }
    int value = ParseBool(buffer);
    return value == 1 || value == 3;
}

// FUNCTION: KNIGHTRIDER 0x004dd8e0
int CUnk0x004dd880::Unk0x004dd8e0(int p_unk)
{
    const char* value = strchr(m_line + 6, '=') + 1;
    return Unk0x004deb80(value, ',', p_unk);
}

// An entry counted without the -1 on its release.
class CUnkPlainEntry {
public:
    virtual ~CUnkPlainEntry();

    void AddRef() { m_refs++; }
    void Release()
    {
        if (--m_refs == 0) {
            delete this;
        }
    }

    int m_refs; // 0x04
    char m_unk0x08[0xe8 - 8];
    unsigned int m_key; // 0xe8
};

// The comparison of one of the sorted lists: an entry's number with a key.
// FUNCTION: KNIGHTRIDER 0x0048f050
int Unk0x0048f050(CDaviRCPtr<CUnkPlainEntry> p_entry, const unsigned int& p_key)
{
    return p_key > p_entry->m_key ? -1 : p_key < p_entry->m_key;
}

class CUnk0x0048f090 {
public:
    CUnk0x0048f090();

    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    void (*m_unk0x10)();
    bool m_unk0x14;
};

// FUNCTION: KNIGHTRIDER 0x0048f090
CUnk0x0048f090::CUnk0x0048f090()
{
    m_unk0x00 = 0;
    m_unk0x04 = 0;
    m_unk0x08 = 0;
    m_unk0x0c = 0;
    m_unk0x10 = reinterpret_cast<void (*)()>(Unk0x0048f050);
    m_unk0x14 = true;
}

class CUnkSoundEntry : public CDaviRC {
public:
    int m_unk0x08;
    DaviString m_name; // 0x0c
};

// The comparison of the sound stores: an entry's name with a key.
// FUNCTION: KNIGHTRIDER 0x004d9200
int Unk0x004d9200(CDaviRCPtr<CUnkSoundEntry> p_entry, const DaviString& p_key)
{
    const char* key = p_key.Text(); // read first, as the original does
    return _strcmpi(p_entry->m_name.Text(), key);
}

class CUnk0x004d87f0 {
public:
    CUnk0x004d87f0();

    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    void (*m_unk0x10)();
    bool m_unk0x14;
};

// FUNCTION: KNIGHTRIDER 0x004d87f0
CUnk0x004d87f0::CUnk0x004d87f0()
{
    m_unk0x00 = 0;
    m_unk0x04 = 0;
    m_unk0x08 = 0;
    m_unk0x0c = 0;
    m_unk0x10 = reinterpret_cast<void (*)()>(Unk0x004d9200);
    m_unk0x14 = true;
}

// The comparison of a list sorted by address.
// FUNCTION: KNIGHTRIDER 0x004dd980
int Unk0x004dd980(CDaviRCPtr<CUnkSoundEntry> p_entry, const unsigned int& p_key)
{
    return p_key > reinterpret_cast<unsigned int>(p_entry.Get()) ? -1 : p_key < reinterpret_cast<unsigned int>(p_entry.Get());
}

class CUnk0x004dd960 {
public:
    CUnk0x004dd960();

    int m_unk0x00;
    int m_unk0x04;
    int m_unk0x08;
    int m_unk0x0c;
    void (*m_unk0x10)();
    bool m_unk0x14;
};

// FUNCTION: KNIGHTRIDER 0x004dd960
CUnk0x004dd960::CUnk0x004dd960()
{
    m_unk0x00 = 0;
    m_unk0x04 = 0;
    m_unk0x08 = 0;
    m_unk0x0c = 0;
    m_unk0x10 = reinterpret_cast<void (*)()>(Unk0x004dd980);
    m_unk0x14 = true;
}

class CUnkIdEntry : public CDaviRC {
public:
    char m_unk0x08[0x14 - 8];
    unsigned int m_id; // 0x14
};

// The comparison of an entry's number with a key.
// FUNCTION: KNIGHTRIDER 0x004a9cf0
int Unk0x004a9cf0(CDaviRCPtr<CUnkIdEntry> p_entry, const unsigned int& p_key)
{
    return p_entry->m_id < p_key ? -1 : p_key < p_entry->m_id;
}

#pragma auto_inline(on)

class CUnkSlotLists {
public:
    bool Unk0x00530b60(); // mission_list_tests.cpp

    char m_unk0x00[0xc];
    bool m_unk0x0c; // 0x0c
};

class CUnkPlayerSlot;

class CUnk0x00530ce0 {
public:
    CUnkPlayerSlot* Unk0x00530ce0(); // form_button_texts.cpp
};

struct CUnkChoiceOwner {
    char m_unk0x00[0x1b0];
    CUnk0x00530ce0 m_slots; // 0x1b0
};

class CUnk0x005497b0 {
public:
    void Unk0x005497b0(RaceMenuResult* p_result);

    CUnk0x00547230* Window() { return reinterpret_cast<CUnk0x00547230*>(this); }

    char m_unk0x00[0x284];
    CUnkChoiceOwner* Owner() { return m_owner; }

    unsigned int m_kind; // 0x284
    char m_unk0x288[0x2c4 - 0x288];
    CUnkChoiceOwner* m_owner; // 0x2c4
};

// FUNCTION: KNIGHTRIDER 0x005497b0
void CUnk0x005497b0::Unk0x005497b0(RaceMenuResult* p_result)
{
    Window()->Unk0x0053e670(p_result);
    if (m_kind != 4) {
        Window()->Unk0x0053e670(p_result);
    }
    else {
        CUnkSlotLists* slot = reinterpret_cast<CUnkSlotLists*>(Owner()->m_slots.Unk0x00530ce0());
        if (!slot->m_unk0x0c) {
            if (slot->Unk0x00530b60()) {
                p_result->m_unk0x0c = 0xb;
                p_result->m_unk0x10 = 0;
                p_result->m_unk0x00 = 0;
            }
            else {
                p_result->m_unk0x00 = 6;
            }
        }
        else {
            p_result->m_unk0x0c = 7;
            p_result->m_unk0x10 = 0;
            p_result->m_unk0x00 = 0;
        }
    }
}
