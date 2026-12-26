#include "ini_file_io.h"

// FUNCTION: KNIGHTRIDER 0x004e0a00
CDaviIniFileReaderInterface::~CDaviIniFileReaderInterface()
{
}

// FUNCTION: KNIGHTRIDER 0x004e0a40
CDaviIniFileReader::CDaviIniFileReader(const DaviString& p_name) : m_name(p_name)
{
}

// FUNCTION: KNIGHTRIDER 0x004e0ab0
CDaviIniFileReader::~CDaviIniFileReader()
{
}

// FUNCTION: KNIGHTRIDER 0x004e0ae0
bool CDaviIniFileReader::Open()
{
    char buffer[0x1000];
    NiFile* file = new NiFile(m_name.Text(), NiFile::c_read);
    bool good = file->IsGood();
    if (good) {
        unsigned int total = 0;
        unsigned int count;
        while ((count = file->Read(buffer, sizeof(buffer))) > 0) {
            m_text.Append(buffer, count);
            total += count;
            if (count < sizeof(buffer)) {
                break;
            }
        }
    }
    delete file;
    return good;
}

// FUNCTION: KNIGHTRIDER 0x004e0ba0
CDaviIniFileWriter* CDaviIniFileWriter::Create(const DaviString& p_name)
{
    return new CDaviIniFileWriter(p_name);
}

// FUNCTION: KNIGHTRIDER 0x004e0c30
void CDaviIniFileWriter::Close()
{
    if (m_file) {
        delete m_file;
        m_file = 0;
    }
}

// FUNCTION: KNIGHTRIDER 0x004e0c50
bool CDaviIniFileWriter::Open()
{
    m_file = new NiFile(m_name.Text(), NiFile::c_write);
    return m_file->IsGood();
}

// FUNCTION: KNIGHTRIDER 0x004e0c90
bool CDaviIniFileWriter::WriteLine(const DaviString& p_line)
{
    DaviString line = p_line + DaviString("\r\n");
    return m_file->Write(line.Text(), line.Length()) == line.Length();
}

// FUNCTION: KNIGHTRIDER 0x004e0cf0
CDaviIniStringReader::CDaviIniStringReader(const DaviString& p_text)
{
    m_text = p_text;
}

// Moves to the start of the next line. A null pointer asks for the first one.
inline bool CDaviIniFileReaderInterface::MoveToNextLine(const char** p_line) const
{
    const char* text = *p_line;
    if (!text) {
        *p_line = m_text.Text();
        return m_text.Length() > 0 ? true : false;
    }
    while (*text && *text != '\r' && *text != '\n') {
        text++;
    }
    if (*text == '\r') {
        text++;
        if (*text == '\n') {
            text++;
        }
        *p_line = text;
        return true;
    }
    if (*text == '\n') {
        text++;
        *p_line = text;
        return true;
    }
    return false;
}

// FUNCTION: KNIGHTRIDER 0x004e0d20
bool CDaviIniFileReader::NextLine(const char** p_line)
{
    return MoveToNextLine(p_line);
}

// The linker kept one copy of this and the one above.
bool CDaviIniStringReader::NextLine(const char** p_line)
{
    return MoveToNextLine(p_line);
}
