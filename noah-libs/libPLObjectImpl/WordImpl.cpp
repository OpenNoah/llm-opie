#include "PLObjectImpl.h"
#include "PLEngine.h"
#include <qtextcodec.h>
#include <stdio.h>
#include <stdlib.h>

enum { SOUND_SIZE = 0x10000 };

QString WordImpl::getHeadword()
{
    QString path = m_division->ownerGroup()->ownerCategory()->ownerPackage()->getPath();

    if (PL_EngineInit(path.local8Bit()) != PL_OK)
        return QString::null;

    QString text;
    PLWord *word = (PLWord *)malloc(sizeof(PLWord));

    memset(word, 0, sizeof(PLWord));
    if (PL_GetWordByIndex(m_index, word) == PL_OK) {
        text = QTextCodec::codecForName("gbk")->toUnicode(word->word);
        printf("Headword=%s\n", word->word);
    } else {
        printf("getHeadword error\n");
    }
    free(word);
    PL_EngineFinal();
    return text;
}

QByteArray *WordImpl::getPronunciation()
{
    QString path = m_division->ownerGroup()->ownerCategory()->ownerPackage()->getPath();

    if (PL_EngineInit(path.local8Bit()) != PL_OK)
        return 0;

    QByteArray *sound;
    unsigned int size = SOUND_SIZE;
    unsigned char *data = (unsigned char *)malloc(SOUND_SIZE);

    memset(data, 0, 4);
    if (PL_GetPronounce(m_index, &size, data) == PL_OK) {
        if (size > 0) {
            sound = new QByteArray(SOUND_SIZE);
            sound->duplicate((const char *)data, size);
        } else {
            printf("getPronunciation length is zero\n");
            sound = 0;
        }
    } else {
        printf("getPronunciation error\n");
        sound = 0;
    }
    free(data);
    PL_EngineFinal();
    return sound;
}

QString WordImpl::getExplain()
{
    QString path = m_division->ownerGroup()->ownerCategory()->ownerPackage()->getPath();

    if (PL_EngineInit(path.local8Bit()) != PL_OK)
        return QString::null;

    QString text;
    PLWord *word = (PLWord *)malloc(sizeof(PLWord));

    memset(word, 0, sizeof(PLWord));
    if (PL_GetWordByIndex(m_index, word) == PL_OK) {
        text = QTextCodec::codecForName("gbk")->toUnicode(word->explain);
        printf("Explain=%s\n", word->explain);
    } else {
        printf("getExplain error\n");
    }
    free(word);
    PL_EngineFinal();
    return text;
}

bool WordImpl::inherits(const char *name) const
{
    return strcmp(name, "WordImpl") == 0 || Word::inherits(name);
}

WordImpl::~WordImpl()
{
}

int WordImpl::getIndex()
{
    return m_index;
}

Division *WordImpl::ownerDivision()
{
    return m_division;
}

int WordImpl::getID()
{
    return m_id;
}

WordImpl::WordImpl(int id, int index, Division *division)
{
    m_division = division;
    m_index = index;
    m_id = id;
}
