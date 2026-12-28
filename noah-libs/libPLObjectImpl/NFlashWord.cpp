#include "NFlash.h"

bool NFlashWord::inherits(const char *name) const
{
    return strcmp(name, "NFlashWord") == 0 || Word::inherits(name);
}

NFlashWord::NFlashWord(int index, Division *division)
{
    m_index = index;
    m_division = division;
    m_id = -1;
}

NFlashWord::~NFlashWord()
{
}

QString NFlashWord::getHeadword()
{
    NFlashFile *file = (NFlashFile *)m_division->ownerGroup()->ownerCategory();

    return file->getHeadword(m_index);
}

QByteArray *NFlashWord::getPronunciation()
{
    NFlashFile *file = (NFlashFile *)m_division->ownerGroup()->ownerCategory();

    return file->getPronunciation(m_index);
}

QString NFlashWord::getExplain()
{
    NFlashFile *file = (NFlashFile *)m_division->ownerGroup()->ownerCategory();

    return file->getExplain(m_index);
}

int NFlashWord::getIndex()
{
    return m_index;
}

Division *NFlashWord::ownerDivision()
{
    return m_division;
}

int NFlashWord::getID()
{
    return m_id;
}

NFlashWord::NFlashWord(int id, int index, Division *division)
{
    m_index = index;
    m_division = division;
    m_id = id;
}
