#ifndef INI_FILE_IO_H
#define INI_FILE_IO_H

#include "davi_string.h"

// Reading and writing the lines of an ini file. The class names are the game's (from its RTTI). Members and
// functions are ours.

// Of NetImmerse. Only what this unit uses, worked out from the calls.
class NiFile {
public:
    enum Mode {
        c_read,
        c_write
    };

    NiFile(const char* p_name, Mode p_mode);
    virtual ~NiFile();                                             // vtable+0x00
    virtual bool IsGood();                                         // vtable+0x04
    virtual unsigned int Read(void* p_buffer, unsigned int p_size);        // vtable+0x08
    virtual unsigned int Write(const void* p_buffer, unsigned int p_size); // vtable+0x0c
    int Unk0x00569220();                                           // LIKELY the size of the file

private:
    char m_unknown[0x20]; // 0x04
};

// VTABLE: KNIGHTRIDER 0x00613ba0
class CDaviIniFileWriterInterface {
public:
    virtual ~CDaviIniFileWriterInterface() {}               // vtable+0x00
    virtual bool Open() = 0;                                // vtable+0x04
    virtual bool WriteLine(const DaviString& p_line) = 0;   // vtable+0x08
    virtual void Close() = 0;                               // vtable+0x0c
};

// SYNTHETIC: KNIGHTRIDER 0x004e09e0
// CDaviIniFileWriterInterface::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00613bdc
class CDaviIniFileWriter : public CDaviIniFileWriterInterface {
public:
    CDaviIniFileWriter(const DaviString& p_name) : m_name(p_name), m_file(0) {}
    ~CDaviIniFileWriter() { Close(); }

    static CDaviIniFileWriter* Create(const DaviString& p_name);

    bool Open();
    bool WriteLine(const DaviString& p_line);
    void Close();

private:
    DaviString m_name; // 0x04
    NiFile* m_file;    // 0x08
};

// SYNTHETIC: KNIGHTRIDER 0x004e0be0
// CDaviIniFileWriter::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00613bb4
class CDaviIniFileReaderInterface {
public:
    virtual ~CDaviIniFileReaderInterface(); // vtable+0x00
    virtual bool Open() = 0;                  // vtable+0x04
    virtual bool NextLine(const char** p_line) = 0; // vtable+0x08
    virtual void Close() = 0;                 // vtable+0x0c

    const DaviString& Text() const { return m_text; }

protected:
    bool MoveToNextLine(const char** p_line) const;

    DaviString m_text; // 0x04
};

// SYNTHETIC: KNIGHTRIDER 0x004e0a10
// CDaviIniFileReaderInterface::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00613bc8
class CDaviIniFileReader : public CDaviIniFileReaderInterface {
public:
    CDaviIniFileReader(const DaviString& p_name);
    ~CDaviIniFileReader();

    bool Open();
    bool NextLine(const char** p_line);
    void Close() {}

private:
    DaviString m_name; // 0x08
};

// SYNTHETIC: KNIGHTRIDER 0x004e0a70
// CDaviIniFileReader::`scalar deleting destructor'

// VTABLE: KNIGHTRIDER 0x00613bf0
class CDaviIniStringReader : public CDaviIniFileReaderInterface {
public:
    CDaviIniStringReader(const DaviString& p_text);

    bool Open() { return true; }
    bool NextLine(const char** p_line);
    void Close() {}
};

#endif
