#ifndef DAVI_ARCHIVE_H
#define DAVI_ARCHIVE_H

// What the visitors read from and write to. All names are ours; only the two virtual functions that are used are
// known.

class DaviString;

class CUnkArchive {
public:
    virtual void Unk0x00();
    virtual void Unk0x04();
    virtual bool Write(const void* p_data, int p_size); // vtable+0x08
    virtual bool Read(void* p_data, int p_size);        // vtable+0x0c

    bool Unk0x004bf920(bool p_value);
    bool Unk0x004bf930(int p_value);
    bool Unk0x004bf940(const DaviString& p_value);
    bool Unk0x004bf980(bool& p_value);
    bool Unk0x004bf990(int& p_value);
    bool Unk0x004bf9a0(DaviString& p_value);
};

// What the visitor that measures asks: the size of one value as it is written.
class CUnk0x004bf9f0 {
public:
    int Unk0x004bf9f0(bool p_value);
    int Unk0x004bfa00(int p_value);
    int Unk0x004bfa10(const DaviString& p_value);
};

#endif
