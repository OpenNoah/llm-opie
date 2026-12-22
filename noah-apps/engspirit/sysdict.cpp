/*
 * sysdict.cpp: SysDict (vendor TU 0x67b2c0..0x67bf50). Function order
 * follows the vendor's addresses. The static instance lives at .bss
 * 0x73b060 (its name is ours).
 */
#include <qregexp.h>
#include <qpe/noahrootfs.h>   /* NOAH_PATH_C: host builds */

#include "sysdict.h"
#include "nkbengine.h"
#include "speakword.h"
#include "dictdataparser.h"

static SysDict sys_dict;

SysDict *get_sysDictHandle()
{
    return &sys_dict;
}

SysDict::SysDict()
{
    Nkb_DictInit(NOAH_PATH_C("/mnt/Data/NewKeBiao.bin"));
    if (Speakword_Init("/mnt/Data/"))
        SpeakwordSetMode(0);
}

SysDict::~SysDict()
{
    Nkb_DictFinal();
    Speakword_Final();
}

QString SysDict::getPhon(const char *word)
{
    QString phon;
    unsigned int idx = Nkb_GetEntryIndexByHeadword(word, 0);
    if (idx == -1)
        return phon;
    NkbEntry e;
    if (Nkb_GetEntryByIndex(idx, &e) == 0)
        return phon;
    phon = ParserBase::ParsePhonetic(e.phonetic);
    /* "\x03" is a control byte of the dictionary's phonetic coding */
    QString r = QChar('[') + phon.replace(QRegExp("[\x03]", true, false), "") + QChar(']');
    if (r == "[]")
        r = "";
    return r;
}

bool SysDict::canSound(const char *word)
{
    QString name = getMP3Name(word);
    if (name == QString::null)
        return false;
    return SpeakwordExistsByMp3Name(name.data()) != 0;
}

void SysDict::playSound(const char *word)
{
    if (SpeakwordIsPlaying())
        return;
    QString name = getMP3Name(word);
    if (name == QString::null)
        return;
    SpeakwordByMp3Name(name.data());
}

QString SysDict::getMP3Name(const char *word)
{
    QString name = QString::null;
    unsigned int idx = Nkb_GetEntryIndexByHeadword(word, 0);
    if (idx != -1) {
        NkbEntry e;
        if (Nkb_GetEntryByIndex(idx, &e) == 0)
            return name;
        name = e.mp3;
    }
    return name;
}

void SysDict::stopPlay()
{
    if (SpeakwordIsPlaying())
        SpeakwordStop();
}
