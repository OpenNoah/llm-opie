#include <qdatetime.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <ctype.h>
#include <stdlib.h>
#include "wdjksortengine.h"

#define CHAR_AT(s, i) (s.latin1()[i])

WDJKSortEngine::WDJKSortEngine(QString sentence)
{
    m_sentence = sentence;
}

WDJKSortEngine::~WDJKSortEngine()
{
}

QString WDJKSortEngine::getAllSentence()
{
    return m_sentence;
}

QString WDJKSortEngine::getEngStr()
{
    return m_eng;
}

QString WDJKSortEngine::getCHSStr()
{
    return m_chs;
}

// Takes the first sentence off m_sentence.
QValueList<QString> *WDJKSortEngine::parseSentence(const QString &sentence)
{
    QString all = "";
    all = sentence;
    all = all.stripWhiteSpace();
    if (all == "")
        return 0;
    QString line = "";
    int pos = all.find("<br>");
    int end = pos + 4;
    if (end != -1) {
        line = all.mid(0, pos);
        all.replace(0, end, QString(""));
        m_sentence = all;
        int tab = line.find("\t");
        m_eng = line.mid(0, tab);
        m_chs = line.mid(tab + 1, end - tab - 5);
        m_split = splitSentence(m_eng);
    }
    return m_split;
}

QValueList<QString> *WDJKSortEngine::splitSentence(QString sentence)
{
    QString tail = "";
    sentence = sentence.stripWhiteSpace();
    int len = sentence.length();
    tail = sentence.right(3);
    if (!ispunct(CHAR_AT(tail, 2))) {
        tail = tail.right(2);
        if (!ispunct(CHAR_AT(tail, 0)) && isalpha(CHAR_AT(tail, 0))) {
            tail = " ";
            sentence = sentence + tail;
        } else {
            sentence = sentence.left(len - 2) + " ";
        }
    } else {
        sentence = sentence.left(len - 1) + " ";
    }
    sentence = sentence.replace(QRegExp(" ' "), "'");
    QValueList<QString> *list = new QValueList<QString>;
    list->clear();
    QString s = QTextCodec::codecForName("GBK")->toUnicode(sentence.latin1());
    QString num = "";
    QString word = QString::null;
    for (int i = 0; i < s.length(); i++) {
        num = "%1";
        if (i < 10)
            num = "0" + num.arg(i);
        else
#ifdef __mips__
            num = num.arg(i);
#else                                   // vendor bug: three digits from 100, one of them stays in the word
            num = QString::number(i % 100).rightJustify(2, '0');
#endif
        QChar c = s.at(i);
        char ch = c.latin1();
        if (ch == 0) {
            if (word != QString::null) {
                list->append(word + num);
                word = QString::null;
            }
            list->append(QString(c) + num);
        } else {
            if (!ispunct(ch) && !iscntrl(ch) && !isspace(ch)) {
                word += QChar(ch);
            } else {
                if (ch == '\'')
                    word += QChar(ch);
                if (word != QString::null && ch != '\'') {
                    list->append(word + num);
                    word = QString::null;
                }
                if (ch != ' ' && ch != '\'') {
                    list->append(QString(QChar(ch)) + num);
                }
            }
        }
    }
    return list;
}

QValueList<QString> *WDJKSortEngine::getEngWord()
{
    m_words = parseSentence(m_sentence);
    if (!m_words)
        return 0;
    QDateTime now = QDateTime::currentDateTime();
    QDateTime zero;
    srand(now.secsTo(zero));
    int count = m_words->count();
    m_mixed = new QValueList<QString>;
    int i = count;
    for (int k = 0; k < count; k++) {
        int n = rand() % i;
        QValueList<QString>::Iterator it = m_words->at(n);
        m_mixed->append((const char *)QTextCodec::codecForName("GBK")->fromUnicode(*it));
        m_words->remove(it);
        i--;
    }
    return m_mixed;
}
