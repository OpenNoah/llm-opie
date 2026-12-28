// A question of a pack, and the place of a question in a pack (libtutorship.so).
#ifndef CSTRUBRIC_H
#define CSTRUBRIC_H

#include <qstring.h>
#include <qstringlist.h>

struct CRubricIndex
{
    CRubricIndex() {}
    CRubricIndex(QString f, int o, int s) : file(f), offset(o), size(s) {}

    QString file;               // the pack
    int offset;
    int size;
};

struct CSTKnowledgePoint
{
    ~CSTKnowledgePoint() {}

    QString kpid;
    QString name;
    QString film;               // "fs"
};

#define KNOWLEDGE_POINTS 5

class CSTRubric : public CRubricIndex
{
public:
    CSTRubric(CRubricIndex &index);
    CSTRubric(QString &file, int offset, int size);

    void formatAnswer(QStringList *list);

    QString id;                 // 12
    QString text;               // 16
    int cueType;                // 20: 1: a file in the pack, else rich text
    QString cue;                // 24
    int parseType;              // 28
    QString parse;              // 32
    QString answer;             // 36
    int detailType;             // 40
    QString detail;             // 44
    QString subject;            // 48
    QString grade;              // 52
    QString term;               // 56
    QString type;               // 60
    int answerType;             // 64: 1: can be answered here
    QString bloom;              // 68
    CSTKnowledgePoint points[KNOWLEDGE_POINTS];     // 72
    QString difficulty;         // 132
    QString importance;         // 136
    QValueList<QString> strategies;     // 140
    QString time;               // 144
    QString score;              // 148
    QValueList<QString> similar;        // 152
    QString only;               // 156: "on"
    int unused;                 // 160: always -1

private:
    void init();
    void loadRubric();
    void parseXML(const char *text, int size);
};

#endif
