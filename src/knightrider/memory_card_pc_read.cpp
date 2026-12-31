// Reading a saved game from its file. NiFile, CDaviMemoryCardPC and CSaveGamePC are the game's names (from its
// RTTI), the others are ours.

#include <stdlib.h>

#include "davi_string.h"
#include "ini_file_io.h"

class CDaviMemoryCardPC {
public:
    class CSaveGamePC {
    public:
        CSaveGamePC(CDaviMemoryCardPC* p_card)
            : m_card(p_card), m_unk0x08(0), m_unk0x0c(0), m_unk0x10(0), m_unk0x14(0)
        {
        }
        virtual void V00();
        virtual void V04();
        virtual bool Write(const char* p_data, int p_count);
        virtual void V0c();
        virtual ~CSaveGamePC();

        CDaviMemoryCardPC* m_card; // 0x04
        int m_unk0x08;
        int m_unk0x0c;
        int m_unk0x10;
        int m_unk0x14;
    };

    CSaveGamePC* Unk0x004bfcf0(const DaviString& p_name, int p_unk0, int p_unk1);

    int m_unk0x00[2];
    int m_error; // 0x08
};

// FUNCTION: KNIGHTRIDER 0x004bfcf0
CDaviMemoryCardPC::CSaveGamePC* CDaviMemoryCardPC::Unk0x004bfcf0(const DaviString& p_name, int p_unk0, int p_unk1)
{
    DaviString path(p_name);
    NiFile* file = new NiFile(path.Text(), NiFile::c_read);
    if (file->IsGood()) {
        CSaveGamePC* save = new CSaveGamePC(this);
        int size;
        file->Read(&size, 4);
        char* data = (char*) malloc(size);
        file->Read(data, size);
        save->Write(data, size);
        free(data);
        delete file;
        return save;
    }
    delete file;
    m_error = -8;
    return 0;
}
