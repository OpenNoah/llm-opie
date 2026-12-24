/*
 * zjgsengine.h: ZJGSEngine, the sentences: from the files of the ten grades, or a group of the user's own.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's; member names are ours.
 */
#ifndef ZJGSENGINE_H
#define ZJGSENGINE_H

#include <qstring.h>
#include <qvaluelist.h>

class QFile;

class ZJGSEngine
{
public:
    ZJGSEngine(int group, int degree);      /* one of the grades */
    ZJGSEngine(QString sentence);           /* sentences of the user, "english\tchinese<br>" each */
    ~ZJGSEngine();

    void setGroupAndDegree(int group, int degree);
    void setSentence(QString sentence);
    bool readLineStr(int line);

    /* The words of the next sentence in random order, each with its two digit place
       at the end; 0: none. The caller gets the list, nobody frees it (vendor). */
    QValueList<QString> *getEngWord();              /* the line readLineStr() read */
    QValueList<QString> *getEngWordSentence();      /* the next of the user's sentences */

    QString getEngStr();
    QString getCHSStr();
    QString getAllSentence();

private:
    bool myOpenFile(const QString &name);
    bool myCloseFile();
    bool gotoEntryPos();
    QValueList<QString> *parseLineEngStr();
    QValueList<QString> *parseSentence(const QString &sentence);
    QValueList<QString> *splitSentence(QString sentence);

    int m_group;                            /* +0 */
    int m_degree;                           /* +4 */
    bool m_open;                            /* +8 */
    QFile *m_file;                          /* +12 */
    QString m_chs;                          /* +16 */
    QString m_eng;                          /* +20 */
    QString m_sentence;                     /* +24 */
    QValueList<QString> *m_mixed;           /* +28 */
    QValueList<QString> *m_words;           /* +32 */
    QValueList<QString> *m_split;           /* +36 */
};

#endif
