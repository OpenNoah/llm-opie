#include <qpe/noahrootfs.h>
#include "msfavorites.h"
#include "msglobal.h"
#include "mathsyncdriver.h"
#include <qfile.h>
#include <qtextstream.h>
#include <iostream>
#include <stdio.h>
#include <unistd.h>

int *MSFavorites::subLabel = 0;
int MSFavorites::labelcount = 0;
int *MSFavorites::accordNum = 0;
int *MSFavorites::accordFlag = 0;
int MSFavorites::accordCount = 0;
QString MSFavorites::ChapterName = QString::null;
MSFavorites::~MSFavorites()
{
    m_items.clear();
    if (subLabel) {
        delete[] subLabel;
        subLabel = 0;
    }
}

void MSFavorites::load()
{
    QFile file(tr(m_strFile.latin1()));
    if (QFile::exists(tr(m_strFile.latin1()))) {
        if (!file.open(IO_ReadWrite))
            close();
        if (!m_doc.setContent(&file))
            file.close();
        file.close();
    }
}

void MSFavorites::sort(int *list, int count)
{
    int i, j;
    for (i = 0; i < count - 1; i++) {
        int max = i;
        for (j = i; j < count; j++) {
            if (list[j] > list[max])
                max = j;
        }
        int tmp = list[i];
        list[i] = list[max];
        list[max] = tmp;
    }
}

void MSFavorites::getFavoritesSaveData(int &test, int config)
{
    if (m_pDriver)
        m_strSavePath = m_pDriver->getPath();
    m_strSaveLabel = getLabelString();
    m_iSaveTest = test;
    m_iSaveConfig = config;
    if (!saveDataToFile())
        showMSG(this, tr("收藏题目失败!!!"), 10);
}

QString MSFavorites::getLabelString()
{
    QString label = "";
    if (subLabel) {
        for (int i = 0; i < labelcount; i++)
            label = label + QString::number(subLabel[i]) + " ";
    }
    return label;
}

void MSFavorites::createSubElement(QDomNode parent)
{
    QDomNode subject = parent.firstChild();
    while (!subject.isNull()) {
        if (subject.isElement() && subject.nodeName() == "subject") {
            QDomNode item = subject.firstChild();
            while (!item.isNull() && item.isElement()) {
                if (item.nodeName() == "package" && m_strSavePath.compare(item.toElement().text()) == 0) {
                    item = item.nextSibling();
                    if (!item.isNull() && item.isElement()) {
                        if (item.nodeName() == "subjectNum" && m_iSaveTest == item.toElement().text().toInt()
                            && m_iSaveConfig == item.toElement().attribute("flag").toInt()) {
                            showMSG(this, tr("此题已收藏！"), 0);
                            return;
                        }
                    }
                }
                item = item.nextSibling();
            }
        }
        subject = subject.nextSibling();
    }
    QDomElement element = m_doc.createElement("subject");
    parent.appendChild(element);
    QDomElement package = m_doc.createElement("package");
    QDomText packageText = m_doc.createTextNode(m_strSavePath);
    QDomElement number = m_doc.createElement("subjectNum");
    QDomText numberText = m_doc.createTextNode(QString::number(m_iSaveTest));
    QDomElement label = m_doc.createElement("label");
    QDomText labelText = m_doc.createTextNode(m_strSaveLabel);
    element.appendChild(package);
    package.appendChild(packageText);
    element.appendChild(number);
    number.appendChild(numberText);
    number.setAttribute("flag", m_iSaveConfig);
    element.appendChild(label);
    label.appendChild(labelText);
}

int MSFavorites::ReadDataFromFile()
{
    m_items.clear();
    int ret = 0;
    QDomElement root = m_doc.documentElement();
    if (root.nodeName() == "savedocument") {
        QDomNode node = root.firstChild();
        while (!node.isNull() && node.isElement()) {
            if (node.nodeName() == "favorites") {
                QDomNode publish = node.firstChild();
                while (!publish.isNull() && publish.isElement()) {
                    if (publish.nodeName() == "publish"
                        && MSGlobal::CurPublisherName.compare(publish.toElement().attribute("publishName")) == 0) {
                        QDomNode grade = publish.firstChild();
                        while (!grade.isNull() && grade.isElement()) {
                        if (grade.nodeName() == "grade"
                            && MSGlobal::CurGradeName.compare(grade.toElement().attribute("no")) == 0) {
                                QDomNode subject = grade.firstChild();
                                while (!subject.isNull()) {
                                    if (subject.isElement() && subject.nodeName() == "subject") {
                                        QDomNode item = subject.firstChild();
                                        while (!item.isNull()) {
                                            if (item.isElement() && item.nodeName() == "package") {
                                                m_item.m_strPath = item.toElement().text();
                                            } else if (item.isElement() && item.nodeName() == "subjectNum") {
                                                m_item.m_iConfig = item.toElement().attribute("flag").toInt();
                                                m_item.m_iTest = item.toElement().text().toInt();
                                            } else if (item.isElement() && item.nodeName() == "label") {
                                                m_item.m_strLabel = tr(item.toElement().text());
                                            }
                                            item = item.nextSibling();
                                        }
                                        m_items.append(&m_item);
                                    }
                                    subject = subject.nextSibling();
                                }
                            }
                            grade = grade.nextSibling();
                        }
                        ret = 1;
                    }
                    publish = publish.nextSibling();
                }
            }
            node = node.nextSibling();
        }
    }
    return ret;
}

void MSFavorites::removeFavoritesSub(int *list, int count)
{
    DeleteDataFromFile(list, count);
}

favSubject MSFavorites::ReadDataFromFile(int index)
{
    favSubject ret;
    QDomElement root = m_doc.documentElement();
    if (root.nodeName() == "savedocument") {
        QDomNode node = root.firstChild();
        while (!node.isNull() && node.isElement()) {
            QDomElement element = node.toElement();
            if (element.tagName() == "favorites") {
                QDomNode publish = element.firstChild();
                while (!publish.isNull() && publish.isElement()) {
                    if (publish.nodeName() == "publish"
                        && MSGlobal::CurPublisherName.compare(publish.toElement().attribute("publishName")) == 0) {
                        QDomNode grade = publish.firstChild();
                        while (!grade.isNull() && grade.isElement()) {
                        if (grade.nodeName() == "grade"
                            && MSGlobal::CurGradeName.compare(grade.toElement().attribute("no")) == 0) {
                                QDomNode subject = grade.firstChild();
                                int i = getRightIndex(index, grade);
                                while (i > 0) {
                                    subject = subject.nextSibling();
                                    i--;
                                }
                                while (!subject.isNull()) {
                                    if (subject.isElement() && subject.nodeName() == "subject") {
                                        QDomNode item = subject.firstChild();
                                        if (!item.isNull()) {
                                            if (item.isElement() && item.nodeName() == "package") {
                                                ret.m_strPath = item.toElement().text();
                                                item = item.nextSibling();
                                                ret.m_iConfig = item.toElement().attribute("flag").toInt();
                                                ret.m_iTest = item.toElement().text().toInt();
                                                item = item.nextSibling();
                                                ret.m_strLabel = tr(item.toElement().text());
                                                return ret;
                                            }
                                        }
                                    }
                                    subject = subject.nextSibling();
                                }
                            }
                            grade = grade.nextSibling();
                        }
                    }
                    publish = publish.nextSibling();
                }
            }
            node = node.nextSibling();
        }
    }
    return ret;
}

int MSFavorites::getRightIndex(int index, QDomNode parent)
{
    QDomNode subject = parent.firstChild();
    int ret = 0;
    int count = 0;
    if (m_strSection != 0) {
        while (!subject.isNull() && subject.isElement() && subject.nodeName() == "subject") {
            QDomNode item = subject.firstChild();
            while (!item.isNull() && item.isElement()) {
                if (item.nodeName() == "package") {
                    QString text = item.toElement().text();
                    if (text.find(m_strSection) > 0 && text.find(ChapterName) > 0) {
                        if (count == index)
                            return ret;
                        count++;
                    }
                }
                item = item.nextSibling();
            }
            ret++;
            subject = subject.nextSibling();
        }
    } else if (m_iErrorType >= 1 && m_iErrorType <= 6) {
        while (!subject.isNull() && subject.isElement() && subject.nodeName() == "subject") {
            QDomNode item = subject.firstChild();
            while (!item.isNull() && item.isElement()) {
                if (item.nodeName() == "label") {
                    QString text = item.toElement().text();
                    if (text.find(QString::number(m_iErrorType)) >= 0) {
                        if (count == index)
                            return ret;
                        count++;
                    }
                }
                item = item.nextSibling();
            }
            ret++;
            subject = subject.nextSibling();
        }
    }
    return -1;
}

int MSFavorites::getPathIndex(const QString &path, int index)
{
    int ret = 0;
    int count = 0;
    QDomElement root = m_doc.documentElement();
    if (root.nodeName() == "savedocument") {
        QDomNode node = root.firstChild();
        while (!node.isNull() && node.isElement()) {
            QDomElement element = node.toElement();
            if (element.tagName() == "favorites") {
                QDomNode publish = element.firstChild();
                while (!publish.isNull() && publish.isElement()) {
                    if (publish.nodeName() == "publish"
                        && MSGlobal::CurPublisherName.compare(publish.toElement().attribute("publishName")) == 0) {
                        QDomNode grade = publish.firstChild();
                        while (!grade.isNull() && grade.isElement() && grade.nodeName() == "grade") {
                        if (MSGlobal::CurGradeName.compare(grade.toElement().attribute("no")) == 0) {
                                QDomNodeList list = grade.childNodes();
                                QDomNode subject = grade.firstChild();
                                while (!subject.isNull()) {
                                    if (subject.isElement() && subject.nodeName() == "subject") {
                                        QDomNode item = subject.firstChild();
                                        while (!item.isNull() && item.isElement()) {
                                            QString text = item.toElement().text();
                                            if (item.nodeName() == "package" && text.find(path) >= 0) {
                                                if (count == index)
                                                    return ret;
                                                count++;
                                            }
                                            item = item.nextSibling();
                                        }
                                    }
                                    ret++;
                                    subject = subject.nextSibling();
                                }
                            }
                            grade = grade.nextSibling();
                        }
                    }
                    publish = publish.nextSibling();
                }
            }
            node = node.nextSibling();
        }
    }
    return -1;
}

void MSFavorites::DeleteDataFromFile(int *list, int count)
{
    QDomElement root = m_doc.documentElement();
    if (root.nodeName() == "savedocument") {
        QDomNode node = root.firstChild();
        while (!node.isNull() && node.isElement()) {
            QDomElement element = node.toElement();
            if (element.tagName() == "favorites") {
                QDomNode publish = element.firstChild();
                while (!publish.isNull() && publish.isElement()) {
                    if (publish.nodeName() == "publish"
                        && MSGlobal::CurPublisherName.compare(publish.toElement().attribute("publishName")) == 0) {
                        QDomNode grade = publish.firstChild();
                        while (!grade.isNull() && grade.isElement() && grade.nodeName() == "grade") {
                        if (MSGlobal::CurGradeName.compare(grade.toElement().attribute("no")) == 0) {
                                int sorted[count];
                                for (int i = 0; i < count; i++)
                                    sorted[i] = list[i];
                                sort(sorted, count);
                                for (int i = 0; i < count; i++) {
                                    QDomNodeList children = grade.childNodes();
                                    if (sorted[i] <= children.length()) {
                                        grade.removeChild(children.item(sorted[i]));
                                    }
                                }
                            }
                            grade = grade.nextSibling();
                        }
                    }
                    publish = publish.nextSibling();
                }
            }
            node = node.nextSibling();
        }
    }
    if (m_iErrorType != -1) {
        getValidSubList(m_iErrorType);
    } else {
        if (!m_strSection.isNull()) {
            getValidSubList(m_strSection);
        }
    }
    FILE *fp = fopen(NOAH_PATH_C(m_strFile), "w+");
    if (fp) {
        QTextStream stream(fp, IO_WriteOnly);
        stream.setEncoding(QTextStream::Latin1);
        m_doc.save(stream, 4);
#ifndef __mips__
        stream.unsetDevice();   // RE: vendor: the stream still writes to fp when it ends, after fclose()
#endif
        fclose(fp);
    } else {
        if (QFile::exists(tr(m_strFile)))
            QFile::remove(tr(m_strFile));
    }
#ifndef NOAH_NO_SYNC     // the device's flash
    sync();
#endif
}

void MSFavorites::getValidSubList(const QString &section)
{
    accordCount = 0;
    if (accordNum) {
        delete[] accordNum;
        accordNum = 0;
    }
    if (accordFlag) {
        delete[] accordFlag;
        accordFlag = 0;
    }
    QDomElement root = m_doc.documentElement();
    if (root.nodeName() == "savedocument") {
        int index = 0;
        QDomNode node = root.firstChild();
        while (!node.isNull() && node.isElement()) {
            QDomElement element = node.toElement();
            if (element.tagName() == "favorites") {
                QDomNode publish = element.firstChild();
                while (!publish.isNull() && publish.isElement()) {
                    if (publish.nodeName() == "publish"
                        && MSGlobal::CurPublisherName.compare(publish.toElement().attribute("publishName")) == 0) {
                        QDomNode grade = publish.firstChild();
                        while (!grade.isNull() && grade.isElement()) {
                        if (grade.nodeName() == "grade"
                            && MSGlobal::CurGradeName.compare(grade.toElement().attribute("no")) == 0) {
                                QDomNodeList list = grade.childNodes();
                                if (list.length() == 0) {
                                    accordCount = 0;
                                    return;
                                }
                                accordNum = new int[list.length()];
                                accordFlag = new int[list.length()];
                                for (uint i = 0; i < list.length(); i++) {
                                    accordNum[i] = -1;
                                    accordFlag[i] = -1;
                                }
                                QDomNode subject = grade.firstChild();
                                while (!subject.isNull()) {
                                    if (subject.isElement() && subject.nodeName() == "subject") {
                                        QDomNode item = subject.firstChild();
                                        while (!item.isNull()) {
                                            if (item.isElement() && item.nodeName() == "package") {
                                                QString text = item.toElement().text();
                                                if (text.find(section) > 0 && text.find(ChapterName) > 0) {
                                                    accordNum[accordCount] = index;
                                                    accordFlag[accordCount] = item.nextSibling().toElement().attribute("flag").toInt();
                                                    accordCount++;
                                                }
                                            }
                                            item = item.nextSibling();
                                        }
                                    }
                                    index++;
                                    subject = subject.nextSibling();
                                }
                            }
                            grade = grade.nextSibling();
                        }
                    }
                    publish = publish.nextSibling();
                }
            }
            node = node.nextSibling();
        }
    }
}

void MSFavorites::getValidSubList(const int &type)
{
    accordCount = 0;
    if (accordNum) {
        delete[] accordNum;
        accordNum = 0;
    }
    if (accordFlag) {
        delete[] accordFlag;
        accordFlag = 0;
    }
    QDomElement root = m_doc.documentElement();
    if (root.nodeName() == "savedocument") {
        int index = 0;
        QDomNode node = root.firstChild();
        while (!node.isNull() && node.isElement()) {
            QDomElement element = node.toElement();
            if (element.tagName() == "favorites") {
                QDomNode publish = element.firstChild();
                while (!publish.isNull() && publish.isElement()) {
                    if (publish.nodeName() == "publish"
                        && MSGlobal::CurPublisherName.compare(publish.toElement().attribute("publishName")) == 0) {
                        QDomNode grade = publish.firstChild();
                        while (!grade.isNull() && grade.isElement() && grade.nodeName() == "grade") {
                        if (MSGlobal::CurGradeName.compare(grade.toElement().attribute("no")) == 0) {
                                QDomNodeList list = grade.childNodes();
                                if (list.length() == 0) {
                                    accordCount = 0;
                                    return;
                                }
                                accordNum = new int[list.length()];
                                accordFlag = new int[list.length()];
                                for (int i = 0; i < list.length(); i++) {
                                    accordNum[i] = -1;
                                    accordFlag[i] = -1;
                                }
                                QDomNode subject = grade.firstChild();
                                while (!subject.isNull()) {
                                    if (subject.isElement() && subject.nodeName() == "subject") {
                                        QDomNode item = subject.firstChild();
                                        while (!item.isNull()) {
                                            if (item.isElement() && item.nodeName() == "label") {
                                                QString text = item.toElement().text();
                                                if (text.find(QString::number(type)) >= 0) {
                                                    accordNum[accordCount] = index;
                                                    accordFlag[accordCount] = item.previousSibling().toElement().attribute("flag").toInt();
                                                    accordCount++;
                                                }
                                            }
                                            item = item.nextSibling();
                                        }
                                    }
                                    index++;
                                    subject = subject.nextSibling();
                                }
                            }
                            grade = grade.nextSibling();
                        }
                    }
                    publish = publish.nextSibling();
                }
            }
            node = node.nextSibling();
        }
    }
}

int MSFavorites::getLabelIndex(int label, int index)
{
    std::cout << "labelNum = " << label << " ; index = " << index << std::endl;
    int ret = 0;
    int count = 0;
    QDomElement root = m_doc.documentElement();
    if (root.nodeName() == "savedocument") {
        QDomNode node = root.firstChild();
        while (!node.isNull() && node.isElement()) {
            QDomElement element = node.toElement();
            if (element.tagName() == "favorites") {
                QDomNode publish = element.firstChild();
                while (!publish.isNull() && publish.isElement()) {
                    if (publish.nodeName() == "publish"
                        && MSGlobal::CurPublisherName.compare(publish.toElement().attribute("publishName")) == 0) {
                        QDomNode grade = publish.firstChild();
                        while (!grade.isNull() && grade.isElement() && grade.nodeName() == "grade") {
                        if (MSGlobal::CurGradeName.compare(grade.toElement().attribute("no")) == 0) {
                                QDomNodeList list = grade.childNodes();
                                QDomNode subject = grade.firstChild();
                                while (!subject.isNull()) {
                                    if (subject.isElement() && subject.nodeName() == "subject") {
                                        QDomNode item = subject.firstChild();
                                        while (!item.isNull()) {
                                            if (item.isElement() && item.nodeName() == "label") {
                                                QString text = item.toElement().text();
                                                if (text.find(QString::number(label)) >= 0) {
                                                    if (count == index)
                                                        return ret;
                                                    count++;
                                                }
                                            }
                                            item = item.nextSibling();
                                        }
                                    }
                                    ret++;
                                    subject = subject.nextSibling();
                                }
                            }
                            grade = grade.nextSibling();
                        }
                    }
                    publish = publish.nextSibling();
                }
            }
            node = node.nextSibling();
        }
    }
    return -1;
}

void MSFavorites::LabelToFav(int *list, int count)
{
    labelcount = count;
    subLabel = new int[count];
    for (int i = 0; i < count; i++)
        subLabel[i] = list[i];
}

int MSFavorites::saveDataToFile()
{
    if (QFile::exists(tr(m_strFile))) {
        QDomElement root = m_doc.documentElement();
        if (root.nodeName() == "savedocument") {
            bool hasFavorites = false;
            bool hasPublish = false;
            bool hasGrade = false;
            QDomNode node = root.firstChild();
            while (!node.isNull() && node.isElement()) {
                if (node.nodeName() == "favorites") {
                    QDomNode publish = node.firstChild();
                    while (!publish.isNull() && publish.isElement()) {
                        if (publish.nodeName() == "publish") {
                            if (MSGlobal::CurPublisherName.compare(publish.toElement().attribute("publishName")) == 0) {
                                QDomNode grade = publish.firstChild();
                                while (!grade.isNull()) {
                                    if (grade.isElement() && grade.nodeName() == "grade") {
                                        QDomElement element = grade.toElement();
                                        if (MSGlobal::CurGradeName.compare(element.attribute("no")) == 0) {
                                            hasGrade = true;
                                            createSubElement(grade);
                                        }
                                    }
                                    grade = grade.nextSibling();
                                }
                                if (!hasGrade) {
                                    QDomElement element = m_doc.createElement("grade");
                                    publish.appendChild(element);
                                    element.setAttribute("no", MSGlobal::CurGradeName);
                                    createSubElement(element);
                                }
                                hasPublish = true;
                            }
                        }
                        publish = publish.nextSibling();
                    }
                    if (!hasPublish) {
                        QDomElement element = m_doc.createElement("publish");
                        node.appendChild(element);
                        element.setAttribute("publishName", MSGlobal::CurPublisherName);
                        m_grade = m_doc.createElement("grade");
                        element.appendChild(m_grade);
                        m_grade.setAttribute("no", MSGlobal::CurGradeName);
                        createSubElement(m_grade);
                    }
                    hasFavorites = true;
                }
                node = node.nextSibling();
            }
            if (!hasFavorites) {
                QDomElement element = m_doc.createElement("favorites");
                root.appendChild(element);
                m_publish = m_doc.createElement("publish");
                element.appendChild(m_publish);
                m_publish.setAttribute("publishName", MSGlobal::CurPublisherName);
                m_grade = m_doc.createElement("grade");
                m_publish.appendChild(m_grade);
                m_grade.setAttribute("no", MSGlobal::CurGradeName);
                createSubElement(m_grade);
            }
        }
    } else {
        QDomDocument doc("msxml");
        m_doc = m_doc = doc;
        m_xml = m_doc.createProcessingInstruction("xml", "version=\"1.0\" encoding=\"unicode\"");
        m_root = m_doc.createElement("savedocument");
        m_favorites = m_doc.createElement("favorites");
        m_doc.appendChild(m_xml);
        m_doc.appendChild(m_root);
        m_root.appendChild(m_favorites);
        m_publish = m_doc.createElement("publish");
        m_favorites.appendChild(m_publish);
        m_publish.setAttribute("publishName", MSGlobal::CurPublisherName);
        m_grade = m_doc.createElement("grade");
        m_publish.appendChild(m_grade);
        m_grade.setAttribute("no", MSGlobal::CurGradeName);
        createSubElement(m_grade);
    }
    int ret;
    FILE *fp = fopen(NOAH_PATH_C(m_strFile), "w+");
    if (fp) {
        QTextStream stream(fp, IO_WriteOnly);
        stream.setEncoding(QTextStream::Latin1);
        m_doc.save(stream, 4);
#ifndef __mips__
        stream.unsetDevice();   // RE: vendor: the stream still writes to fp when it ends, after fclose()
#endif
        fclose(fp);
        ret = 1;
    } else {
        if (QFile::exists(tr(m_strFile)))
            QFile::remove(tr(m_strFile));
        ret = 0;
    }
#ifndef NOAH_NO_SYNC     // the device's flash
    sync();
#endif
    return ret;
}

MSFavorites::MSFavorites(QWidget *parent, char *name, WFlags f)
    : QWidget(parent, name, f)
{
    m_strSavePath = QString::null;
    m_strSaveLabel = QString::null;
    m_strSection = QString::null;
    m_iSaveTest = -1;
    m_iSaveConfig = -1;
    m_iErrorType = -1;
    m_strFile = QString(SETTINGS_PATH) + "favfile.xml";
    m_iReserved = -1;
    load();
}
