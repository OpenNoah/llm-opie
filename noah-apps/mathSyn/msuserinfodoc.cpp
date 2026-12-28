#include <qpe/noahrootfs.h>
#include "msuserinfodoc.h"
#include "msglobal.h"
#include "mserrfavorite.h"
#include "mathsyncdriver.h"
#include "examanswer.h"
#include <qfile.h>
#include <qtextstream.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostream>

#define USER_FILE "~usr.xml"

QDomDocument UsrInfoDoc;

QDomNode findNodeByTag(QString tag, QString name, QString value)
{
    getDocHandle();
    QDomNodeList list = UsrInfoDoc.elementsByTagName(tag);
    for (uint i = 0; i < list.length(); i++) {
        if (list.item(i).toElement().attribute(name) == value)
            return list.item(i);
    }
    return QDomNode();
}

QDomNode addGrade(QDomNode parent, QString name)
{
    QDomElement node = UsrInfoDoc.createElement("grade");
    node.setAttribute("name", name);
    parent.appendChild(node);
    return node;
}

bool setNodeAtr(QString attr, QString value, QString node, QString chapter, QString grade, QString publisher)
{
    QDomNode n = createNode(node, chapter, grade, publisher);
    return setNodeAtr(n, attr, value);
}

bool loadAnswerPaper(ExamAnswer *examAnswer)
{
    getDocHandle();
    QString str = getNodeAtr("test", MSGlobal::CurNodeName, MSGlobal::CurChapterName, MSGlobal::CurGradeName,
                             MSGlobal::CurPublisherName);
    int totalLength = str.length();
    qDebug("totalLength=%d", totalLength);
    QString head = "";
    if (totalLength < 16) {
        qDebug("totalLength=%d", totalLength);
        return false;
    }
    const char *p = str.latin1();
    QString len = "";
    int i;
    bool ok;
    for (i = 0; i < 8; i++) {
        if (p[i] == '*')
            break;
        len += p[i];
    }
    int readLength = len.toInt(&ok);
    qDebug("index=%d,readLength=%d", i, readLength);
    if (i >= 8 || !ok || totalLength != readLength) {
        qDebug("eor--------totalLength=%d", totalLength);
        return false;
    }
    QString sumText = "";
    for (i = 8; i < 16; i++) {
        if (p[i] == '*')
            break;
        sumText += p[i];
    }
    uint totalSum = sumText.toInt(&ok);
    int sum = 0;
    for (int j = 0; j < 8; j++)
        sum += p[j];
    for (int j = 16; j < totalLength; j++)
        sum += p[j];
    if (i >= 16 || !ok || sum != totalSum) {
        qDebug("eor--------sum=%d,totalSum=%d", totalSum, sum);      /* vendor: the two are the wrong way round */
        return false;
    }
    int pos = 16;
    while (p[pos] != '*') {
        head += p[pos];
        pos++;
    }
    examAnswer->m_iTestType = p[pos + 1];
    examAnswer->m_iState = p[pos + 2];
    examAnswer->m_iTotalTime = p[pos + 3];
    examAnswer->m_iScore = p[pos + 4];
    examAnswer->m_iCurrType = p[pos + 5];
    examAnswer->m_iCurrIndex = p[pos + 6];
    examAnswer->m_iCurrTheme = p[pos + 7];
    pos += 8;
    int count = examAnswer->m_iSelectCount + examAnswer->m_iAnswerCount + examAnswer->m_iProveCount;
    if (examAnswer->m_pThemeState) {
        for (int j = 0; j < count; j++)
            examAnswer->m_pThemeState[j] = p[pos++];
    }
    if (examAnswer->m_pThemeScore) {
        for (int j = 0; j < count; j++)
            examAnswer->m_pThemeScore[j] = p[pos++];
    }
    if (examAnswer->m_pThemeAnswer) {
        for (int j = 0; j < count; j++)
            examAnswer->m_pThemeAnswer[j] = p[pos++];
    }
    if (examAnswer->m_iSelectCount > 0) {
#ifdef NOAH_HOST_PORT       // more than there is room for
        if (p[pos + 1] < 0 || p[pos + 1] > examAnswer->m_iSelectCount)
            return false;
#endif
        examAnswer->m_iSelectCount = p[pos + 1];
        examAnswer->m_iSelectDone = p[pos + 2];
        pos += 3;
        for (int j = 0; j < examAnswer->m_iSelectCount; j++) {
            examAnswer->m_pSelectScore[j] = p[pos++];
            examAnswer->m_pSelectAnswer[j] = p[pos++];
        }
        pos++;
    }
    if (examAnswer->m_iAnswerCount > 0) {
#ifdef NOAH_HOST_PORT       // more than there is room for
        if (p[pos + 1] < 0 || p[pos + 1] > examAnswer->m_iAnswerCount)
            return false;
#endif
        examAnswer->m_iAnswerCount = p[pos + 1];
        examAnswer->m_iAnswerDone = p[pos + 2];
        pos += 3;
        for (int j = 0; j < examAnswer->m_iAnswerCount; j++) {
            examAnswer->m_pAnswerScore[j] = p[pos++];
            if (p[pos] != '*') {
                examAnswer->m_pAnswerNote[j] = (char *)malloc(strlen(&p[pos]) + 1);
                strcpy(examAnswer->m_pAnswerNote[j], &p[pos]);
            }
            while (p[pos] != '*')
                pos++;
            pos++;
        }
    }
    if (examAnswer->m_iProveCount > 0) {
#ifdef NOAH_HOST_PORT       // more than there is room for
        if (p[pos + 1] < 0 || p[pos + 1] > examAnswer->m_iProveCount)
            return false;
#endif
        examAnswer->m_iProveCount = p[pos + 1];
        examAnswer->m_iProveDone = p[pos + 2];
        pos += 3;
        for (int j = 0; j < examAnswer->m_iProveCount; j++) {
            examAnswer->m_pProveScore[j] = p[pos++];
            if (p[pos] != '*') {
                examAnswer->m_pProveNote[j] = (char *)malloc(strlen(&p[pos]) + 1);
                strcpy(examAnswer->m_pProveNote[j], &p[pos]);
            }
            while (p[pos] != '*')
                pos++;
            pos++;
        }
    }
    return true;
}

bool hasDoExam()
{
    getDocHandle();
    QString str = getNodeAtr("test", MSGlobal::CurNodeName, MSGlobal::CurChapterName, MSGlobal::CurGradeName,
                             MSGlobal::CurPublisherName);
    if ((int)str.length() <= 0)
        return false;
    bool ok;
    QString state = getNodeAtr("state", MSGlobal::CurNodeName, MSGlobal::CurChapterName, MSGlobal::CurGradeName,
                               MSGlobal::CurPublisherName);
    int s = state.toInt(&ok);
    return ok && (s == 1 || s == 2);
}

int loadUsrInfoDoc()
{
    QString name = QObject::tr((QString(SETTINGS_PATH) + USER_FILE).latin1());
    QFile file(name);
    if (!file.open(IO_ReadOnly)) {
        qDebug("open file failed");
        return 1;
    }
    if (file.size() == 0) {
        qDebug("Null context");
        return 3;
    }
    if (!UsrInfoDoc.setContent(&file)) {
        qDebug("parse file failed");
        file.close();
        return 2;
    }
    if (UsrInfoDoc.isNull())
        return 3;
    if (UsrInfoDoc.documentElement().isNull())
        return 4;
    if (UsrInfoDoc.documentElement().tagName() == "root")
        return 0;
    return 5;
}

int getCurrStep()
{
    if (!m_pDriver)
        return 1;
    int all = getAllGradeHonorMedal(MSGlobal::CurGradeName, MSGlobal::CurPublisherName) +
              getAllGradeSpecialMedal(MSGlobal::CurGradeName, MSGlobal::CurPublisherName) * 2;
    double step = all / 6.0;
    int owned = getHonorMedalOwned() + getSpecialMedalOwned() * 2;
    for (int i = 2; i < 8; i++) {
        if (owned == (int)(step * (i - 1) + 0.5)) {
            if (i == 7)
                return 6;
            return i;
        }
        if (i > 2 && i < 7 && owned <= (int)(step * (i - 1) + 0.5) && owned >= (int)(step * (i - 2) + 0.5))
            return i - 1;
    }
    return 1;
}

QDomNode createNode(QString name, QString chapter, QString grade, QString publisher)
{
    QDomNode pub = getChildNodeAnyWay(UsrInfoDoc.documentElement(), "name", publisher);
    QDomNode grd = getChildNodeAnyWay(pub, "name", grade);
    QDomNode chp = getChildNodeAnyWay(grd, "name", chapter);
    return getChildNodeAnyWay(chp, "name", name);
}

int getDocHandle()
{
    if (!UsrInfoDoc.isNull())
        return 0;
    if (loadUsrInfoDoc() == 0)
        return 1;
    iniNodes();
    return saveUsrInfoDoc() ? 2 : 3;
}

QList<QString> getGradesByPublisher(QString publisher)
{
    QList<QString> list;
    QString path = m_pDriver->getPath();
    while (m_pDriver->backDir())
        ;
    if (!m_pDriver->cdDir(publisher)) {
        m_pDriver->cdDirAbsPath(path);
        return list;
    }
    MathDirClass *dir = m_pDriver->m_pDir;
    int count = dir->m_iCount;
    for (int i = 0; i < count; i++) {
        if (dir->getDirMark(i) == 1)
            list.append(new QString(dir->getDirName(i)));
    }
    m_pDriver->cdDirAbsPath(path);
    return list;
}

int getSpecialMedalOwned()
{
    return getMedalOwnedByType(2, MSGlobal::CurGradeName, MSGlobal::CurPublisherName);
}

int getHonorMedalOwned()
{
    return getMedalOwnedByType(1, MSGlobal::CurGradeName, MSGlobal::CurPublisherName);
}

int getMedalOwnedByType(int type, QString grade, QString publisher)
{
    int count = 0;
    QDomNode pub = getChildNodeAnyWay(UsrInfoDoc.documentElement(), "name", publisher);
    QDomNode grd = getChildNodeAnyWay(pub, "name", grade);
    QDomNodeList chapters = grd.childNodes();
    for (uint i = 0; i < chapters.length(); i++) {
        QDomElement chapter = chapters.item(i).toElement();
        if (chapter.tagName() == "chapter") {
            QDomNodeList nodes = chapter.childNodes();
            for (uint j = 0; j < nodes.length(); j++) {
                QDomElement node = nodes.item(j).toElement();
                if (node.tagName() == "node") {
                    QString medal = getNodeAtr(node, "Medal");
                    if (medal != "") {
                        if (type == 2) {
                            if (medal.toInt() == type)
                                count++;
                        } else if (type == 1) {
                            if (medal.toInt() == type)
                                count++;
                        } else {
                            if (medal.toInt() > 0)
                                count += medal.toInt();
                        }
                    }
                }
            }
        }
    }
    return count;
}

int getLastStep(QString grade, QString publisher)
{
    QDomNode pub = getChildNodeAnyWay(UsrInfoDoc.documentElement(), "name", publisher);
    QDomNode grd = getChildNodeAnyWay(pub, "name", grade);
    int step = grd.toElement().attribute("level").toInt();
    if (step <= 0)
        step = 1;
    else if (step > 6)
        step = 6;
    return step;
}

void setLastStep(int step, QString grade, QString publisher)
{
    QDomNode pub = getChildNodeAnyWay(UsrInfoDoc.documentElement(), "name", publisher);
    QDomNode grd = getChildNodeAnyWay(pub, "name", grade);
    setNodeAtr(grd, "level", QString::number(step));
}

QList<QString> getPublishers()
{
    QList<QString> list;
    QString path = m_pDriver->getPath();
    while (m_pDriver->backDir())
        ;
    MathDirClass *dir = m_pDriver->m_pDir;
    int count = dir->m_iCount;
    for (int i = 0; i < count; i++) {
        if (dir->getDirMark(i) == 1)
            list.append(new QString(dir->getDirName(i)));
    }
    m_pDriver->cdDirAbsPath(path);
    return list;
}

QDomNode getChildNodeAnyWay(QDomNode parent, QString attr, QString value)
{
    QDomNode node = getSameGradeNodeByAtr(parent.firstChild(), attr, value);
    if (node.isNull()) {
        QString tag = parent.toElement().tagName();
        node = UsrInfoDoc.createElement(getChildTag(tag));
        node.toElement().setAttribute(attr, value);
        parent.appendChild(node);
    }
    return node;
}

QDomNode getSameGradeNodeByAtr(QDomNode node, QString attr, QString value)
{
    if (!node.isNull()) {
        if (node.toElement().attribute(attr) == value)
            return node;
        QDomNode n = node.previousSibling();
        while (!n.isNull()) {
            if (n.toElement().attribute(attr) == value)
                return n;
            n = n.previousSibling();
        }
        n = node.nextSibling();
        while (!n.isNull()) {
            if (n.toElement().attribute(attr) == value)
                return n;
            n = n.nextSibling();
        }
    }
    return QDomNode();
}

QList<QString> getChaptersByGrade(QString publisher, QString grade)
{
    QList<QString> list;
    QString path = m_pDriver->getPath();
    while (m_pDriver->backDir())
        m_pDriver->backDir();
    if (!m_pDriver->cdDir(publisher)) {
        while (m_pDriver->backDir())
            m_pDriver->backDir();
        m_pDriver->cdDirAbsPath(path);
        return list;
    }
    if (!m_pDriver->cdDir(grade)) {
        while (m_pDriver->backDir())
            m_pDriver->backDir();
        m_pDriver->cdDirAbsPath(path);
        return list;
    }
    MathDirClass *dir = m_pDriver->m_pDir;
    int count = dir->m_iCount;
    for (int i = 0; i < count; i++) {
        if (dir->getDirMark(i) == 1)
            list.append(new QString(dir->getDirName(i)));
    }
    while (m_pDriver->backDir())
        m_pDriver->backDir();
    m_pDriver->cdDirAbsPath(path);
    return list;
}

QList<QString> getLitterChapterssByChapter(QString publisher, QString grade, QString chapter)
{
    QList<QString> list;
    QString path = m_pDriver->getPath();
    while (m_pDriver->backDir())
        m_pDriver->backDir();
    if (!m_pDriver->cdDir(publisher)) {
        while (m_pDriver->backDir())
            m_pDriver->backDir();
        m_pDriver->cdDirAbsPath(path);
        return list;
    }
    if (!m_pDriver->cdDir(grade)) {
        while (m_pDriver->backDir())
            m_pDriver->backDir();
        m_pDriver->cdDirAbsPath(path);
        return list;
    }
    if (!m_pDriver->cdDir(chapter)) {
        while (m_pDriver->backDir())
            m_pDriver->backDir();
        m_pDriver->cdDirAbsPath(path);
        return list;
    }
    MathDirClass *dir = m_pDriver->m_pDir;
    int count = dir->m_iCount;
    for (int i = 0; i < count; i++) {
        if (dir->getDirMark(i) == 2)
            list.append(new QString(dir->getDirName(i)));
    }
    while (m_pDriver->backDir())
        m_pDriver->backDir();
    m_pDriver->cdDirAbsPath(path);
    return list;
}

int getAllGradeHonorMedal(QString grade, QString publisher)
{
    if (!m_pDriver)
        return 0;
    QString path = m_pDriver->getPath();
    while (m_pDriver->backDir())
        ;
    if (!m_pDriver->cdDir(publisher) || !m_pDriver->cdDir(grade)) {
        while (m_pDriver->backDir())
            ;
        m_pDriver->cdDirAbsPath(path);
        return -1;
    }
    MathDirClass *dir = m_pDriver->m_pDir;
    int count = dir->m_iCount;
    int total = 0;
    for (int i = 0; i < count; i++) {
        if (dir->getDirMark(i) == 1) {
            m_pDriver->cdDir(i);
            QString name = m_pDriver->getName();
            if (name != QString("期中期末") ? name != QString("中考高考") : 0) {
                dir = m_pDriver->m_pDir;
                total += dir->m_iCount;
            }
            m_pDriver->backDir();
        }
    }
    while (m_pDriver->backDir())
        ;
    m_pDriver->cdDirAbsPath(path);
    return total;
}

int getAllGradeSpecialMedal(QString grade, QString publisher)
{
    if (!m_pDriver)
        return 0;
    QString path = m_pDriver->getPath();
    while (m_pDriver->backDir())
        ;
    if (!m_pDriver->cdDir(publisher) || !m_pDriver->cdDir(grade)) {
        while (m_pDriver->backDir())
            ;
        m_pDriver->cdDirAbsPath(path);
        return -1;
    }
    int count = m_pDriver->m_pDir->m_iCount;
    int total = 0;
    for (int i = 0; i < count; i++) {
        if (m_pDriver->m_pDir->getDirMark(i) == 1) {
            m_pDriver->cdDir(i);
            QString name = m_pDriver->getName();
            if (name == QString("期中期末") || name == QString("中考高考"))
                total += m_pDriver->m_pDir->m_iCount;
            m_pDriver->backDir();
        }
    }
    while (m_pDriver->backDir())
        ;
    m_pDriver->cdDirAbsPath(path);
    return total;
}

QDomNode addNode(QDomNode &parent, QString name)
{
    QDomElement node = UsrInfoDoc.createElement("node");
    node.setAttribute("name", name);
    parent.QDomNode::appendChild(node);
    return node;
}

QDomNode findNode(QString name, QString chapter, QString grade, QString publisher)
{
    QDomNode node;
    if (loadUsrInfoDoc() == 0) {
        QDomElement root = UsrInfoDoc.documentElement();
        if (root.nodeName() == "root") {
            QDomNode pub = getSameGradeNodeByAtr(root.namedItem("publisher"), "name", publisher);
            if (!pub.isNull()) {
                qDebug(("found: pub=" + publisher).latin1());
                QDomNode grd = getSameGradeNodeByAtr(pub.namedItem("grade"), "name", grade);
                if (!grd.isNull()) {
                    qDebug(("found: grade=" + grade).latin1());
                    QDomNode chp = getSameGradeNodeByAtr(grd.namedItem("chapter"), "name", chapter);
                    if (!chp.isNull()) {
                        qDebug(("found: chp=" + chapter).latin1());
                        node = getSameGradeNodeByAtr(chp.namedItem("node"), "name", name);
                    }
                }
            }
        }
    }
    return node;
}

QDomNode addPublisher(QString name)
{
    getDocHandle();
    QDomElement node = UsrInfoDoc.createElement("publisher");
    node.setAttribute("name", name);
    UsrInfoDoc.documentElement().appendChild(node);
    return node;
}

QDomNode addChapter(QDomNode parent, QString name)
{
    QDomElement node = UsrInfoDoc.createElement("chapter");
    node.setAttribute("name", name);
    parent.appendChild(node);
    return node;
}

QString getNodeAtr(QString attr, QString node, QString chapter, QString grade, QString publisher)
{
    QDomNode n = createNode(node, chapter, grade, publisher);
    return getNodeAtr(n, attr);
}

bool saveAnswerPaper(ExamAnswer *examAnswer)
{
    QString head = "1111111111111";
    QString str;
    int score = examAnswer->m_iScore;
    str += head;
    str += QChar('*');
    str += (char)examAnswer->m_iTestType;
    str += (char)examAnswer->m_iState;
    str += (char)examAnswer->m_iTotalTime;
    str += (char)examAnswer->m_iScore;
    str += (char)examAnswer->m_iCurrType;
    str += (char)examAnswer->m_iCurrIndex;
    str += (char)examAnswer->m_iCurrTheme;
    int count = examAnswer->m_iSelectCount + examAnswer->m_iAnswerCount + examAnswer->m_iProveCount;
    if (examAnswer->m_pThemeState) {
        for (int i = 0; i < count; i++)
            str += (char)examAnswer->m_pThemeState[i];
    }
    if (examAnswer->m_pThemeScore) {
        for (int i = 0; i < count; i++)
            str += (char)examAnswer->m_pThemeScore[i];
    }
    if (examAnswer->m_pThemeAnswer) {
        for (int i = 0; i < count; i++)
            str += examAnswer->m_pThemeAnswer[i];
    }
    if (examAnswer->m_iSelectCount > 0) {
        str += (char)0;
        str += (char)examAnswer->m_iSelectCount;
        str += (char)examAnswer->m_iSelectDone;
        for (int i = 0; i < examAnswer->m_iSelectCount; i++) {
            str += (char)examAnswer->m_pSelectScore[i];
            str += examAnswer->m_pSelectAnswer[i];
        }
        str += QChar('*');
    }
    if (examAnswer->m_iAnswerCount > 0) {
        str += (char)2;
        str += (char)examAnswer->m_iAnswerCount;
        str += (char)examAnswer->m_iAnswerDone;
        for (int i = 0; i < examAnswer->m_iAnswerCount; i++) {
            str += (char)examAnswer->m_pAnswerScore[i];
            if (examAnswer->m_pAnswerNote && examAnswer->m_pAnswerNote[i])
                str += QString(examAnswer->m_pAnswerNote[i]);
            str += QChar('*');
        }
    }
    if (examAnswer->m_iProveCount > 0) {
        str += (char)3;
        str += (char)examAnswer->m_iProveCount;
        str += (char)examAnswer->m_iProveDone;
        for (int i = 0; i < examAnswer->m_iProveCount; i++) {
            str += (char)examAnswer->m_pProveScore[i];
            if (examAnswer->m_pProveNote && examAnswer->m_pProveNote[i])
                str += QString(examAnswer->m_pProveNote[i]);
            str += QChar('*');
        }
    }
    str += "1111111111";
    int length = str.length() + 16;
    qDebug("totalLength=%d", length);
    QString len = QString::number(length);
    for (int i = len.length() + 1; i < 9; i++)
        len += QChar('*');
    const char *p = str.latin1();
    int sum = 0;
    for (int i = 0; i < str.length(); i++)
        sum += p[i];
    p = len.latin1();
    for (uint i = 0; i < 8; i++)
        sum += p[i];
    QString total = QString::number(sum);
    for (int i = total.length() + 1; i < 9; i++)
        total += QChar('*');
    str = len + total + str;
    qDebug("11111totalLength=%d", str.length());
    getDocHandle();
    if (!setNodeAtr("state", QString::number(examAnswer->m_iState), MSGlobal::CurNodeName, MSGlobal::CurChapterName,
                    MSGlobal::CurGradeName, MSGlobal::CurPublisherName))
        return false;
    if (!setNodeAtr("score", QString::number(score), MSGlobal::CurNodeName, MSGlobal::CurChapterName,
                    MSGlobal::CurGradeName, MSGlobal::CurPublisherName))
        return false;
    QString medal;
    qDebug("examAnswer->testType = %d", examAnswer->m_iTestType);
    if (examAnswer->m_iTestType == 0 || examAnswer->m_iTestType == 1)
        medal = "1";
    else
        medal = "2";
    if ((float)score / (float)examAnswer->m_iTotalScore >= 0.6) {
        if (!setNodeAtr("Medal", medal, MSGlobal::CurNodeName, MSGlobal::CurChapterName, MSGlobal::CurGradeName,
                        MSGlobal::CurPublisherName))
            return false;
    }
    if (!setNodeAtr("test", str, MSGlobal::CurNodeName, MSGlobal::CurChapterName, MSGlobal::CurGradeName,
                    MSGlobal::CurPublisherName))
        return false;
    if (!saveUsrInfoDoc()) {
        qDebug("111111111111111111flag=false");
        return false;
    }
    qDebug("111111111111111111flag=true");
    return true;
}

bool saveUsrInfoDoc()
{
    if (MSGlobal::ExitSignal)
        return false;
    QString name = QString(SETTINGS_PATH) + USER_FILE;
    FILE *fp = fopen(NOAH_PATH_C(name.latin1()), "w+");
    if (fp) {
        QTextStream stream(fp, IO_WriteOnly);
        stream.setEncoding(QTextStream::Latin1);
        if (UsrInfoDoc.isNull())
            iniNodes();
        UsrInfoDoc.documentElement().setAttribute("version", MSGlobal::version);
        UsrInfoDoc.save(stream, 4);
#ifndef __mips__
        stream.unsetDevice();   // RE: vendor: the stream still writes to fp when it ends, after fclose()
#endif
        fclose(fp);
        return true;
    }
    qDebug(("open file " + name + " failed.").latin1());
    return false;
}

void iniNodes()
{
    if (!UsrInfoDoc.isNull())
        ;
    UsrInfoDoc = QDomDocument("msxml");
    QDomNode head = UsrInfoDoc.createProcessingInstruction("xml", "version=\"1.0\" encoding=\"unicode\"");
    QDomElement root = UsrInfoDoc.createElement("root");
    UsrInfoDoc.appendChild(head);
    UsrInfoDoc.appendChild(root);
}

bool setNodeAtr(QDomNode &node, QString attr, QString value)
{
    if (node.isNull())
        return false;
    node.toElement().setAttribute(attr, value);
    return true;
}

QString getChildTag(QString tag)
{
    QString child = "UNDEFINE";
    if (tag == "root")
        child = "publisher";
    else if (tag == "publisher")
        child = "grade";
    else if (tag == "grade")
        child = "chapter";
    else if (tag == "chapter")
        child = "node";
    return child;
}

QString loadMedal(QString attr, QString node, QString chapter, QString grade, QString publisher)
{
    QString medal = "";
    getDocHandle();
    medal = getNodeAtr(attr, node, chapter, grade, publisher);
    return medal;
}

QString getNodeAtr(QDomNode &node, QString attr)
{
    return node.toElement().attribute(attr);
}

int getErrSubCount()
{
    MSErrFavorite *favorite = new MSErrFavorite(0, 0);
    int count = favorite->getErrFavCount();
    if (favorite)
        delete favorite;
    return count;
}

QString getCurrStepString(int step)
{
    QString str = QString::null;
    switch (step) {
    case 2:
        str = "数学二段";
        break;
    case 3:
        str = "数学三段";
        break;
    case 4:
        str = "数学四段";
        break;
    case 5:
        str = "数学五段";
        break;
    case 0:
    default:
        if (step >= 7) {
    case 6:
            str = "数学六段";
            break;
        }
    case 1:
        str = "数学一段";
        break;
    }
    return str;
}
