#include "msreadtest.h"
#include "mathsyncdriver.h"
#include "msglobal.h"
#include <qwidget.h>
#include <iostream>

MSReadTest::MSReadTest(QWidget *parent, const char *name)
    : QObject(parent, name)
{
    m_pDriver = 0;
    m_pDir = 0;
    m_pContentDir = 0;
    m_pTest = 0;
}

MSReadTest::~MSReadTest()
{
    if (m_pDriver) {
        delete m_pDriver;
        m_pDriver = 0;
    }
}

int MSReadTest::getSectionCount(MathContentDir *dir)
{
    int ret = 0;
    int count = dir->m_iCount;
    for (int i = 0; i < count; i++) {
        int mark = dir->m_mark.at(i);
        while (mark == 1) {
            count = m_pDir->m_iCount;
            if (m_pDriver->cdDir(i)) {
                m_pDir = m_pDriver->m_pDir;
                for (int j = 0; j < count; j++)
                    mark = m_pDir->getDirMark(j);
            }
        }
        if (mark == 2) {
            m_pDriver->cdDir(i);
            m_pDir = m_pDriver->m_pDir;
            ret = m_pDir->m_iCount;
            m_pDriver->backDir();
            break;
        }
    }
    m_pDriver->backDir();
    return ret;
}

// Not used (vendor)
int MSReadTest::getTestType(MathSyncDriver *driver, int index)
{
    if (driver->setReadTest(index))
        return driver->m_pTest->m_iType;
    return 0;
}

void MSReadTest::getDirNames(int count, QString *name)
{
    for (int i = 0; i < count; i++) {
        m_pDir = m_pDriver->m_pDir;
        name[i] = m_pDir->getDirName(i);
    }
}

int MSReadTest::getChapterNames(int count, QString *name)
{
    QString path = m_pDriver->getPath();
    qDebug("#######ChapterStr = " + path);
    if (count > 0) {
        for (int i = 0; i < count; i++) {
            m_pDir = m_pDriver->m_pDir;
            name[i] = m_pDir->getDirName(i);
        }
        return 1;
    }
    return 0;
}

// Neither is used (vendor)
void MSReadTest::getSectionNames(int count, QString *name)
{
    for (int i = 0; i < count; i++) {
        m_pDir = m_pDriver->m_pDir;
        name[i] = m_pDir->getDirName(i);
    }
}

void MSReadTest::getContentNames(int count, QString *name)
{
    for (int i = 0; i < count; i++) {
        m_pDir = m_pDriver->m_pDir;
        name[i] = m_pDir->getDirName(i);
    }
}

int MSReadTest::getContentCount(QString path)
{
    if (!m_pDriver)
        m_pDriver = new MathSyncDriver(path);
    int count = 0;
    if (m_pDriver->m_bOk) {
        m_pDir = m_pDriver->m_pDir;
        count = m_pDir->m_iCount;
        for (int i = 0; i < count; i++) {
            int mark = m_pDir->getDirMark(i);
            while (mark == 1) {
                count = m_pDir->m_iCount;
                if (m_pDriver->cdDir(i)) {
                    m_pDir = m_pDriver->m_pDir;
                    for (int j = 0; j < count; j++)
                        mark = m_pDir->getDirMark(j);
                }
            }
            if (mark == 2) {
                m_pDriver->cdDir(i);
                count = m_pDir->m_iCount;
                break;
            }
        }
    }
    return count;
}

int MSReadTest::getSectionDirCount(QString path)
{
    if (!m_pDriver)
        m_pDriver = new MathSyncDriver(path);
    int count = 0;
    if (m_pDriver->m_bOk) {
        m_pDir = m_pDriver->m_pDir;
        count = m_pDir->m_iCount;
        for (int i = 0; i < count; i++) {
            int mark = m_pDir->getDirMark(i);
            while (mark == 1) {
                count = m_pDir->m_iCount;
                if (m_pDriver->cdDir(i)) {
                    m_pDir = m_pDriver->m_pDir;
                    for (int j = 0; j < count; j++) {
                        mark = m_pDir->getDirMark(j);
                        if (mark == 2) {
                            m_pDriver->backDir();
                            return count;
                        }
                    }
                }
            }
            if (mark == 2)
                return count;
        }
    }
    return count;
}

int MSReadTest::getChapterDirCount(QString path)
{
    if (!m_pDriver)
        m_pDriver = new MathSyncDriver(path);
    if (!m_pDriver->m_bOk)
        return 0;
    m_pDir = m_pDriver->m_pDir;
    static int count = m_pDir->m_iCount;
    for (int i = 0; i < count; i++) {
        if (m_pDir->getDirMark(i) == 1) {
            count = m_pDir->m_iCount;
            if (m_pDriver->cdDir(i)) {
                m_pDir = m_pDriver->m_pDir;
                for (int j = 0; j < count; j++) {
                    if (m_pDir->getDirMark(j) == 1) {
                        count = m_pDir->m_iCount;
                        return count;
                    }
                }
            }
        }
    }
    return 0;
}

int MSReadTest::getFirstDirCount(QString path)
{
    if (!m_pDriver)
        m_pDriver = new MathSyncDriver(path);
    if (m_pDriver->m_bOk) {
        m_pDir = m_pDriver->m_pDir;
        for (int i = 0; i < m_pDir->m_iCount; i++) {
            if (m_pDir->getDirMark(i) == 1)
                return m_pDir->m_iCount;
        }
    }
    return 0;
}

QString MSReadTest::ignoreImg(QString text)
{
    QString ret = text;
    QString dots = "...";
    while (ret.find("<img") != -1) {
        int start = ret.find("<img");
        int end = ret.find("/>", start);
        ret = ret.replace(start, end - start + 2, dots);
    }
    return ret;
}

void MSReadTest::setCurrSubCatalog(QString path)
{
    MSGlobal::CurCatalogLoad = path;
    QString rest = path;
    int pos = rest.find("/");
    rest = rest.right(rest.length() - pos - 1);
    pos = rest.find("/");
    if (pos != -1)
        MSGlobal::CurPublisherName = rest.left(pos);
    rest = rest.right(rest.length() - pos - 1);
    pos = rest.find("/");
    if (pos != -1)
        MSGlobal::CurGradeName = rest.left(pos);
    rest = rest.right(rest.length() - pos - 1);
    pos = rest.find("/");
    if (pos != -1) {
        MSGlobal::CurChapterName = rest.left(pos);
        rest = rest.right(rest.length() - pos - 1);
        pos = rest.find("/");
        if (pos != -1)
            MSGlobal::CurNodeName = rest.left(pos);
        else
            MSGlobal::CurNodeName = rest.right(rest.length());
    } else {
        MSGlobal::CurChapterName = rest.right(rest.length());
    }
}

bool MSReadTest::openFirstContent(QString path)
{
    if (!m_pDriver)
        m_pDriver = new MathSyncDriver(path);
    if (!m_pDriver->m_bOk)
        return false;
    m_pDir = m_pDriver->m_pDir;
    static int count = m_pDir->m_iCount;
    for (int i = 0; i < count; i++) {
        int mark = m_pDir->getDirMark(i);
        while (mark == 1) {
            count = m_pDir->m_iCount;
            if (m_pDriver->cdDir(i)) {
                m_pDir = m_pDriver->m_pDir;
                for (int j = 0; j < count; j++)
                    mark = m_pDir->getDirMark(j);
            }
        }
        if (mark == 2) {
            m_pDriver->cdDir(i);
            setCurrSubCatalog(m_pDriver->m_strPath);
            m_pContentDir = m_pDriver->m_pContentDir;
            m_pDriver->backDir();
            return true;
        }
    }
    return true;
}

QString MSReadTest::readConfigTest(MathSyncDriver *driver, int index)
{
    if (driver->setReadConfigTest(index)) {
        MathConfigTestClass *test = driver->m_pConfigTest;
        QString text;
        text += test->getTestMain() + "<br/>";
        return text;
    }
    return QString::null;
}

QString MSReadTest::readTestSubject(MathSyncDriver *driver, int index)
{
    if (driver->setReadTest(index)) {
        MathTestClass *test = driver->m_pTest;
        QString text;
        text += test->getTestMain() + "<br/>";
        return text;
    }
    return QString::null;
}

QString MSReadTest::readTestSub(int index, int config, MathSyncDriver *driver)
{
    QString text = QString::null;
    if (config == -1) {
        text = ignoreImg(readTestSubject(driver, index));
    } else {
        if (!driver->setReadTest(index))
            return text;
        if (!driver->setReadConfigTest(config))
            return text;
        text += driver->m_pConfigTest->getTestMain() + "<br/>";
        text = ignoreImg(text);
    }
    return text;
}

QString MSReadTest::readWholeTest(int index)
{
    if (m_pDriver->setReadTest(index)) {
        m_pTest = m_pDriver->m_pTest;
        QString text;
        text += m_pTest->getTestMain() + "<br/>";
        text += m_pTest->getTestAnswer() + "<br/>";
        text += m_pTest->getTestParse() + "<br/>";
        text += QString(m_pTest->m_strKnow) + "<br/>";
        text += QString::number(m_pTest->m_iType) + "<br/>";
        text += QString::number(m_pTest->m_iScore) + "<br/>";
        text += QString(m_pTest->m_strLevel) + "<br/>";
        return text;
    }
    return QString::null;
}
