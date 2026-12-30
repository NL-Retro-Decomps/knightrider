// Writing a saved game of the memory card to disk. The class names are the game's (from its RTTI); members are
// ours.

#include "davi_string.h"
#include "ini_file_io.h"

#include <io.h>

class CUnkSavedData {
public:
    virtual unsigned int Size();    // vtable+0x00
    virtual const void* Contents(); // vtable+0x04
};

class CDaviMemoryCardPC {
public:
    bool Unk0x004bfc20(CUnkSavedData* p_data, const DaviString& p_name, int p_unk0, int p_unk1);

    int m_unk0x00[2];
    int m_error; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x004bfc20
bool CDaviMemoryCardPC::Unk0x004bfc20(CUnkSavedData* p_data, const DaviString& p_name, int p_unk0, int p_unk1)
{
    DaviString name(p_name);
    _chmod(name.Text(), 0x80);
    NiFile* file = new NiFile(name.Text(), NiFile::c_write);
    if (!file->IsGood()) {
        m_error = -4;
        delete file;
        return false;
    }
    unsigned int size = p_data->Size();
    file->Write(&size, sizeof(size));
    file->Write(p_data->Contents(), size);
    delete file;
    return true;
}
