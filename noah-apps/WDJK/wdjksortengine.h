// Splits the sentences of the sorting exercise into words.

#ifndef WDJKSORTENGINE_H
#define WDJKSORTENGINE_H

#include <qstring.h>
#include <qvaluelist.h>

class WDJKSortEngine
{
public:
    WDJKSortEngine(QString sentence);   // "sentence\ttranslation<br>" each
    ~WDJKSortEngine();

    // The words of the next sentence in random order, each with two digits at the end;
    // 0: none. Nobody frees the list (vendor).
    QValueList<QString> *getEngWord();

    QString getEngStr();
    QString getCHSStr();
    QString getAllSentence();
private:
    QValueList<QString> *parseSentence(const QString &sentence);
    QValueList<QString> *splitSentence(QString sentence);

    QString              m_sentence;
    QString              m_chs;
    QString              m_eng;
    QValueList<QString> *m_mixed;
    QValueList<QString> *m_words;
    QValueList<QString> *m_split;
};

#endif // WDJKSORTENGINE_H
