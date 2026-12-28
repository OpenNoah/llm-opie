#include "mathsyncdriver.h"
#include <qapplication.h>
#include <qcstring.h>
#include <qdatastream.h>
#include <qdatetime.h>
#include <qdir.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qfont.h>
#include <qfontmetrics.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <iostream>
#include <qpe/noahrootfs.h>
#include <qpe/noahfileops.h>

char *pEngCodeRefBuff = 0;
char *pChnCodeRefBuff = 0;
char *pExtraCodeBuff = 0;
ExtractStruct extractstruct;
MathSyncDriver *m_pMathSyncDriver = 0;
#ifdef NOAH_HOST_PORT
// Files of this process only: another copy, or another program, has its own
static const QString &tmpPrefix()
{
    static bool made = noahMakeDirs("/tmp/mathSyn") == 0;
    static QString prefix = noahUnpackBase("/tmp/mathSyn/");
    (void)made;
    return prefix;
}

static QString tmpFileName()
{
    static int number = 0;
    return tmpPrefix() + QString::number(++number);
}
#endif
int MathSyncDriver::iDirDepth = 0;

static const unsigned char s_mask[] = { 0x80, 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x01 };

void DMSTechKnowledge::execParse()
{
    if (m_bParsed)
        return;
    m_teachFiles.clear();
    m_nwfFiles.clear();
    int start = m_strTeach.find(QChar(0x11));
    int end = m_strTeach.find(QChar(0x11), start + 1);
    bool ok = start >= 0 && start < end;
    QString name = "";
    while (ok) {
        int addr = atoi(m_strTeach.mid(start + 1, end - start - 1).latin1());
        if (m_pMathSyncDriver)
            name = m_pMathSyncDriver->getOtnerFileName(addr);
        if (name != "") {
            m_teachFiles.push_back(name);
            m_nwfFiles.insert(std::pair<QString, int>(name, addr));
        }
        start = m_strTeach.find(QChar(0x11), end + 1);
        end = m_strTeach.find(QChar(0x11), start + 1);
        ok = start >= 0 && start < end;
    }
    QString text = dealFileAndHtml(m_strExplore);
    start = text.find("<btn src=\"");
    end = text.find("\"/>", start + 10);
    while (start != -1 && end != -1 && start < end) {
        m_buttons.push_back(text.mid(start + 10, end - start - 10));
        start = text.find("@$", end);
        end = text.find("$@", start + 2);
        if (start == -1 || end == -1 || end <= start) {
            printf("-----DMSTechKnowledge::parse vioce text error!!!!!-----");
            break;
        }
        m_voices.push_back(text.mid(start + 2, end - start - 2));
        start = text.find("@&<btn src=\"", end);
        end = text.find("\"/>&@", start + 12);
        if (start == -1 || end == -1 || end <= start) {
            printf("-----DMSTechKnowledge::reslut demo dms file error!!!!!-----");
            break;
        }
        m_results.push_back(text.mid(start + 12, end - start - 12));
        start = text.find("@#", end);
        end = text.find("#@", start + 2);
        if (start == -1 || end == -1 || end <= start) {
            printf("-----DMSTechKnowledge::reslut conc text error!!!!!-----");
            break;
        }
        m_texts.push_back(text.mid(start + 2, end - start - 2));
        start = text.find("<btn src=\"", end + 2);
        end = text.find("\"/>", start + 10);
    }
    int pos = m_strExplore.find("教师简介");
    if (pos > 0) {
        text = m_strExplore.mid(pos);
        start = text.find(QChar(0x11));
        end = text.find(QChar(0x11), start + 1);
        if (start >= 0 && start < end) {
            int addr = atoi(text.mid(start + 1, end - start - 1).latin1());
            if (m_pMathSyncDriver)
                m_pMathSyncDriver->readOtherFileLib(addr, m_strTeacherImage);
        }
        pos = text.find(QChar(0x11));
        if ( pos < 0 )
            m_strTeacher = text;
        else
            m_strTeacher = text.mid(0, pos);
    }
    m_bParsed = true;
    save();
}

int MathSyncDriver::getTestTotalTime()
{
    if (m_iTotalTime == 0)
        setReadTest(0);
    return m_iTotalTime;
}

bool MathSyncDriver::readDirContentLib(int addr)
{
    if (!m_pContentDir)
        m_pContentDir = new MathContentDir(m_pFile, m_iDirTab, m_iContentKnowTab, m_iContentTestTab);
    m_pContentDir->loadContentDir(addr);
    return m_pContentDir->m_bOk;
}

int MathContentDir::getTestAddr(int index)
{
    for (int i = 0; i < m_iCount; i++) {
        if (1 == m_mark.at(i)) {
            int count = m_number.at(i);
            if (index >= 0 && index < count)
                return m_testAddr.at(index);
            return -1;
        }
    }
    return -1;
}

int MathSyncDriver::readKnowledgeLib(int addr)
{
    addr += m_iKnowTab;
    m_pKnow = new DMSTechKnowledge(m_pFile);
    m_pKnow->loadKnowInfo(addr);
    return m_pKnow->m_bOk;
}

void DMSTechKnowledge::loadKnowInfo(int addr)
{
    if (!m_pFile->at(addr)) {
        printf("---------DMSTechKnowledge::loadKnowInfo seek error0----\n");
        m_bOk = false;
        return;
    }
    char *buf = new char[2];
    if (m_pFile->readBlock(buf, 2) != 2) {
        printf("---------DMSTechKnowledge::loadKnowInfo read error1----\n");
        m_bOk = false;
        return;
    }
    int size = convertCharToInt(buf, 2);
    if (buf)
        delete[] buf;
    buf = new char[size];
    if (m_pFile->readBlock(buf, size) != size) {
        printf("---------DMSTechKnowledge::loadKnowInfo read error2----\n");
        m_bOk = false;
        return;
    }
    QString text = ExtractByteString(10, buf, size, true);
    parseTechKnowInfo(text);
    if (buf)
        delete[] buf;
}

void DMSTechKnowledge::parseTechKnowInfo(QString &text)
{
    init();
    int start = text.find("$$");
    int end = text.find("$$", start + 2);
    if (start != -1 && end != -1 && start < end) {
        m_strTitle = text.mid(start + 2, end - start - 2);
        end += 2;
    } else {
        end = 0;
    }
    int teach = text.find("老师讲解");
    int explore = text.find("开始探究");
    qDebug("-----parse: len = %d, start = %d, end=%d", text.length(), teach, explore);
    if (teach != -1 && explore != -1 && teach < explore) {
        qDebug("==============parseTechKnowInfo==================");
        m_strContent = text.mid(end, teach - end);
        m_strTeach = text.mid(teach + 8, explore - teach - 8);
        m_strExplore = text.mid(explore + 8);
    } else {
        m_strContent = text.mid(end);
        m_strTeach = "";
        m_strExplore = "";
    }
#ifndef NOAH_NO_SYNC     // the device's flash
    sync();
    system("cat /proc/jz/ssfdc ");
#endif
}

int MathSyncDriver::setReadConfigTest(int index)
{
    if (!m_pTest)
        return false;
    int addr = m_pTest->getConfigTestAddr(index);
    if (addr < 0)
        return false;
    return readTestConfig(addr);
}

bool MathSyncDriver::readTestConfig(int addr)
{
    addr += m_iConfigTestTab;
    if (!m_pConfigTest)
        m_pConfigTest = new MathConfigTestClass(m_pFile);
    m_tmpFiles.clear();
    m_pConfigTest->loadTestInfo(addr);
    return m_pConfigTest->m_bOk;
}

void MathTestClass::setValue(int index, QString value)
{
    switch (index) {
    case 0:
        m_strPrompt = value;
        break;
    case 1:
        m_strMain = value;
        break;
    case 2:
        m_strAnswer = value;
        break;
    case 3:
        m_strParse = value;
        break;
    case 4:
        m_strKnow = value;
        break;
    case 5:
        m_iType = value.toInt();
        break;
    case 6:
        m_iScore = value.toInt();
        break;
    case 7:
        m_strLevel = value;
        m_iLevel = getTestLevelNumber(value);
        break;
    case 8:
        m_strContent = value;
        break;
    }
}

bool MathSyncDriver::cdDirAbsPath(QString path)
{
    iDirDepth = -1;
    QString full = path;
    QString name = "";
    int ret = false;
    if (m_bOk && m_pDir) {
        if ("/" == path.left(1)) {
            readDirLib(0);
            path = path.mid(1);
            int pos = path.find("/");
            while (pos > 0) {
                name = path.left(pos);
                cdDir(name);
                path = path.mid(pos + 1);
                pos = path.find("/");
                iDirDepth++;
            }
            if (path.length())
                cdDir(path);
            m_strPath = full;
            ret = true;
        }
    }
    clearMathTestList();
    clearMathKnowList();
    return ret;
}

QString MathConfigTestClass::getTestContent()
{
    m_strContent = dealFileAndHtml(m_strContent);
    return m_strContent;
}

QString MathConfigTestClass::getTestMain()
{
    m_strMain = dealFileAndHtml(m_strMain);
    return m_strMain;
}

void MathContentDir::loadContentDir(int addr)
{
    char buf[4];
    init();
    if (!m_pFile->at(m_iBase + m_iOffset + addr)) {
        printf("---------MathContentDir: seek error 0----\n");
        m_bOk = false;
        return;
    }
    if (m_pFile->readBlock(buf, 1) != 1) {
        printf("---------MathContentDir: read error----\n");
        m_bOk = false;
        return;
    }
    m_iCount = convertCharToInt(buf, 1);
    m_mark.clear();
    m_number.clear();
    m_start.clear();
    for (int i = 0; i < m_iCount; i++) {
        if (m_pFile->readBlock(buf, 1) != 1) {
            printf("---------MathContentDir: read error----\n");
            m_bOk = false;
            return;
        }
        m_mark.push_back(convertCharToInt(buf, 1));
        if (m_pFile->readBlock(buf, 3) != 3) {
            printf("---------MathContentDir: read error 7----\n");
            m_bOk = false;
            return;
        }
        m_number.push_back(convertCharToInt(buf, 3));
        if (m_pFile->readBlock(buf, 3) != 3) {
            printf("---------MathContentDir: read error 8----\n");
            m_bOk = false;
            return;
        }
        m_start.push_back(convertCharToInt(buf, 3));
    }
    m_knowAddr.clear();
    m_testAddr.clear();
    for (int i = 0; i < m_iCount; i++) {
        int mark = m_mark.at(i);
        int number = m_number.at(i);
        int start = m_start.at(i);
        if (mark == 1) {
            if (!m_pFile->at(start * 3 + m_iTestTab)) {
                printf("---------MathContentDir: seek error 10----\n");
                m_bOk = false;
                return;
            }
            for (int j = 0; j < number; j++) {
                if (m_pFile->readBlock(buf, 3) != 3) {
                    printf("---------MathContentDir: read error 17----\n");
                    m_bOk = false;
                    return;
                }
                m_testAddr.push_back(convertCharToInt(buf, 3));
            }
        } else if (mark == 2) {
            if (!m_pFile->at(start * 3 + m_iKnowTab)) {
                printf("---------MathContentDir: seek error 11----\n");
                m_bOk = false;
                return;
            }
            for (int j = 0; j < number; j++) {
                if (m_pFile->readBlock(buf, 3) != 3) {
                    printf("---------MathContentDir: read error 18----\n");
                    m_bOk = false;
                    return;
                }
                m_knowAddr.push_back(convertCharToInt(buf, 3));
            }
        }
    }
    m_bOk = true;
}

QString MathConfigTestClass::getTestAnswer()
{
    m_strAnswer = dealFileAndHtml(m_strAnswer);
    return m_strAnswer;
}

QString MathConfigTestClass::getTestParse()
{
    m_strParse = dealFileAndHtml(m_strParse);
    return m_strParse;
}

int getTestLevelNumber(QString text)
{
    int level = 0;
    if (text.find("基础") >= 0)
        level = 1;
    if (text.find("强化") >= 0)
        level = 2;
    if (text.find("拓展") >= 0)
        level = 3;
    return level;
}

QString MathTestClass::getTestContent()
{
    m_strContent = dealFileAndHtml(m_strContent);
    return m_strContent;
}

QString MathTestClass::getTestMain()
{
    m_strMain = dealFileAndHtml(m_strMain);
    return m_strMain;
}

QString MathTestClass::getTestAnswer()
{
    m_strAnswer = dealFileAndHtml(m_strAnswer);
    return m_strAnswer;
}

QString MathTestClass::getTestParse()
{
    m_strParse = dealFileAndHtml(m_strParse);
    return m_strParse;
}

QString MathTestClass::getTextPrompt()
{
    m_strPrompt = dealFileAndHtml(m_strPrompt);
    return m_strPrompt;
}

QString DMSTechKnowledge::getTestContent()
{
    m_strContent = dealFileAndHtml(m_strContent);
    return m_strContent;
}

void DMSTechKnowledge::save()
{
    QByteArray data;
    QDataStream stream(data, IO_WriteOnly);
    stream << (int)0;
    stream << m_strContent;
    stream << (int)m_teachFiles.size();
    for (int i = 0; i < (int)m_teachFiles.size(); i++)
        stream << m_teachFiles.at(i);
    stream << (int)m_buttons.size();
    for (int i = 0; i < (int)m_buttons.size(); i++) {
        stream << m_buttons.at(i);
        stream << dealFileAndHtml(m_texts.at(i));
        stream << m_results.at(i);
        stream << m_voices.at(i);
    }
#ifdef NOAH_HOST_PORT
    m_strDmsFile = tmpFileName();
#else
    char name[L_tmpnam];
    tmpnam(name);
    m_strDmsFile = name;
#endif
    m_strDmsFile += ".dms";
    FILE *fp = fopen(NOAH_PATH_C(m_strDmsFile.latin1()), "wb");
    if (fp) {
        fwrite(data.data(), data.size(), 1, fp);
        fclose(fp);
    }
}

QString dealFileAndHtml(QString text)
{
    QString str = m_pMathSyncDriver->findAddressInString(text);
    str = dealHtmlSubSup(str);
    str = filterPunctuationCh(str);
    return str;
}

QString dealHtmlSubSup(QString text)
{
    QString str = "";
    QString dir = "/tmp/";
    int start = text.find("<sub>");
    int end = text.find("</sub>");
    QString sub = "";
    while (start != -1 && end != -1 && start + 5 < end) {
        str += text.left(start);
        sub = text.mid(start + 5, end - start - 5);
        str += string2img(sub, dir, 0);
        text = text.mid(end + 6);
        start = text.find("<sub>");
        end = text.find("</sub>");
    }
    str += text;
    text = str;
    str = "";
    start = text.find("<sup>");
    end = text.find("</sup>");
    while (start != -1 && end != -1 && start + 5 < end) {
        str += text.left(start);
        str += string2img(text.mid(start + 5, end - start - 5), dir, 1);
        text = text.mid(end + 6);
        start = text.find("<sup>");
        end = text.find("</sup>");
    }
    str += text;
    return str;
}

QString getABCD(QString text)
{
    if (text.find("A") >= 0)
        return "A";
    if (text.find("B") >= 0)
        return "B";
    if (text.find("C") >= 0)
        return "C";
    if (text.find("D") >= 0)
        return "D";
    return "";
}

void MathTestClass::loadTestInfo(int addr)
{
    init();
    if (!m_pFile->at(addr)) {
        printf("---------MathTestClass: seek error0----\n");
        m_bOk = false;
        return;
    }
    char *buf = new char[2];
    if (m_pFile->readBlock(buf, 2) != 2) {
        printf("---------MathTestClass: read error1----\n");
        m_bOk = false;
        return;
    }
    int size = convertCharToInt(buf, 2);
    if (buf)
        delete[] buf;
    buf = new char[size];
    if (m_pFile->readBlock(buf, size) != size) {
        printf("---------MathTestClass: read error2----\n");
        m_bOk = false;
        return;
    }
    QString text = ExtractByteString(9, buf, size, true);
    setValue(0, text);
    m_config.clear();
    char *p = buf + extractstruct.bytePos;
    int bit = extractstruct.bit;
    if (((p[bit / 8] >> (7 - bit % 8)) & 1) != 0) {
        // The next 24 bits are the address of the table of similar questions
        char dst[4];
        char src[4];
        memset(dst, 0, 4);
        memset(src, 0, 4);
        src[0] = buf[extractstruct.bytePos + bit / 8];
        src[1] = buf[extractstruct.bytePos + bit / 8 + 1];
        src[2] = buf[extractstruct.bytePos + bit / 8 + 2];
        src[3] = buf[extractstruct.bytePos + bit / 8 + 3];
        for (int i = 0; i < 24; i++) {
            if (s_mask[(bit + 1 + i) % 8] & src[(bit + 1 + i) / 8])
                dst[i / 8] |= s_mask[i % 8];
        }
        extractstruct.bit += 25;
        if (!m_pFile->at(m_iConfigAddr + *(int *)dst)) {
            printf("---------MathTestClass: seek error1----\n");
            m_bOk = false;
            return;
        }
        char num[4];
        if (m_pFile->readBlock(num, 1) != 1) {
            printf("---------MathTestClass: read error12----\n");
            m_bOk = false;
            return;
        }
        int count = convertCharToInt(num, 1);
        for (int i = 0; i < count; i++) {
            if (m_pFile->readBlock(num, 3) != 3) {
                printf("---------MathTestClass: read error13----\n");
                m_bOk = false;
                return;
            }
            m_config.push_back(convertCharToInt(num, 3));
        }
    } else {
        extractstruct.bit++;
    }
    text = ExtractByteString(9, buf, size, false);
    setValue(1, text);
    text = ExtractByteString(9, buf, size, false);
    setValue(2, text);
    text = ExtractByteString(9, buf, size, false);
    setValue(3, text);
    text = ExtractByteString(9, buf, size, false);
    setValue(4, text);
    text = ExtractByteString(9, buf, size, false);
    setValue(5, text);
    text = ExtractByteString(9, buf, size, false);
    setValue(6, text);
    text = ExtractByteString(9, buf, size, false);
    setValue(7, text);
    text = ExtractByteString(10, buf, size, false);
    setValue(8, text);
    if (m_iType == 6)
        m_strAnswer = getABCD(m_strAnswer);
    if (buf)
        delete[] buf;
    m_bOk = true;
}

MathSyncDriver::~MathSyncDriver()
{
    if (m_pFile) {
        m_pFile->close();
        if (m_pFile)
            delete m_pFile;
        m_pFile = 0;
    }
    if (m_pDir) {
        delete m_pDir;
        m_pDir = 0;
    }
    if (m_pContentDir) {
        delete m_pContentDir;
        m_pContentDir = 0;
    }
    if (m_pTest) {
        delete m_pTest;
        m_pTest = 0;
    }
    if (m_pConfigTest) {
        delete m_pConfigTest;
        m_pConfigTest = 0;
    }
    if (pEngCodeRefBuff) {
        delete[] pEngCodeRefBuff;
        pEngCodeRefBuff = 0;
    }
    if (pChnCodeRefBuff) {
        delete[] pChnCodeRefBuff;
        pChnCodeRefBuff = 0;
    }
#ifdef NOAH_HOST_PORT
    noahRemoveAll(tmpPrefix());
#else
    if (system("rm -f /tmp/file*"))
        printf("--------~MathSyncDriver::delete tmp file fial!!!\n");
#endif
    m_tmpFiles.clear();
    clearMathTestList();
    clearMathKnowList();
}

int MathSyncDriver::setReadKnowledge(int index)
{
    if (!m_pContentDir)
        return false;
    if (m_knowMap.contains(index)) {
        m_pKnow = m_knowMap[index];
        return true;
    }
    int addr = m_pContentDir->getKnowAddr(index);
    if (addr < 0)
        return false;
    int ret = readKnowledgeLib(addr);
    m_knowMap.insert(index, m_pKnow);
    return ret;
}

QString string2img(QString src, QString dir, int flag)
{
    QString s = src;
    int start = s.find("<br");
    int end = s.find("/>");
    QString br = "";
    QString str = "";
    while (start != -1 && end != -1 && start < end) {
        str += s.mid(0, start);
        br += "<br/>";
        s = s.mid(end + 2);
        start = s.find("<br");
        end = s.find("/>");
    }
    str += s;
    s = str;
    s.replace(QRegExp("&nbsp", true, false), QString::null);
    s.replace(QRegExp(";", true, false), QString::null);
    if (s.stripWhiteSpace() == QString::null || s.stripWhiteSpace() == "")
        return QString::null;
    s = QTextCodec::codecForName("GBK")->toUnicode(s.latin1());
    int w = QApplication::fontMetrics().width(s);
    QPixmap pm(w, 22);
    pm.fill();
    QPainter p(&pm);
    QFont f = p.font();
    f.setPointSize(12);
    p.setFont(f);
    if (!qApp->activeWindow())
        p.setPen(QColor(0, 0, 0));
    else
        p.setPen(qApp->activeWindow()->colorGroup().foreground());
    if (flag == 0)
        p.drawText(0, 0, pm.width(), pm.height(), Qt::AlignBottom | Qt::AlignHCenter, s);
    else
        p.drawText(0, 0, pm.width(), pm.height(), Qt::AlignTop | Qt::AlignHCenter, s);
    QString path;
    QString name = QString("%1%1%1%1%1%1")
                       .arg(QDateTime::currentDateTime().date().year())
                       .arg(QDateTime::currentDateTime().date().month())
                       .arg(QDateTime::currentDateTime().date().day())
                       .arg(QDateTime::currentDateTime().time().hour())
                       .arg(QDateTime::currentDateTime().time().minute())
                       .arg(QDateTime::currentDateTime().time().second())
                       .arg(QDateTime::currentDateTime().time().msec());
    while (true) {
        path = dir + "file" + QString::number((uint)(rand() * 1000000000)) + ".png";
        if (!(QFile::exists(path) && QFileInfo(path).isFile()))
            break;
    }
#ifdef NOAH_HOST_PORT
    path = tmpFileName() + ".png";
#endif
    pm.save(path, "PNG");
    QString r("<img src = \"");
    r = r + path + "\" />";
    r += br;
    return r;
}

MathContentDir::MathContentDir(QFile *file, int base, int knowTab, int testTab)
{
    char buf[4];
    m_pFile = file;
    m_iBase = base;
    m_iKnowTab = knowTab;
    m_iTestTab = testTab;
    m_bOk = false;
    m_iCount = 0;
    m_pFile->at(m_iBase);
    m_pFile->readBlock(buf, 4);
    m_iOffset = convertCharToInt(buf, 4);
    m_pFile->readBlock(buf, 4);
    m_iReserved = convertCharToInt(buf, 4);
}

bool MathSyncDriver::readDirLib(int addr)
{
    if (!m_pDir)
        m_pDir = new MathDirClass(m_pFile, m_iDirTab);
    m_pDir->loadDirInfo(addr);
    return m_pDir->m_bOk;
}

void MathSyncDriver::clearMathKnowList()
{
    int count = m_knowMap.count();
    if (count) {
        int done = 0;
        for (int i = 0; done < count && i < 100; i++) {
            DMSTechKnowledge *know = m_knowMap[i];
            if (know) {
                delete know;
                done++;
            }
        }
        m_knowMap.clear();
        m_pKnow = 0;
    }
}

void MathSyncDriver::decPwd()
{
    int pos = m_strPath.findRev("/");
    if (pos >= 0) {
        m_strPath = m_strPath.left(pos);
        if (m_strPath.length() < 2) {
            m_strPath = "/";
            m_strName = "";
            iDirDepth = 1;
        } else {
            pos = m_strPath.findRev("/");
            if (pos >= 0) {
                m_strName = m_strPath.mid(pos + 1);
                iDirDepth--;
            }
        }
    }
}

void DMSTechKnowledge::init()
{
    m_strDmsFile = "";
    m_strTitle = "";
    m_strContent = "";
    m_strTeach = "";
    m_strExplore = "";
    m_strTeacherImage = "";
    m_strTeacher = "";
    m_bOk = false;
    m_bParsed = false;
    m_teachFiles.clear();
    m_nwfFiles.clear();
    m_buttons.clear();
    m_texts.clear();
    m_results.clear();
    m_voices.clear();
}

MathSyncDriver::MathSyncDriver(QString file)
{
    m_pMathSyncDriver = this;
    m_strFile = file;
    m_bOk = true;
    m_bContent = false;
    m_pDir = 0;
    m_pContentDir = 0;
    m_pTest = 0;
    m_pConfigTest = 0;
    m_pKnow = 0;
    m_strPath = "/";
    iDirDepth = 1;
    pEngCodeRefBuff = 0;
    pChnCodeRefBuff = 0;
    pExtraCodeBuff = 0;
    m_iTotalTime = 0;
    m_iTotalScore = 0;
    m_pFile = new QFile(file);
    if (!m_pFile->open(IO_ReadOnly)) {
        m_bOk = false;
        printf("-----open file fail.---\n");
    }
    if (m_bOk)
        m_bOk = readLibHeader();
    if (m_bOk)
        m_bOk = readLibInfo();
    if (m_bOk)
        m_bOk = readLibIndex();
    if (m_bOk)
        m_bOk = readExtractTab();
    if (!QDir::setCurrent("/tmp/"))
        m_bOk = false;
    if (m_bOk)
        m_bOk = readDirLib(0);
}

int MathSyncDriver::cdDir(QString name)
{
    if (!m_bOk || !m_pDir)
        return false;
    int index = m_pDir->getDirIndex(name);
    if (index < 0)
        return false;
    return cdDir(index);
}

int MathSyncDriver::cdDir(int index)
{
    m_bContent = false;
    if (!m_bOk || !m_pDir)
        return false;
    int mark = m_pDir->getDirMark(index);
    QString name = m_pDir->getDirName(index);
    if (mark == 1) {
        m_bOk = readDirLib(m_pDir->m_addr.at(index));
    } else if (mark == 2) {
        m_bOk = readDirContentLib(m_pDir->m_addr.at(index));
        if (m_bOk)
            m_bContent = true;
    }
    if (m_bOk) {
        addPwd(name);
        return true;
    }
    return false;
}

void MathDirClass::loadDirInfo(int addr)
{
    init();
    char *buf = new char[4];
    if (!m_pFile->at(m_iBase + m_iDirOffset + addr)) {
        printf("---------MathDirClass: seek error 0----\n");
        m_bOk = false;
        return;
    }
    if (m_pFile->readBlock(buf, 4) != 4) {
        printf("---------MathDirClass: read error 1----\n");
        if (buf)
            delete[] buf;
        m_bOk = false;
        return;
    }
    m_iParent = convertCharToInt(buf, 4);
    if (m_pFile->readBlock(buf, 2) != 2) {
        printf("---------MathDirClass: read error 2----\n");
        m_bOk = false;
        if (buf)
            delete[] buf;
        return;
    }
    m_iCount = convertCharToInt(buf, 2);
    m_mark.clear();
    for (int i = 0; i < m_iCount; i++) {
        if (m_pFile->readBlock(buf, 1) != 1) {
            printf("---------MathDirClass: read error 3----\n");
            m_bOk = false;
            if (buf)
                delete[] buf;
            return;
        }
        m_mark.push_back(convertCharToInt(buf, 1));
    }
    m_nameAddr.clear();
    for (int i = 0; i < m_iCount; i++) {
        if (m_pFile->readBlock(buf, 4) != 4) {
            printf("---------MathDirClass: read error 4----\n");
            m_bOk = false;
            if (buf)
                delete[] buf;
            return;
        }
        m_nameAddr.push_back(convertCharToInt(buf, 4));
    }
    m_addr.clear();
    for (int i = 0; i < m_iCount; i++) {
        if (m_pFile->readBlock(buf, 4) != 4) {
            printf("---------MathDirClass: read error 5----\n");
            m_bOk = false;
            if (buf)
                delete[] buf;
            return;
        }
        m_addr.push_back(convertCharToInt(buf, 4));
    }
    m_name.clear();
    QString name = "";
    for (int i = 0; i < m_iCount; i++) {
        int addr = m_nameAddr.at(i);
        if (!m_pFile->at(m_iBase + m_iNameOffset + addr)) {
            printf("---------MathDirClass: seek error 9----\n");
            m_bOk = false;
            return;
        }
        m_pFile->readBlock(buf, 2);
        int size = convertCharToInt(buf, 2);
        char *text = new char[size];
        m_pFile->readBlock(text, size);
        name = text;
        m_name.push_back(QString(name));
        if (text)
            delete[] text;
    }
    if (buf)
        delete[] buf;
    m_bOk = true;
}

QString MathSyncDriver::findAddressInString(QString text)
{
    QString str = "";
    QString file;
    int start = text.find(QChar(0x11));
    int end = text.find(QChar(0x11), start + 1);
    int pos = 0;
    bool ok = start >= 0 && start < end;
    QString type;
    while (ok) {
        str += text.mid(pos, start - pos);
        pos = end + 1;
        int addr = atoi(text.mid(start + 1, end - start - 1).latin1());
        if (readOtherFileLib(addr, file)) {
            type = file.right(4);
            if (type == ".gif" || type == ".jpg") {
                str += "<img src=\"";
                str += file;
                str += QString("\"/>");
            } else {
                str += "<btn src=\"";
                str += file;
                str += "\"/>";
                m_tmpFiles.push_back(file);
            }
        } else {
            ok = false;
        }
        start = text.find(QChar(0x11), pos);
        end = text.find(QChar(0x11), start + 1);
        if (start < 0 || start >= end)
            ok = false;
    }
    str += text.mid(pos);
    return str;
}

int MathSyncDriver::readOtherFileLib(int addr, QString &file)
{
    if (!m_pFile->at(addr + m_iOtherTab)) {
        printf("---------MathTestClass: seek error----\n");
        return false;
    }
    char type;
    if (m_pFile->readBlock(&type, 1) != 1) {
        printf("---------MathTestClass: read error----\n");
        return false;
    }
    char *buf = new char[4];
    if (m_pFile->readBlock(buf, 4) != 4) {
        printf("---------MathTestClass: read error----\n");
        return false;
    }
    int size = convertCharToInt(buf, 4);
    if (buf)
        delete[] buf;
#ifdef NOAH_HOST_PORT
    QString name = tmpFileName();
#else
    char tmp[L_tmpnam];
    tmpnam(tmp);
    QString name = tmp;
#endif
    if (type == 1)
        name += QString(".gif");
    else if (type == 2)
        name += QString(".jpg");
    else if (type == 3)
        name += QString(".dms");
    else if (type == 4)
        name += QString(".swf");
    else if (type == 5)
        name += QString(".nwo");
    else if (type == 6)
        name += QString(".nwf");
    else if (type == 7)
        name += QString(".cas");
    else if (type == 8)
        name += QString(".vlc");
    else if (type == 9)
        name += QString(".vle");
    else if (type == 10)
        name += QString(".vlm");
    else if (type == 11)
        name += QString(".dst");
    else if (type == 12)
        name += QString(".prg");
    else if (type == 13)
        name += QString(".avi");
    FILE *fp = fopen(NOAH_PATH_C(name.latin1()), "wb");
    if (!fp) {
        printf("----------create file error-----\n");
        return false;
    }
    char *data = new char[0x4000];
    int pos = 0;
    int len;
    do {
        int want = 0x4000;
        if (pos + 0x4000 > size)
            want = size - pos;
        len = m_pFile->readBlock(data, want);
        fwrite(data, len, 1, fp);
        pos += 0x4000;
    } while (len == 0x4000);
    if (data)
        delete[] data;
    fclose(fp);
    file = name;
    return true;
}

bool MathSyncDriver::readLibHeader()
{
    if (m_pFile->size() <= 192) {
        printf("---------readLibHeader: 0----\n");
        return false;
    }
    if (!m_pFile->at(0)) {
        printf("---------readLibHeader: seek----\n");
        return false;
    }
#ifdef __mips__
    char *buf = (char *)malloc(64);
#else
    char *buf = (char *)calloc(65, 1); // The vendor makes a text of the 64 bytes without an end
#endif
    int size = m_pFile->readBlock(buf, 64);
    if (size != 64) {
        printf("---------readLibHeader: 1 size=%d ----\n", size);
        return false;
    }
    QString str = buf;
    if (str.left(8) != ".syntong") {
        printf("---------readLibHeader: 2, %s----\n", str.latin1());
        return false;
    }
    size = *(int *)(buf + 12);
    if (size + 64 != (int)m_pFile->size()) {
        printf("---------readLibHeader: 3----\n");
        return false;
    }
    m_iVersion = buf[30];
    m_cYear = buf[31];
    m_iMonth = buf[34];
    free(buf);
    return true;
}

bool MathSyncDriver::readLibInfo()
{
    m_pFile->at(64);
    char *buf = (char *)operator new(32);
    if (m_pFile->readBlock(buf, 32) != 32) {
        printf("---------readLibInfo: 0----\n");
        return false;
    }
    QString str = buf + 1;
    if (str.left(8) != "syntong") {
        printf("---------readLibInfo: 1----\n");
        return false;
    }
    if (buf[31] != 1) {
        printf("---------readLibInfo: 2----\n");
        return false;
    }
    operator delete(buf);
    return true;
}

QString filterPunctuationCh(QString text)
{
    // Characters of the package that stand for others
    QString chars[5][2] = {
        { QObject::tr("\x7f"), "" }, { QObject::tr("\x1f"), "" }, { QObject::tr("\x1c"), "" },
        { QObject::tr("\x1d"), "" }, { QObject::tr("\x1e"), "" }
    };
    text = QTextCodec::codecForName("GBK")->toUnicode(text.latin1());
    QChar to;
    for (int i = 0; i < 5; i++) {
        QChar from = chars[i][0].at(0);
        to = chars[i][1].at(0);
        text.replace(QRegExp(chars[i][0]), chars[i][1]);
        int pos = text.find(from);
        while (pos >= 0) {
            text = text.replace(pos, 1, &to, 1);
            pos = text.find(from);
        }
    }
    QString str = QTextCodec::codecForName("GBK")->fromUnicode(text);
    return str;
}

int convertCharToInt(char *buf, int size)
{
    unsigned char *p = (unsigned char *)buf;
    int value = p[0];
    if (size > 1)
        value += p[1] << 8;
    if (size > 2)
        value += p[2] << 16;
    if (size > 3)
        value += p[3] << 24;
    return value;
}

QString MathSyncDriver::getOtnerFileName(int addr)
{
    QString name = "";
    if (!m_pFile->at(addr + m_iOtherTab)) {
        printf("---------MathTestClass: seek error----\n");
        return name;
    }
    char type;
    if (m_pFile->readBlock(&type, 1) != 1) {
        printf("---------MathTestClass: read error----\n");
        return name;
    }
#ifdef NOAH_HOST_PORT
    name = tmpFileName();
#else
    char tmp[L_tmpnam];
    tmpnam(tmp);
    name = tmp;
#endif
    if (type == 1)
        name += QString(".gif");
    else if (type == 2)
        name += QString(".jpg");
    else if (type == 3)
        name += QString(".dms");
    else if (type == 4)
        name += QString(".swf");
    else if (type == 5)
        name += QString(".nwo");
    else if (type == 6)
        name += QString(".nwf");
    else if (type == 7)
        name += QString(".cas");
    else if (type == 8)
        name += QString(".vlc");
    else if (type == 9)
        name += QString(".vle");
    else if (type == 10)
        name += QString(".vlm");
    else if (type == 11)
        name += QString(".dst");
    else if (type == 12)
        name += QString(".prg");
    else if (type == 13)
        name += QString(".avi");
    return name;
}

void MathSyncDriver::addPwd(QString name)
{
    if (m_strPath.right(1) == "/")
        m_strPath += name;
    else
        m_strPath += "/" + name;
    m_strName = name;
    iDirDepth++;
}

void MathDirClass::init()
{
    m_iCount = 0;
    m_mark.clear();
    m_nameAddr.clear();
    m_name.clear();
    m_addr.clear();
    m_bOk = false;
}

void MathSyncDriver::clearMathTestList()
{
    m_iTotalTime = 0;
    m_iTotalScore = 0;
    int count = m_testMap.count();
    if (count) {
        int done = 0;
        for (int i = 0; done < count && i < 100; i++) {
            MathTestClass *test = m_testMap[i];
            if (test) {
                delete test;
                done++;
            }
        }
        m_testMap.clear();
    }
}

MathTestClass::~MathTestClass()
{
}

void MathConfigTestClass::loadTestInfo(int addr)
{
    init();
    if (!m_pFile->at(addr)) {
        printf("---------MathConfigTestClass: seek error----\n");
        m_bOk = false;
        return;
    }
    char *buf = new char[2];
    if (m_pFile->readBlock(buf, 2) != 2) {
        printf("---------MathConfigTestClass: read error----\n");
        m_bOk = false;
        return;
    }
    int size = convertCharToInt(buf, 2);
    if (buf)
        delete[] buf;
    buf = new char[size];
    if (m_pFile->readBlock(buf, size) != size) {
        printf("---------MathConfigTestClass: read error----\n");
        m_bOk = false;
        return;
    }
    QString text = ExtractByteString(9, buf, size, true);
    setValue(0, text);
    text = ExtractByteString(9, buf, size, false);
    setValue(1, text);
    text = ExtractByteString(9, buf, size, false);
    setValue(2, text);
    text = ExtractByteString(9, buf, size, false);
    setValue(3, text);
    text = ExtractByteString(9, buf, size, false);
    setValue(4, text);
    text = ExtractByteString(9, buf, size, false);
    setValue(5, text);
    text = ExtractByteString(9, buf, size, false);
    setValue(6, text);
    text = ExtractByteString(10, buf, size, false);
    setValue(7, text);
    if (m_iType == 6)
        m_strAnswer = getABCD(m_strAnswer);
    if (buf)
        delete[] buf;
    m_bOk = true;
}

bool DMSTechKnowledge::loadNwfFile(QString file)
{
    if (QFile::exists(file))
        return true;
    std::map<QString, int>::iterator it = m_nwfFiles.find(file);
    if (it != m_nwfFiles.end()) {
        int addr = it->second;
        if (m_pMathSyncDriver)
            return m_pMathSyncDriver->readOtherFileNwf(file, addr);
    }
    return false;
}

MathConfigTestClass::MathConfigTestClass(QFile *file)
{
    m_pFile = file;
    m_bOk = false;
}

MathTestClass::MathTestClass(QFile *file, int addr)
{
    m_bOk = false;
    m_pFile = file;
    m_iConfigAddr = addr;
}

DMSTechKnowledge::DMSTechKnowledge(QFile *file)
{
    m_pFile = file;
    m_bOk = false;
}

void MathContentDir::init()
{
    m_bOk = false;
    m_iCount = 0;
    m_mark.clear();
    m_number.clear();
    m_start.clear();
    m_knowAddr.clear();
    m_testAddr.clear();
}

int MathDirClass::getDirMark(int index)
{
    int mark = -1;
    if (index >= 0 && index < m_iCount)
        mark = m_mark.at(index);
    return mark;
}

bool MathSyncDriver::backDir()
{
    int ret = false;
    if (m_bOk && m_pDir) {
        if (m_bContent) {
            m_bContent = false;
            decPwd();
            ret = true;
        } else {
            int parent = m_pDir->m_iParent;
            if (parent >= 0) {
                m_bOk = readDirLib(parent);
                if (m_bOk) {
                    decPwd();
                    ret = true;
                }
            }
        }
    }
    clearMathTestList();
    clearMathKnowList();
    return ret;
}

bool MathSyncDriver::readTestLib(int addr, int index)
{
    int base = m_iTestTab;
    if (!m_pTest)
        m_pTest = new MathTestClass;
    MathTestClass *test = new MathTestClass(m_pFile, m_iConfigTab);
    m_testMap.insert(index, test);
    test->loadTestInfo(base + addr);
    test->m_iIndex = m_pContentDir->getTestStartIndex() + index;
    if (index == 0) {
        m_iTotalScore = 0;
        m_iTotalTime = 0;
        QString text = test->getTextPrompt();
        int start = text.find("[");
        int end = text.find("]");
        if (start != -1 && end != -1 && start < end)
            m_iTotalScore = text.mid(start + 1, end - start - 1).toInt();
        start = text.find("[", end + 1);
        end = text.find("]", start + 1);
        if (start != -1 && end != -1 && start < end)
            m_iTotalTime = text.mid(start + 1, end - start - 1).toInt();
    }
    m_pTest->loadMathTest(test);
    return test->m_bOk;
}

bool MathSyncDriver::setReadTest(int index)
{
    if (!m_pContentDir)
        return false;
    if (m_testMap.contains(index)) {
        MathTestClass *test = m_testMap[index];
        if (test) {
            m_pTest->loadMathTest(test);
            return true;
        }
    }
    int addr = m_pContentDir->getTestAddr(index);
    if (addr < 0)
        return false;
    return readTestLib(addr, index);
}

void MathConfigTestClass::init()
{
    m_bOk = false;
    m_strMain = "";
    m_strAnswer = "";
    m_strParse = "";
    m_strKnow = "";
    m_iType = 0;
    m_iScore = 0;
    m_strLevel = "";
    m_strContent = "";
    m_iLevel = 0;
}

int MathSyncDriver::getTestTotalScore()
{
    if (m_iTotalScore == 0)
        setReadTest(0);
    return m_iTotalScore;
}

void MathTestClass::loadMathTest(MathTestClass *test)
{
    m_pFile = test->m_pFile;
    m_bOk = test->m_bOk;
    m_iConfigAddr = test->m_iConfigAddr;
    m_strPrompt = test->m_strPrompt;
    m_strContent = test->m_strContent;
    m_strMain = test->m_strMain;
    m_strAnswer = test->m_strAnswer;
    m_strParse = test->m_strParse;
    m_strKnow = test->m_strKnow;
    m_iType = test->m_iType;
    m_iScore = test->m_iScore;
    m_strLevel = test->m_strLevel;
    m_iLevel = test->m_iLevel;
    m_iIndex = test->m_iIndex;
    m_config = test->m_config;
}

int MathDirClass::getDirIndex(QString name)
{
    int ret = -1;
    for (int i = 0; i < m_iCount; i++) {
        if (m_name.at(i) == name) {
            ret = i;
            break;
        }
    }
    return ret;
}

QString MathDirClass::getDirName(int index)
{
    if (index >= 0 && index < m_iCount)
        return m_name.at(index);
    return "";
}

int MathContentDir::getCountOfMark(int mark)
{
    for (int i = 0; i < m_iCount; i++) {
        if (m_mark.at(i) == mark)
            return m_number.at(i);
    }
    return 0;
}

void MathConfigTestClass::setValue(int index, QString value)
{
    switch (index) {
    case -1:
        memset(this, 0, 0);
        break;
    case 0:
        m_strMain = value;
        break;
    case 1:
        m_strAnswer = value;
        break;
    case 2:
        m_strParse = value;
        break;
    case 3:
        m_strKnow = value;
        break;
    case 4:
        m_iType = value.toInt();
        break;
    case 5:
        m_iScore = value.toInt();
        break;
    case 6:
        m_strLevel = value;
        m_iLevel = getTestLevelNumber(value);
        break;
    case 7:
        m_strContent = value;
        break;
    }
}

MathDirClass::MathDirClass(QFile *file, int base)
{
    char buf[4];
    m_pFile = file;
    m_iBase = base;
    m_bOk = false;
    m_pFile->at(m_iBase);
    m_pFile->readBlock(buf, 4);
    m_iDirOffset = convertCharToInt(buf, 4);
    m_pFile->readBlock(buf, 4);
    m_iNameOffset = convertCharToInt(buf, 4);
}

bool MathSyncDriver::readOtherFileNwf(QString file, int addr)
{
    if (!m_pFile->at(addr + m_iOtherTab + 1)) {
        printf("---------MathTestClass: seek error----\n");
        return false;
    }
    char *buf = new char[4];
    if (m_pFile->readBlock(buf, 4) != 4) {
        printf("---------MathTestClass: read error----\n");
        return false;
    }
    int size = convertCharToInt(buf, 4);
    if (buf)
        delete[] buf;
    FILE *fp = fopen(NOAH_PATH_C(file.latin1()), "wb");
    if (!fp) {
        printf("----------create file error-----\n");
        return false;
    }
    char *data = new char[0x4000];
    int pos = 0;
    int len;
    do {
        int want = 0x4000;
        if (pos + 0x4000 > size)
            want = size - pos;
        len = m_pFile->readBlock(data, want);
        fwrite(data, len, 1, fp);
        pos += 0x4000;
    } while (len == 0x4000);
    if (data)
        delete[] data;
    fclose(fp);
    return true;
}

int NewExtract1Char(char *src, char *tab)
{
    int bit = extractstruct.bit;
    char len = 1;
    char *p = tab;
    int code = (src[bit >> 3] >> (7 - (bit & 7))) & 1;
    int min = p[0] + (p[1] << 8) + (p[2] << 16) + (p[3] << 24);
    bit++;
    while (code < min) {
        int off = bit & 7;
        code = code * 2 + ((src[bit >> 3] >> (7 - off)) & 1);
        min = p[6] + (p[7] << 8) + (p[8] << 16) + (p[9] << 24);
        len++;
        bit++;
        p += 6;
    }
    extractstruct.newBit = extractstruct.bit + len;
    return tab[code + *(short *)(p + 4) - min];
}

bool MathSyncDriver::readExtractTab()
{
    if (!m_pFile->at(m_iEngTab)) {
        printf("---------readExtractTab: seek error----\n");
        return false;
    }
    pEngCodeRefBuff = new char[m_iEngSize];
    if (m_pFile->readBlock(pEngCodeRefBuff, m_iEngSize) != m_iEngSize) {
        printf("---------readExtractTab: read error----\n");
        return false;
    }
    if (!m_pFile->at(m_iChnTab)) {
        printf("---------readExtractTab: seek error----\n");
        return false;
    }
    pChnCodeRefBuff = new char[m_iChnSize];
    if (m_pFile->readBlock(pChnCodeRefBuff, m_iChnSize) != m_iChnSize) {
        printf("---------readExtractTab: read error----\n");
        return false;
    }
    return true;
}

int MathSyncDriver::readKnowledgeIndex(int index, int *offset)
{
    *offset = -1;
    if (!m_pFile->at(m_iContentKnowTab + index)) {
        printf("---------readKnowledgeIndex: seek error----\n");
        return false;
    }
    char *buf = new char[4];
    if (m_pFile->readBlock(buf, 4) != 4) {
        printf("---------readKnowledgeIndex: read error----\n");
        return false;
    }
    *offset = convertCharToInt(buf, 4);
    if (buf)
        delete[] buf;
    return true;
}

int MathContentDir::getKnowAddr(int index)
{
    for (int i = 0; i < m_iCount; i++) {
        if (2 == m_mark.at(i)) {
            int count = m_number.at(i);
            if (index >= 0 && index < count)
                return m_knowAddr.at(index);
            return -1;
        }
    }
    return -1;
}

void Extract1byte(char *tab)
{
    extractstruct.ch = NewExtract1Char(extractstruct.bytePos + pExtraCodeBuff, tab);
    int bit = extractstruct.newBit % 8;
    char len = extractstruct.newBit / 8;
    short pos = extractstruct.bytePos + len;
    extractstruct.bytePos = pos;
    extractstruct.bit = bit;
    extractstruct.bitPos = pos * 8 + extractstruct.bit - 16;
}

int NewExtract1Char(char *src, char *tab);
int MathSyncDriver::readTestIndex(int index, int *offset)
{
    *offset = -1;
    if (!m_pFile->at(m_iContentTestTab + index)) {
        printf("---------readTestIndex: seek error----\n");
        return false;
    }
    char *buf = new char[4];
    if (m_pFile->readBlock(buf, 4) != 4) {
        printf("---------readTestIndex: read error----\n");
        return false;
    }
    *offset = convertCharToInt(buf, 4);
    if (buf)
        delete[] buf;
    return true;
}

bool MathSyncDriver::readLibIndex()
{
    m_pFile->at(96);
    char *buf = (char *)operator new(96);
    if (m_pFile->readBlock(buf, 96) != 96) {
        if (buf)
            operator delete(buf);
        printf("---------readLibIndex: 0----\n");
        return false;
    }
    m_iEngTab = convertCharToInt(buf, 3) + 64;
    m_iEngSize = convertCharToInt(buf + 3, 2);
    m_iChnTab = convertCharToInt(buf + 5, 3) + 64;
    m_iChnSize = convertCharToInt(buf + 8, 2);
    m_iContentTestTab = convertCharToInt(buf + 35, 3) + 64;
    m_iContentKnowTab = convertCharToInt(buf + 38, 3) + 64;
    m_iConfigTab = convertCharToInt(buf + 41, 3) + 64;
    m_iDirTab = *(int *)(buf + 56) + 64;
    m_iTestTab = *(int *)(buf + 60) + 64;
    m_iKnowTab = *(int *)(buf + 64) + 64;
    m_iConfigTestTab = *(int *)(buf + 68) + 64;
    m_iOtherTab = *(int *)(buf + 72) + 64;
    operator delete(buf);
    return true;
}

int ClearExtractStruct()
{
    extractstruct.bitPos = 0;
    extractstruct.bit = 0;
    extractstruct.newBit = 0;
    extractstruct.bytePos = 0;
    extractstruct.ch = 0;
    return 0;
}

QString ExtractByteString(char stop, char *src, int size, bool clear)
{
    QString str = "";
    pExtraCodeBuff = (char *)malloc(size);
    for (int i = 0; i < size; i++)
        pExtraCodeBuff[i] = src[i];
    if (clear)
        ClearExtractStruct();
    bool eng = true;
    while (extractstruct.bytePos <= size + 2) {
        if (eng)
            Extract1byte(pEngCodeRefBuff);
        else
            Extract1byte(pChnCodeRefBuff);
        if (extractstruct.ch != 2) {
            str += extractstruct.ch;
            if (extractstruct.ch == stop)
                break;
        } else {
            eng = !eng;
        }
    }
    free(pExtraCodeBuff);
    return str;
}

int MathContentDir::getTestStartIndex()
{
    for (int i = 0; i < m_iCount; i++) {
        if (m_mark.at(i) == 1)
            return m_start.at(i);
    }
    return 0;
}

int MathTestClass::getConfigTestAddr(int index)
{
    return index >= 0 && index < m_config.size() ? m_config[index] : -1;
}

void MathTestClass::init()
{
    m_bOk = false;
    m_strContent = "";
    m_strMain = "";
    m_strAnswer = "";
    m_strParse = "";
    m_strKnow = "";
    m_iType = 0;
    m_iScore = 0;
    m_strLevel = "";
    m_iLevel = 0;
    m_strPrompt = "";
    m_iIndex = 0;
    m_config.clear();
}
