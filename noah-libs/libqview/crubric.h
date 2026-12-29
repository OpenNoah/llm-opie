// A question of a pack, and the place of a question in a pack (libqview.so).
#ifndef CRUBRIC_H
#define CRUBRIC_H

#include <qstring.h>
#include <qstringlist.h>

struct CRubricIndex
{
    CRubricIndex() : file(QString::null), offset(0), size(0) {}
    CRubricIndex(QString f, int o, int s) : file(f), offset(o), size(s) {}

    QString file;               // the pack
    int offset;
    int size;
};

struct CKnowledgePoint
{
    QString kpid;
    QString name;
    QString film;               // "fs"
};

#define KNOWLEDGE_POINTS 5

class CRubric : public CRubricIndex
{
public:
    // RE: vendor: cueType, parseType, detailType and answerType stay unset
#ifdef __mips__
    CRubric() {}
#else
    CRubric() : cueType(0), parseType(0), detailType(0), answerType(0) {}
#endif
    ~CRubric() {}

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
    int answerType;             // 64
    QString bloom;              // 68
    CKnowledgePoint points[KNOWLEDGE_POINTS];   // 72
    QString difficulty;         // 132
    QString importance;         // 136
    QStringList strategies;     // 140
    QString time;               // 144
    QString score;              // 148
    QStringList similar;        // 152
    QString only;               // 156: "on"
};

#endif
