#ifndef MSUSERINFODOC_H
#define MSUSERINFODOC_H

#include <qstring.h>
#include <qlist.h>
#include <qdom.h>

struct ExamAnswer;

extern QDomDocument UsrInfoDoc;

QString getCurrStepString(int);
int getErrSubCount();
QString getNodeAtr(QDomNode &, QString);
QString getNodeAtr(QString, QString, QString, QString, QString);
QString getChildTag(QString);
bool setNodeAtr(QDomNode &, QString, QString);
bool setNodeAtr(QString, QString, QString, QString, QString, QString);
void iniNodes();
bool saveUsrInfoDoc();
int loadUsrInfoDoc();
int getDocHandle();
QDomNode addNode(QDomNode &, QString);
QDomNode addChapter(QDomNode, QString);
QDomNode addGrade(QDomNode, QString);
int getAllGradeSpecialMedal(QString, QString);
int getAllGradeHonorMedal(QString, QString);
QList<QString> getLitterChapterssByChapter(QString, QString, QString);
QList<QString> getChaptersByGrade(QString, QString);
QList<QString> getGradesByPublisher(QString);
QList<QString> getPublishers();
QDomNode getSameGradeNodeByAtr(QDomNode, QString, QString);
QDomNode getChildNodeAnyWay(QDomNode, QString, QString);
void setLastStep(int, QString, QString);
int getLastStep(QString, QString);
int getMedalOwnedByType(int, QString, QString);
int getHonorMedalOwned();
int getSpecialMedalOwned();
int getCurrStep();
QDomNode createNode(QString, QString, QString, QString);
QDomNode findNode(QString, QString, QString, QString);
QString loadMedal(QString, QString, QString, QString, QString);
bool hasDoExam();
bool loadAnswerPaper(ExamAnswer *);
bool saveAnswerPaper(ExamAnswer *);
QDomNode addPublisher(QString);
QDomNode findNodeByTag(QString, QString, QString);

#endif
