#ifndef MSREADTEST_H
#define MSREADTEST_H

#include <qobject.h>
#include <qstring.h>
#include <iostream>

class MathContentDir;
class MathDirClass;
class MathSyncDriver;
class MathTestClass;
class QWidget;

class MSReadTest : public QObject
{
    Q_OBJECT
public:
    MSReadTest(QWidget *parent = 0, const char *name = 0);
    ~MSReadTest();
    QString ignoreImg(QString);
    void setCurrSubCatalog(QString);
    int getSectionCount(MathContentDir *);
    int getTestType(MathSyncDriver *, int);
    void getDirNames(int, QString *);
    int getChapterNames(int, QString *);
    void getSectionNames(int, QString *);
    void getContentNames(int, QString *);
    int getContentCount(QString);
    int getSectionDirCount(QString);
    int getChapterDirCount(QString);
    int getFirstDirCount(QString);
    bool openFirstContent(QString);
    QString readConfigTest(MathSyncDriver *, int);
    QString readWholeTest(int);
    QString readTestSubject(MathSyncDriver *, int);
    QString readTestSub(int, int, MathSyncDriver *);

public:
    MathTestClass *m_pTest;
    MathSyncDriver *m_pDriver;
    MathDirClass *m_pDir;
    MathContentDir *m_pContentDir;
};

#endif
