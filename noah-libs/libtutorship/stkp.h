// A knowledge point of a pack (tutorship.xml): subject, grade, point, point below it (libtutorship.so).
#ifndef STKP_H
#define STKP_H

#include <vector>

#include <qlist.h>
#include <qstring.h>

struct tagKp
{
    QString kpid;
    QString name;               // 4
    QString film;               // 8: "fs"
    QString desc;               // 12
    QString background;         // 16
    QString sample;             // 20: numbers of the questions
    tagKp *parent;              // 24
};

struct CSTSubject
{
    QString id;
    QString code;               // 4
    QString name;               // 8
};

struct CSTGrade
{
    QString id;
    QString code;               // 4
    QString name;               // 8
};

// Puts the point into the list, which is sorted by the names
void insertKp(const tagKp *kp, QList<tagKp> *list);
int loadKpFromXMLData(const char *text, int size, std::vector<tagKp *> *list);
int loadKpFromPack(QString zip, std::vector<tagKp *> *list);
void clearKpPointList(std::vector<tagKp *> *list);
QString kp_format(tagKp *kp, int number, QString keyword);

#endif
