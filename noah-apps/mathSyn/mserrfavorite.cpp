#include <qpe/noahrootfs.h>
#include "mserrfavorite.h"
#include "msglobal.h"
#include <qfile.h>
#include <qtextstream.h>
#include <iostream>
#include <stdio.h>
#include <unistd.h>

int *MSErrFavorite::sublist = 0;
int MSErrFavorite::subcount = 0;
QString MSErrFavorite::m_currChapter = QString::null;
QString MSErrFavorite::m_currSection = QString::null;
MSErrFavorite::~MSErrFavorite()
{
    if (m_pErrList) {
        delete[] m_pErrList;
        m_pErrList = 0;
    }
}

void MSErrFavorite::load()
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

void MSErrFavorite::setSubFlag(int index, int sub, int value)
{
    QDomElement root = m_doc.documentElement();
    if (root.nodeName() == "savedocument") {
        QDomNode error = root.firstChild();
        while (!error.isNull() && error.isElement()) {
            if (error.nodeName() == "error") {
                QDomNode publish = error.firstChild();
                while (!publish.isNull() && publish.isElement()) {
                    if (publish.nodeName() == "publish"
                        && MSGlobal::CurPublisherName.compare(publish.toElement().attribute("publishName")) == 0) {
                        QDomNode grade = publish.firstChild();
                        while (!grade.isNull() && grade.isElement()) {
                            if (grade.nodeName() == "grade"
                                && MSGlobal::CurGradeName.compare(grade.toElement().attribute("gradeName")) == 0) {
                                QDomNode chapter = grade.firstChild();
                                while (!chapter.isNull() && chapter.isElement()) {
                                    if (chapter.nodeName() == "chapter"
                                        && m_currChapter.compare(chapter.toElement().attribute("chapterName")) == 0) {
                                        QDomNode section = chapter.firstChild();
                                        while (!section.isNull() && section.isElement()) {
                                            if (section.nodeName() == "section"
                                                && m_currSection.compare(section.toElement().attribute("sectionName")) == 0) {
                                                QDomNode item = section.firstChild();
                                                while (!item.isNull() && item.isElement()) {
                                                    if (item.nodeName() == "subNum" && item.toElement().attribute("index").toInt() == index) {
                                                        if (sub == 0)
                                                            item.toElement().setAttribute("subindex1", value);
                                                        else if (sub == 1)
                                                            item.toElement().setAttribute("subindex2", value);
                                                        if (item.toElement().attribute("subindex1").toInt() == 1
                                                            || item.toElement().attribute("subindex2").toInt() == 1)
                                                            item.toElement().setAttribute("flag", 1);
                                                        else
                                                            item.toElement().setAttribute("flag", 0);
                                                        break;
                                                    }
                                                    item = item.nextSibling();
                                                }
                                            }
                                            section = section.nextSibling();
                                        }
                                    }
                                    chapter = chapter.nextSibling();
                                }
                            }
                            grade = grade.nextSibling();
                        }
                    }
                    publish = publish.nextSibling();
                }
            }
            error = error.nextSibling();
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

int MSErrFavorite::saveDataToFile()
{
    if (QFile::exists(tr(m_strFile))) {
        QDomElement root = m_doc.documentElement();
        if (root.nodeName() == "savedocument") {
            bool hasError = false;
            bool hasPublish = false;
            bool hasGrade = false;
            QDomNode node = root.firstChild();
            while (!node.isNull() && node.isElement()) {
                if (node.nodeName() == "error") {
                    QDomNode publish = node.firstChild();
                    while (!publish.isNull() && publish.isElement()) {
                        if (publish.nodeName() == "publish"
                            && MSGlobal::CurPublisherName.compare(publish.toElement().attribute("publishName")) == 0) {
                            QDomNode grade = publish.firstChild();
                            while (!grade.isNull() && grade.isElement()) {
                                if (grade.nodeName() == "grade"
                                    && MSGlobal::CurGradeName.compare(grade.toElement().attribute("gradeName")) == 0) {
                                    createSubElement(grade);
                                    hasGrade = true;
                                    break;
                                }
                                grade = grade.nextSibling();
                            }
                            if (!hasGrade) {
                                QDomElement element = m_doc.createElement("grade");
                                publish.appendChild(element);
                                element.setAttribute("gradeName", MSGlobal::CurGradeName);
                                createSubElement(element);
                                hasPublish = true;
                                break;
                            }
                            hasPublish = true;
                        }
                        publish = publish.nextSibling();
                    }
                    if (!hasPublish) {
                        m_publish = m_doc.createElement("publish");
                        node.appendChild(m_publish);
                        m_publish.setAttribute("publishName", MSGlobal::CurPublisherName);
                        m_grade = m_doc.createElement("grade");
                        m_publish.appendChild(m_grade);
                        m_grade.setAttribute("gradeName", MSGlobal::CurGradeName);
                        createSubElement(m_grade);
                        hasError = true;
                        break;
                    }
                    hasError = true;
                }
                node = node.nextSibling();
            }
            if (!hasError) {
                m_error = m_doc.createElement("error");
                root.appendChild(m_error);
                m_publish = m_doc.createElement("publish");
                m_error.appendChild(m_publish);
                m_publish.setAttribute("publishName", MSGlobal::CurPublisherName);
                m_grade = m_doc.createElement("grade");
                m_publish.appendChild(m_grade);
                m_grade.setAttribute("gradeName", MSGlobal::CurGradeName);
                createSubElement(m_grade);
            }
        }
    } else {
        m_doc = QDomDocument("msxml");
        m_xml = m_doc.createProcessingInstruction("xml", "version=\"1.0\" encoding=\"unicode\"");
        m_root = m_doc.createElement("savedocument");
        m_error = m_doc.createElement("error");
        m_doc.appendChild(m_xml);
        m_doc.appendChild(m_root);
        m_root.appendChild(m_error);
        m_publish = m_doc.createElement("publish");
        m_error.appendChild(m_publish);
        m_publish.setAttribute("publishName", MSGlobal::CurPublisherName);
        m_grade = m_doc.createElement("grade");
        m_publish.appendChild(m_grade);
        m_grade.setAttribute("gradeName", MSGlobal::CurGradeName);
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

bool MSErrFavorite::isSectionCapture(const QString &name)
{
    bool ret = false;
    QDomElement root = m_doc.documentElement();
    if (root.nodeName() == "savedocument") {
        QDomNode error = root.firstChild();
        while (!error.isNull() && error.isElement()) {
            if (error.nodeName() == "error") {
                QDomNode publish = error.firstChild();
                while (!publish.isNull() && publish.isElement()) {
                    if (publish.nodeName() == "publish"
                        && MSGlobal::CurPublisherName.compare(publish.toElement().attribute("publishName")) == 0) {
                        QDomNode grade = publish.firstChild();
                        while (!grade.isNull() && grade.isElement()) {
                            if (grade.nodeName() == "grade"
                                && MSGlobal::CurGradeName.compare(grade.toElement().attribute("gradeName")) == 0) {
                                QDomNode chapter = grade.firstChild();
                                while (!chapter.isNull() && chapter.isElement()) {
                                    if (chapter.nodeName() == "chapter"
                                        && m_currChapter.compare(chapter.toElement().attribute("chapterName")) == 0) {
                                        QDomNode section = chapter.firstChild();
                                        while (!section.isNull() && section.isElement()) {
                                            if (section.nodeName() == "section"
                                                && name.compare(section.toElement().attribute("sectionName")) == 0) {
                                                QDomNodeList list = section.childNodes();
                                                QDomNode item = section.firstChild();
                                                while (!item.isNull() && item.isElement()) {
                                                    if (item.nodeName() == "subNum" && item.toElement().attribute("flag").toInt() == 1)
                                                        ret = true;
                                                    else
                                                        ret = false;
                                                    item = item.nextSibling();
                                                }
                                            }
                                            section = section.nextSibling();
                                        }
                                    }
                                    chapter = chapter.nextSibling();
                                }
                            }
                            grade = grade.nextSibling();
                        }
                    }
                    publish = publish.nextSibling();
                }
            }
            error = error.nextSibling();
        }
    }
    return ret;
}

void MSErrFavorite::getErrFavoritesSaveData(int index)
{
    m_iErrIndex = index;
    if (!saveDataToFile())
        showMSG(this, tr("错题保存失败!!!"), 10);
}

int MSErrFavorite::SaveERRData(int *list, int count)
{
    if (count > 0) {
        m_pErrList = new int[count];
        for (int i = 0; i < count; i++)
            m_pErrList[i] = list[i];
    }
    if (QFile::exists(tr(m_strFile))) {
        QDomElement root = m_doc.documentElement();
        if (root.nodeName() == "savedocument") {
            bool hasError = false;
            bool hasPublish = false;
            bool hasGrade = false;
            QDomNode node = root.firstChild();
            while (!node.isNull() && node.isElement()) {
                if (node.nodeName() == "error") {
                    QDomNode publish = node.firstChild();
                    while (!publish.isNull() && publish.isElement()) {
                        if (publish.nodeName() == "publish"
                            && MSGlobal::CurPublisherName.compare(publish.toElement().attribute("publishName")) == 0) {
                            QDomNode grade = publish.firstChild();
                            while (!grade.isNull() && grade.isElement()) {
                                if (grade.nodeName() == "grade"
                                    && MSGlobal::CurGradeName.compare(grade.toElement().attribute("gradeName")) == 0) {
                                    createSubElement(grade, count);
                                    hasGrade = true;
                                    break;
                                }
                                grade = grade.nextSibling();
                            }
                            if (!hasGrade) {
                                QDomElement element = m_doc.createElement("grade");
                                publish.appendChild(element);
                                element.setAttribute("gradeName", MSGlobal::CurGradeName);
                                createSubElement(element, count);
                                hasPublish = true;
                                break;
                            }
                            hasPublish = true;
                        }
                        publish = publish.nextSibling();
                    }
                    if (!hasPublish) {
                        m_publish = m_doc.createElement("publish");
                        node.appendChild(m_publish);
                        m_publish.setAttribute("publishName", MSGlobal::CurPublisherName);
                        m_grade = m_doc.createElement("grade");
                        m_publish.appendChild(m_grade);
                        m_grade.setAttribute("gradeName", MSGlobal::CurGradeName);
                        createSubElement(m_grade, count);
                        hasError = true;
                        break;
                    }
                    hasError = true;
                }
                node = node.nextSibling();
            }
            if (!hasError) {
                m_error = m_doc.createElement("error");
                root.appendChild(m_error);
                m_publish = m_doc.createElement("publish");
                m_error.appendChild(m_publish);
                m_publish.setAttribute("publishName", MSGlobal::CurPublisherName);
                m_grade = m_doc.createElement("grade");
                m_publish.appendChild(m_grade);
                m_grade.setAttribute("gradeName", MSGlobal::CurGradeName);
                createSubElement(m_grade, count);
            }
        }
    } else {
        m_doc = QDomDocument("msxml");
        m_xml = m_doc.createProcessingInstruction("xml", "version=\"1.0\" encoding=\"unicode\"");
        m_root = m_doc.createElement("savedocument");
        m_error = m_doc.createElement("error");
        m_doc.appendChild(m_xml);
        m_doc.appendChild(m_root);
        m_root.appendChild(m_error);
        m_publish = m_doc.createElement("publish");
        m_error.appendChild(m_publish);
        m_publish.setAttribute("publishName", MSGlobal::CurPublisherName);
        m_grade = m_doc.createElement("grade");
        m_publish.appendChild(m_grade);
        m_grade.setAttribute("gradeName", MSGlobal::CurGradeName);
        createSubElement(m_grade, count);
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

void MSErrFavorite::createSubElement(QDomNode parent)
{
    bool hasChapter = false;
    bool hasSection = false;
    bool hasItem = false;
    QDomNode chapter = parent.firstChild();
    while (!chapter.isNull() && chapter.isElement()) {
        if (chapter.nodeName() == "chapter"
            && MSGlobal::CurChapterName.compare(chapter.toElement().attribute("chapterName")) == 0) {
            QDomNode section = chapter.firstChild();
            while (!section.isNull() && section.isElement()) {
                if (section.nodeName() == "section"
                    && MSGlobal::CurNodeName.compare(section.toElement().attribute("sectionName")) == 0) {
                    QDomNode item = section.firstChild();
                    while (!item.isNull() && item.isElement()) {
                        if (item.nodeName() == "subNum" && m_iErrIndex == item.toElement().attribute("index").toInt()) {
                            item.toElement().setAttribute("flag", 0);
                            item.toElement().setAttribute("subindex1", 0);
                            item.toElement().setAttribute("subindex2", 0);
                            hasItem = true;
                            break;
                        }
                        item = item.nextSibling();
                    }
                    if (!hasItem && m_iErrIndex != -1) {
                        QDomElement element = m_doc.createElement("subNum");
                        section.appendChild(element);
                        element.setAttribute("index", m_iErrIndex);
                        element.setAttribute("flag", 0);
                        element.setAttribute("subindex1", 0);
                        element.setAttribute("subindex2", 0);
                    }
                    hasSection = true;
                }
                section = section.nextSibling();
            }
            if (!hasSection && m_iErrIndex != -1) {
                m_section = m_doc.createElement("section");
                chapter.appendChild(m_section);
                m_section.setAttribute("sectionName", MSGlobal::CurNodeName);
                QDomElement element = m_doc.createElement("subNum");
                m_section.appendChild(element);
                element.setAttribute("index", m_iErrIndex);
                element.setAttribute("flag", 0);
                element.setAttribute("subindex1", 0);
                element.setAttribute("subindex2", 0);
            }
            hasChapter = true;
        }
        chapter = chapter.nextSibling();
    }
    if (!hasChapter && m_iErrIndex != -1) {
        m_chapter = m_doc.createElement("chapter");
        parent.appendChild(m_chapter);
        m_chapter.setAttribute("chapterName", MSGlobal::CurChapterName);
        m_section = m_doc.createElement("section");
        m_chapter.appendChild(m_section);
        m_section.setAttribute("sectionName", MSGlobal::CurNodeName);
        QDomElement element = m_doc.createElement("subNum");
        m_section.appendChild(element);
        element.setAttribute("index", m_iErrIndex);
        element.setAttribute("flag", 0);
        element.setAttribute("subindex1", 0);
        element.setAttribute("subindex2", 0);
    }
}

void MSErrFavorite::createSubElement(QDomNode parent, int count)
{
    bool hasChapter = false;
    bool hasSection = false;
    QDomNode chapter = parent.firstChild();
    while (!chapter.isNull() && chapter.isElement()) {
        if (chapter.nodeName() == "chapter"
            && MSGlobal::CurChapterName.compare(chapter.toElement().attribute("chapterName")) == 0) {
            QDomNode section = chapter.firstChild();
            while (!section.isNull() && section.isElement()) {
                if (section.nodeName() == "section"
                    && MSGlobal::CurNodeName.compare(section.toElement().attribute("sectionName")) == 0) {
                    QDomNode item;
                    for (int i = 0; i < count; i++) {
                        bool hasItem = false;
                        item = section.firstChild();
                        while (!item.isNull() && item.isElement()) {
                            if (item.nodeName() == "subNum"
                                && m_pErrList[i] == item.toElement().attribute("index").toInt()) {
                                item.toElement().setAttribute("flag", 0);
                                item.toElement().setAttribute("subindex1", 0);
                                item.toElement().setAttribute("subindex2", 0);
                                hasItem = true;
                                break;
                            }
                            item = item.nextSibling();
                        }
                        if (!hasItem && m_pErrList[i] != -1) {
                            QDomElement element = m_doc.createElement("subNum");
                            section.appendChild(element);
                            element.setAttribute("index", m_pErrList[i]);
                            element.setAttribute("flag", 0);
                            element.setAttribute("subindex1", 0);
                            element.setAttribute("subindex2", 0);
                        }
                    }
                    hasSection = true;
                }
                section = section.nextSibling();
            }
            if (!hasSection) {
                m_section = m_doc.createElement("section");
                chapter.appendChild(m_section);
                m_section.setAttribute("sectionName", MSGlobal::CurNodeName);
                for (int i = 0; i < count; i++) {
                    QDomElement element = m_doc.createElement("subNum");
                    m_section.appendChild(element);
                    element.setAttribute("index", m_pErrList[i]);
                    element.setAttribute("flag", 0);
                    element.setAttribute("subindex1", 0);
                    element.setAttribute("subindex2", 0);
                }
            }
            hasChapter = true;
        }
        chapter = chapter.nextSibling();
    }
    if (!hasChapter) {
        m_chapter = m_doc.createElement("chapter");
        parent.appendChild(m_chapter);
        m_chapter.setAttribute("chapterName", MSGlobal::CurChapterName);
        m_section = m_doc.createElement("section");
        m_chapter.appendChild(m_section);
        m_section.setAttribute("sectionName", MSGlobal::CurNodeName);
        for (int i = 0; i < count; i++) {
            QDomElement element = m_doc.createElement("subNum");
            m_section.appendChild(element);
            element.setAttribute("index", m_pErrList[i]);
            element.setAttribute("flag", 0);
            element.setAttribute("subindex1", 0);
            element.setAttribute("subindex2", 0);
        }
    }
}

int MSErrFavorite::ReadDataFromFile()
{
    int ret = 0;
    int i = 0;
    QDomElement root = m_doc.documentElement();
    if (root.nodeName() == "savedocument") {
        QDomNode error = root.firstChild();
        while (!error.isNull() && error.isElement()) {
            if (error.nodeName() == "error") {
                QDomNode publish = error.firstChild();
                while (!publish.isNull() && publish.isElement()) {
                    if (publish.nodeName() == "publish"
                        && MSGlobal::CurPublisherName.compare(publish.toElement().attribute("publishName")) == 0) {
                        QDomNode grade = publish.firstChild();
                        while (!grade.isNull() && grade.isElement()) {
                            if (grade.nodeName() == "grade"
                                && MSGlobal::CurGradeName.compare(grade.toElement().attribute("gradeName")) == 0) {
                                QDomNode chapter = grade.firstChild();
                                while (!chapter.isNull() && chapter.isElement()) {
                                    if (chapter.nodeName() == "chapter"
                                        && m_currChapter.compare(chapter.toElement().attribute("chapterName")) == 0) {
                                        QDomNode section = chapter.firstChild();
                                        while (!section.isNull() && section.isElement()) {
                                            if (section.nodeName() == "section"
                                                && m_currSection.compare(section.toElement().attribute("sectionName")) == 0) {
                                                QDomNodeList list = section.childNodes();
                                                if (list.length() == 0) {
                                                    subcount = 0;
                                                    return ret;
                                                }
                                                sublist = new int[list.length()];
                                                for (uint n = 0; n < list.length(); n++)
                                                    sublist[n] = -1;
                                                QDomNode item = section.firstChild();
                                                while (!item.isNull() && item.isElement()) {
                                                    if (item.nodeName() == "subNum") {
                                                        if ((uint)subcount < list.length()) {
                                                            sublist[subcount] = list.item(i).toElement().attribute("index").toInt();
                                                            subcount++;
                                                        }
                                                        ret = 1;
                                                    }
                                                    item = item.nextSibling();
                                                    i++;
                                                }
                                            }
                                            section = section.nextSibling();
                                        }
                                    }
                                    chapter = chapter.nextSibling();
                                }
                            }
                            grade = grade.nextSibling();
                        }
                    }
                    publish = publish.nextSibling();
                }
            }
            error = error.nextSibling();
        }
    }
    return ret;
}

int MSErrFavorite::ReadDataFromFile(int index)
{
    QDomElement root = m_doc.documentElement();
    if (root.nodeName() == "savedocument") {
        QDomNode error = root.firstChild();
        while (!error.isNull() && error.isElement()) {
            if (error.nodeName() == "error") {
                QDomNode publish = error.firstChild();
                while (!publish.isNull() && publish.isElement()) {
                    if (publish.nodeName() == "publish"
                        && MSGlobal::CurPublisherName.compare(publish.toElement().attribute("publishName")) == 0) {
                        QDomNode grade = publish.firstChild();
                        while (!grade.isNull() && grade.isElement()) {
                            if (grade.nodeName() == "grade"
                                && MSGlobal::CurGradeName.compare(grade.toElement().attribute("gradeName")) == 0) {
                                QDomNode chapter = grade.firstChild();
                                while (!chapter.isNull() && chapter.isElement()) {
                                    if (chapter.nodeName() == "chapter"
                                        && m_currChapter.compare(chapter.toElement().attribute("chapterName")) == 0) {
                                        QDomNode section = chapter.firstChild();
                                        while (!section.isNull() && section.isElement()) {
                                            if (section.nodeName() == "section"
                                                && m_currSection.compare(section.toElement().attribute("sectionName")) == 0) {
                                                QDomNode item = section.firstChild();
                                                QDomNodeList list = section.childNodes();
                                                while (!item.isNull() && item.isElement()) {
                                                    if (item.nodeName() == "subNum") {
                                                        if ((uint)index <= list.length())
                                                            return list.item(index).toElement().attribute("index").toInt();
                                                    }
                                                    item = item.nextSibling();
                                                }
                                            }
                                            section = section.nextSibling();
                                        }
                                    }
                                    chapter = chapter.nextSibling();
                                }
                            }
                            grade = grade.nextSibling();
                        }
                    }
                    publish = publish.nextSibling();
                }
            }
            error = error.nextSibling();
        }
    }
    return 0;
}

int MSErrFavorite::searchIndexFromFile(int index)
{
    int ret = -1;
    QDomElement root = m_doc.documentElement();
    if (root.nodeName() == "savedocument") {
        QDomNode error = root.firstChild();
        while (!error.isNull() && error.isElement()) {
            if (error.nodeName() == "error") {
                QDomNode publish = error.firstChild();
                while (!publish.isNull() && publish.isElement()) {
                    if (publish.nodeName() == "publish"
                        && MSGlobal::CurPublisherName.compare(publish.toElement().attribute("publishName")) == 0) {
                        QDomNode grade = publish.firstChild();
                        while (!grade.isNull() && grade.isElement()) {
                            if (grade.nodeName() == "grade"
                                && MSGlobal::CurGradeName.compare(grade.toElement().attribute("gradeName")) == 0) {
                                QDomNode chapter = grade.firstChild();
                                while (!chapter.isNull() && chapter.isElement()) {
                                    if (chapter.nodeName() == "chapter"
                                        && m_currChapter.compare(chapter.toElement().attribute("chapterName")) == 0) {
                                        QDomNode section = chapter.firstChild();
                                        while (!section.isNull() && section.isElement()) {
                                            if (section.nodeName() == "section"
                                                && m_currSection.compare(section.toElement().attribute("sectionName")) == 0) {
                                                QDomNode item = section.firstChild();
                                                while (!item.isNull() && item.isElement()) {
                                                    if (item.nodeName() == "subNum") {
                                                        ret++;
                                                        if (item.toElement().attribute("index").toInt() == index)
                                                            return ret;
                                                    }
                                                    item = item.nextSibling();
                                                }
                                            }
                                            section = section.nextSibling();
                                        }
                                    }
                                    chapter = chapter.nextSibling();
                                }
                            }
                            grade = grade.nextSibling();
                        }
                    }
                    publish = publish.nextSibling();
                }
            }
            error = error.nextSibling();
        }
    }
    return ret;
}

int MSErrFavorite::getErrFavCount()
{
    int count = 0;
    QDomElement root = m_doc.documentElement();
    if (root.nodeName() == "savedocument") {
        QDomNode error = root.firstChild();
        while (!error.isNull() && error.isElement()) {
            if (error.nodeName() == "error") {
                QDomNode publish = error.firstChild();
                while (!publish.isNull() && publish.isElement()) {
                    if (publish.nodeName() == "publish"
                        && MSGlobal::CurPublisherName.compare(publish.toElement().attribute("publishName")) == 0) {
                        QDomNode grade = publish.firstChild();
                        while (!grade.isNull() && grade.isElement()) {
                            if (grade.nodeName() == "grade"
                                && MSGlobal::CurGradeName.compare(grade.toElement().attribute("gradeName")) == 0) {
                                QDomNode chapter = grade.firstChild();
                                while (!chapter.isNull() && chapter.isElement()) {
                                    if (chapter.nodeName() == "chapter") {
                                        QDomNode section = chapter.firstChild();
                                        while (!section.isNull() && section.isElement()) {
                                            if (section.nodeName() == "section") {
                                                QDomNode item = section.firstChild();
                                                while (!item.isNull() && item.isElement()) {
                                                    if (item.nodeName() == "subNum" && item.toElement().attribute("flag").toInt() != 1)
                                                        count++;
                                                    item = item.nextSibling();
                                                }
                                            }
                                            section = section.nextSibling();
                                        }
                                    }
                                    chapter = chapter.nextSibling();
                                }
                            }
                            grade = grade.nextSibling();
                        }
                    }
                    publish = publish.nextSibling();
                }
            }
            error = error.nextSibling();
        }
    }
    return count;
}

int MSErrFavorite::getErrCurrCount(QString name)
{
    int count = -1;
    QDomElement root = m_doc.documentElement();
    if (root.nodeName() == "savedocument") {
        QDomNode error = root.firstChild();
        while (!error.isNull() && error.isElement()) {
            if (error.nodeName() == "error") {
                QDomNode publish = error.firstChild();
                while (!publish.isNull() && publish.isElement()) {
                    if (publish.nodeName() == "publish"
                        && MSGlobal::CurPublisherName.compare(publish.toElement().attribute("publishName")) == 0) {
                        QDomNode grade = publish.firstChild();
                        while (!grade.isNull() && grade.isElement()) {
                            if (grade.nodeName() == "grade"
                                && MSGlobal::CurGradeName.compare(grade.toElement().attribute("gradeName")) == 0) {
                                QDomNode chapter = grade.firstChild();
                                while (!chapter.isNull() && chapter.isElement()) {
                                    if (chapter.nodeName() == "chapter"
                                        && m_currChapter.compare(chapter.toElement().attribute("chapterName")) == 0) {
                                        QDomNode section = chapter.firstChild();
                                        while (!section.isNull() && section.isElement()) {
                                            if (section.nodeName() == "section"
                                                && name.compare(section.toElement().attribute("sectionName")) == 0) {
                                                count = 0;
                                                QDomNode item = section.firstChild();
                                                while (!item.isNull() && item.isElement()) {
                                                    if (item.nodeName() == "subNum" && item.toElement().attribute("flag").toInt() != 1)
                                                        count++;
                                                    item = item.nextSibling();
                                                }
                                            }
                                            section = section.nextSibling();
                                        }
                                    }
                                    chapter = chapter.nextSibling();
                                }
                            }
                            grade = grade.nextSibling();
                        }
                    }
                    publish = publish.nextSibling();
                }
            }
            error = error.nextSibling();
        }
    }
    return count;
}

int MSErrFavorite::clearCurrSection()
{
    QDomElement root = m_doc.documentElement();
    if (root.nodeName() == "savedocument") {
        QDomNode error = root.firstChild();
        while (!error.isNull() && error.isElement()) {
            if (error.nodeName() == "error") {
                QDomNode publish = error.firstChild();
                while (!publish.isNull() && publish.isElement()) {
                    if (publish.nodeName() == "publish"
                        && MSGlobal::CurPublisherName.compare(publish.toElement().attribute("publishName")) == 0) {
                        QDomNode grade = publish.firstChild();
                        while (!grade.isNull() && grade.isElement()) {
                            if (grade.nodeName() == "grade"
                                && MSGlobal::CurGradeName.compare(grade.toElement().attribute("gradeName")) == 0) {
                                QDomNode chapter = grade.firstChild();
                                while (!chapter.isNull() && chapter.isElement()) {
                                    if (chapter.nodeName() == "chapter"
                                        && m_currChapter.compare(chapter.toElement().attribute("chapterName")) == 0) {
                                        QDomNode section = chapter.firstChild();
                                        while (!section.isNull() && section.isElement()) {
                                            if (section.nodeName() == "section"
                                                && m_currSection.compare(section.toElement().attribute("sectionName")) == 0) {
                                                chapter.removeChild(section);
                                                m_section = m_doc.createElement("section");
                                                chapter.appendChild(m_section);
                                                m_section.setAttribute("sectionName", m_currSection);
                                                break;
                                            }
                                            section = section.nextSibling();
                                        }
                                    }
                                    chapter = chapter.nextSibling();
                                }
                            }
                            grade = grade.nextSibling();
                        }
                    }
                    publish = publish.nextSibling();
                }
            }
            error = error.nextSibling();
        }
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

MSErrFavorite::MSErrFavorite(QWidget *parent, char *name, WFlags f)
    : QWidget(parent, name, f)
{
    m_iErrIndex = -1;
    m_iSub1 = 0;
    m_iSub2 = 0;
    m_pErrList = 0;
    m_strFile = QString(SETTINGS_PATH) + "favfile.xml";
    load();
}

bool MSErrFavorite::isSubCapture(int index)
{
    QDomElement root = m_doc.documentElement();
    if (root.nodeName() == "savedocument") {
        QDomNode error = root.firstChild();
        while (!error.isNull() && error.isElement()) {
            if (error.nodeName() == "error") {
                QDomNode publish = error.firstChild();
                while (!publish.isNull() && publish.isElement()) {
                    if (publish.nodeName() == "publish"
                        && MSGlobal::CurPublisherName.compare(publish.toElement().attribute("publishName")) == 0) {
                        QDomNode grade = publish.firstChild();
                        while (!grade.isNull() && grade.isElement()) {
                            if (grade.nodeName() == "grade"
                                && MSGlobal::CurGradeName.compare(grade.toElement().attribute("gradeName")) == 0) {
                                QDomNode chapter = grade.firstChild();
                                while (!chapter.isNull() && chapter.isElement()) {
                                    if (chapter.nodeName() == "chapter"
                                        && m_currChapter.compare(chapter.toElement().attribute("chapterName")) == 0) {
                                        QDomNode section = chapter.firstChild();
                                        while (!section.isNull() && section.isElement()) {
                                            if (section.nodeName() == "section"
                                                && m_currSection.compare(section.toElement().attribute("sectionName")) == 0) {
                                                QDomNodeList list = section.childNodes();
                                                if ((uint)index < list.length()) {
                                                    if (list.item(index).nodeName() == "subNum") {
                                                        int flag = list.item(index).toElement().attribute("flag").toInt();
                                                        m_iSub1 = list.item(index).toElement().attribute("subindex1").toInt();
                                                        m_iSub2 = list.item(index).toElement().attribute("subindex2").toInt();
                                                        return flag == 1;
                                                    }
                                                }
                                            }
                                            section = section.nextSibling();
                                        }
                                    }
                                    chapter = chapter.nextSibling();
                                }
                            }
                            grade = grade.nextSibling();
                        }
                    }
                    publish = publish.nextSibling();
                }
            }
            error = error.nextSibling();
        }
    }
    return false;
}
