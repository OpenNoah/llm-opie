/*
 * zjgsengine.cpp: ZJGSEngine (see zjgsengine.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <ctype.h>
#include <stdlib.h>
#include <qfile.h>
#include <qregexp.h>
#include <qdatetime.h>
#include <qtextcodec.h>
#include <qtextstream.h>
#include "zjgsglobal.h"
#include "zjgsengine.h"
#include "zjgsfiles.h"

/* The number of a word as two digits. */
#define TWO_DIGITS(num, n) \
    num = "%1"; \
    if (n < 10) \
        num = "0" + num.arg(n); \
    else \
        num = num.arg(n);

ZJGSEngine::ZJGSEngine(int group, int degree)
{
    m_open = FALSE;
    setGroupAndDegree(group, degree);
}

ZJGSEngine::ZJGSEngine(QString sentence)
{
#ifndef __mips__
    m_open = FALSE;     // vendor bug: never set here, but the destructor closes the file by it
#endif
    setSentence(sentence);
}

ZJGSEngine::~ZJGSEngine()
{
    myCloseFile();
}

void ZJGSEngine::setGroupAndDegree(int group, int degree)
{
    m_group = group;
    m_degree = degree;
    QString name = g_ZJGS_Opie_Data_Path;
    name += s_gradeFiles[m_degree];
    myOpenFile(name);
}

void ZJGSEngine::setSentence(QString sentence)
{
    m_sentence = sentence;
}

QString ZJGSEngine::getAllSentence()
{
    return m_sentence;
}

QString ZJGSEngine::getEngStr()
{
    return m_eng;
}

QString ZJGSEngine::getCHSStr()
{
    return m_chs;
}

bool ZJGSEngine::myOpenFile(const QString &name)
{
    if (m_open)
        myCloseFile();
    m_file = new QFile(name);
    if (!m_file->open(IO_ReadOnly))
        m_open = FALSE;
    else
        m_open = TRUE;
    return m_open;
}

/* The QFile is not freed, and m_open stays as it is (vendor). */
bool ZJGSEngine::myCloseFile()
{
    if (m_open) {
        m_file->close();
        m_file = 0;
    }
    return TRUE;
}

/* To the first line of the group, ten lines each. */
bool ZJGSEngine::gotoEntryPos()
{
    int lines = m_group * 10;
    if (!m_open)
        return FALSE;
    QString s = "";
    m_file->at(0);
    QTextStream stream(m_file);
    for (int i = 0; i < lines; i++) {
        s = stream.readLine();
        if (stream.eof())
            return FALSE;
    }
    return TRUE;
}

/* A line is "[number]english\tchinese". */
bool ZJGSEngine::readLineStr(int line)
{
    if (!m_open || !gotoEntryPos())
        return FALSE;
    QString s = "";
    QTextStream stream(m_file);
    for (int i = 0; i <= line; i++)
        s = stream.readLine();
    if (s.length() == 0)
        return FALSE;
    int pos = s.find(']');
    s = s.right(s.length() - pos - 1);
    pos = s.find('\t');
    m_chs = s.right(s.length() - pos - 1);
    m_eng = s.left(pos);
    return TRUE;
}

QValueList<QString> *ZJGSEngine::parseLineEngStr()
{
    if (m_eng.length() == 0)
        return 0;
    QString s = m_eng;
    int pos = s.find(' ');
    QValueList<QString> *list = new QValueList<QString>;
    QString num = "";
    QString word = "";
    int n = 0;
    while (pos > 0) {
        TWO_DIGITS(num, n)
        int comma = s.find(',');
        if (comma >= 0 && comma < pos) {
            if (comma == 0) {
                word = "," + num;
                s = s.right(s.length() - 1);
            } else {
                word = s.left(comma) + num;
                s = s.right(s.length() - comma);
            }
        } else {
            word = s.left(pos) + num;
            s = s.right(s.length() - pos - 1);
        }
        list->append(word);
        pos = s.find(' ');
        n++;
    }
    TWO_DIGITS(num, n)
    s = s.left(s.length() - 1) + num;       // the last word without the full stop
    list->append(s);
    return list;
}

QValueList<QString> *ZJGSEngine::getEngWord()
{
    m_words = parseLineEngStr();
    if (!m_words)
        return 0;
    QDateTime now = QDateTime::currentDateTime();
    QDateTime zero;
    srand(now.secsTo(zero));
    int count = m_words->count();
    m_mixed = new QValueList<QString>;
    int i = count;
    while (count > 0) {
        int n = rand() % i;
        QValueList<QString>::Iterator it = m_words->at(n);
        m_mixed->append((*it).latin1());
        m_words->remove(it);
        if (i == 1)
            break;
        i--;
    }
    return m_mixed;
}

/* Takes the first sentence off m_sentence. */
QValueList<QString> *ZJGSEngine::parseSentence(const QString &sentence)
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

QValueList<QString> *ZJGSEngine::splitSentence(QString sentence)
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
    int n = 0;
    for (unsigned int i = 0; i < s.length(); i++) {
        QChar c = s.at(i);
        char ch = c.latin1();
        if (ch == 0) {
            if (word != QString::null) {
                TWO_DIGITS(num, n)
                list->append(word + num);
                word = QString::null;
                n++;
            }
            TWO_DIGITS(num, n)
            list->append(QString(c) + num);
            n++;
        } else {
            if (!ispunct(ch) && !iscntrl(ch) && !isspace(ch)) {
                word += QChar(ch);
            } else {
                if (ch == '\'')
                    word += QChar(ch);
                if (word != QString::null && ch != '\'') {
                    TWO_DIGITS(num, n)
                    list->append(word + num);
                    word = QString::null;
                    n++;
                }
                if (ch != ' ' && ch != '\'') {
                    TWO_DIGITS(num, n)
                    list->append(QString(QChar(ch)) + num);
                    n++;
                }
            }
        }
    }
    return list;
}

QValueList<QString> *ZJGSEngine::getEngWordSentence()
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
    while (count > 0) {
        int n = rand() % i;
        QValueList<QString>::Iterator it = m_words->at(n);
        m_mixed->append((const char *)QTextCodec::codecForName("GBK")->fromUnicode(*it));
        m_words->remove(it);
        if (i == 1)
            break;
        i--;
    }
    return m_mixed;
}
