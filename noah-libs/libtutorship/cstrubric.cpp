// CSTRubric: a question of a pack (libtutorship.so).
#include "cstrubric.h"

#include <iostream>
#include <stdio.h>

#include <qdom.h>
#include <qregexp.h>
#include <qtextcodec.h>

#include "../../noah-apps/nk2public/src/tqcrypt.h"
#include "../libprecise/readzip.h"
#include "cstmsgwindow.h"
#include "tutorship.h"

static const char DATA_FILE[] = "topic.math/data";

CSTRubric::CSTRubric(QString &f, int o, int s)
{
    unused = -1;
    file = f;
    offset = o;
    size = s;
    loadRubric();
}

CSTRubric::CSTRubric(CRubricIndex &index)
    : CRubricIndex(index)
{
    unused = -1;
    loadRubric();
}

void CSTRubric::loadRubric()
{
    qDebug("class CSTRubric: loadRubric() In");
    init();
    if (!st_gs_loadZip(file.latin1())) {
        qDebug("load zip file failed!");
        return;
    }
    FILE *f = fopen(file.latin1(), "rb");
    if (f) {
        if (fseek(f, offset, SEEK_SET) == 0) {
            char *buf = new char[size + 1];
            int n = fread(buf, 1, size, f);
            if (n > 0) {
                buf[n] = 0;
                int dataOffset = 0, dataSize = 0;
                if (st_gs_zipFileList && st_gs_zipFileList->search_file(DATA_FILE, &dataOffset, &dataSize) == 0) {
                    if (decrypt_one_tq((unsigned char *)buf, offset - dataOffset, n) == 1) {
                        parseXML(buf, size);
                    } else {
                        CSTMsgWindow w(QObject::tr("数据解密出错"), 2000);
                        w.exec();
                    }
                } else {
                    CSTMsgWindow w(QObject::tr("读取试题包data文件失败"), 2000);
                    w.exec();
                }
            }
            delete[] buf;
        }
        fclose(f);
    }
    qDebug("class CSTRubric: loadRubric() Out");
}

void CSTRubric::parseXML(const char *xml, int size)
{
    QDomDocument doc;
    if (!doc.setContent(QTextCodec::codecForName("GBK")->toUnicode(xml, size))) {
        CSTMsgWindow w(QObject::tr("解析试题结构出错"), 2000);
        w.exec();
        return;
    }
    QDomElement root = doc.documentElement();
    if (root.tagName() == "q") {
        id = root.attribute("qid");
        subject = root.attribute("sub");
        grade = root.attribute("gr");
        term = root.attribute("tm");
        type = root.attribute("tp");
        answerType = root.attribute("at").toInt();
        difficulty = root.attribute("dif");
        importance = root.attribute("imp");
        time = root.attribute("ti");
        score = root.attribute("sc");
        QDomNode node;
        for (node = root.firstChild(); !node.isNull(); node = node.nextSibling()) {
            if (node.toElement().tagName() == "qb") {
                text = node.toElement().text().stripWhiteSpace();
            } else if (node.toElement().tagName() == "an") {
                answer = node.toElement().text().stripWhiteSpace();
            } else if (node.toElement().tagName() == "pr") {
                cueType = node.toElement().attribute("type").toInt();
                cue = node.toElement().text().stripWhiteSpace();
            } else if (node.toElement().tagName() == "desc") {
                detailType = node.toElement().attribute("type").toInt();
                detail = node.toElement().text().stripWhiteSpace();
            } else if (node.toElement().tagName() == "analyse") {
                parseType = node.toElement().attribute("type").toInt();
                parse = node.toElement().text().stripWhiteSpace();
            } else if (node.toElement().tagName() == "bls") {
                bloom = node.toElement().text().stripWhiteSpace();
            } else if (node.toElement().tagName() == "kps") {
                QDomElement e = node.toElement();
                QDomNode n = e.firstChild();
                int i = 0;
                while (!n.isNull()) {
                    if (n.toElement().tagName() == "kp") {
                        QDomElement k = n.toElement();
                        points[i].kpid = k.attribute("kpid");
                        points[i].name = k.attribute("name");
                        points[i].film = k.attribute("fs");
                        i++;
                        if (i == KNOWLEDGE_POINTS)
                            break;
                    }
                    n = n.nextSibling();
                }
            } else if (node.toElement().tagName() == "sst") {
                QDomElement e = node.toElement();
                QDomNode n = e.firstChild();
                while (!n.isNull()) {
                    if (n.toElement().tagName() == "item") {
                        QDomElement k = n.toElement();
                        similar.append(k.attribute("qid"));
                    }
                    n = n.nextSibling();
                }
            } else if (node.toElement().tagName() == "sts") {
                QDomElement e = node.toElement();
                QDomNode n = e.firstChild();
                while (!n.isNull()) {
                    if (n.toElement().tagName() == "st") {
                        QDomElement k = n.toElement();
                        strategies.append(k.attribute("name"));
                    }
                    n = n.nextSibling();
                }
            } else if (node.toElement().tagName() == "on") {
                only = node.toElement().text().stripWhiteSpace();
            }
        }
    } else {
        CSTMsgWindow w(QObject::tr("解析试题结构出错"), 2000);
        w.exec();
        return;
    }
}

// Splits an answer "1: a; 2: b" into its parts
void CSTRubric::formatAnswer(QStringList *list)
{
    if (answer.find(QRegExp("1 *:.*; *2 *:"), 0) != -1) {
        int i = answer.find(':');
        QString s = answer.right(answer.length() - i - 1);
        int n = 2;
        QString mark = QString("; *%1 *:").arg(n);
        i = s.find(QRegExp(mark));
        while (i != -1) {
            QString part = s.left(i);
            list->append(part.stripWhiteSpace());
            s = s.right(s.length() - i);
            i = s.find(':');
            s = s.right(s.length() - i - 1);
            n++;
            i = s.find(QRegExp(QString("; *%1 *:").arg(n)));
        }
        list->append(s.stripWhiteSpace());
    } else
        list->append(answer.stripWhiteSpace());
}

void CSTRubric::init()
{
    id = QString::null;
    text = QString::null;
    answer = QString::null;
    subject = QString::null;
    grade = QString::null;
    term = QString::null;
    type = QString::null;
    answerType = 0;
    bloom = QString::null;
    difficulty = QString::null;
    importance = QString::null;
    time = QString::null;
    score = QString::null;
    cueType = 0;
    cue = QString::null;
    parseType = 0;
    parse = QString::null;
    detailType = 0;
    detail = QString::null;
    similar.clear();
    strategies.clear();
    only = QString::null;
    for (int i = 0; i < KNOWLEDGE_POINTS; i++) {
        points[i].kpid = QString::null;
        points[i].name = QString::null;
        points[i].film = QString::null;
    }
}
