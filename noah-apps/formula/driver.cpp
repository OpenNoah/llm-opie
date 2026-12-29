// The data file of 公式学习. Reconstructed from the vendor's binary.
#include <iostream>
#include <stdlib.h>
#include <string.h>
#include "driver.h"

NK2Driver::NK2Driver()
{
    openKuFile();       // the vendor goes on without the file and crashes
    initialize();
}

NK2Driver::~NK2Driver()
{
    closeKuFile();
    m_dirs->remove();
    delete m_header;
    m_header = 0;
    delete m_dirs;
    m_dirs = 0;
    delete m_info;
    m_info = 0;
    delete m_dirData;
    m_dirData = 0;
}

bool NK2Driver::openKuFile()
{
    QString path = getenv("OPIEDIR");
    if (path.right(1) != "/")
        path += "/";
    path += "data/formula/";
    path += "formula.bin";
    if (!QFile::exists(path)) {
        qWarning("Formula ku file is no exists!!!!");
#ifndef __mips__
        m_file = new QFile(path);       // not open: nothing is read from it
#endif
        return false;
    }
    m_file = new QFile(path);
    if (!m_file->open(IO_ReadOnly)) {
        qWarning("Formula ku file is open error!!!!");
        return false;
    }
    return true;
}

void NK2Driver::closeKuFile()
{
    m_file->close();
}

void NK2Driver::initialize()
{
    m_header = new KuHeader;
    m_dirs = new QList<NK2Dir>;
    m_dirs->setAutoDelete(true);
    m_textString = "";
    m_unused = "";
    m_display = QString::null;
    m_constant = QString::null;
    m_calculate = QString::null;
    m_info = new QList<QString>;
    m_info->append(&m_display);
    m_info->append(&m_constant);
    m_info->append(&m_calculate);
    m_dirData = new std::vector<QString>;
    m_current = -1;
    m_sum = 0;
    readHeaderInfo();
    m_dir = new NK2Dir;
    m_dir->setLevel(0);
    inntDirStruct(0, m_dir);
    m_dirs->append(m_dir);
}

// The bytes of a number, the lowest first. The vendor's slip: the fourth byte is the third.
int NK2Driver::convertBufferToInt(char *buf, int len)
{
    int value = 0;
    if (len > 0)
        value = buf[0] < 0 ? buf[0] + 256 : buf[0];
    if (len > 1) {
        int t = buf[1];
        if (t < 0)
            t += 256;
        value += t << 8;
    }
    if (len > 2) {
        int t = buf[2];
        if (t < 0)
            t += 256;
        value += t << 16;
    }
    if (len > 3) {
        int t = buf[2];
        if (t < 0)
            t += 256;
        value += t << 24;
    }
    return value;
}

void NK2Driver::readHeaderInfo()
{
    char buf[4];
    m_file->at(0);
    memset(m_header->name, 0, 8);
    m_file->readBlock(m_header->name, 8);
    memset(m_header->version, 0, 4);
    m_file->readBlock(m_header->version, 4);
    memset(buf, 0, sizeof(buf));
    m_file->readBlock(buf, 4);
    m_header->size = convertBufferToInt(buf, 4);
    memset(buf, 0, sizeof(buf));
    m_file->readBlock(buf, 2);
    m_header->type = convertBufferToInt(buf, 2);
    memset(m_header->reserved1, 0, 12);
    m_file->readBlock((char *)m_header->reserved1, 12);
    memset(&m_header->reserved2, 0, 2);
    m_file->readBlock((char *)&m_header->reserved2, 2);
    memset(buf, 0, sizeof(buf));
    m_file->readBlock(buf, 2);
    m_header->reserved3 = convertBufferToInt(buf, 2);
    memset(&m_header->reserved4, 0, 1);
    m_file->readBlock(&m_header->reserved4, 1);
    memset(m_header->reserved5, 0, 3);
    m_file->readBlock(m_header->reserved5, 3);
    memset(m_header->reserved6, 0, 26);
    m_file->readBlock((char *)m_header->reserved6, 26);
    memset(buf, 0, sizeof(buf));
    m_file->readBlock(buf, 3);
    m_dirAddr = convertBufferToInt(buf, 3) + 64;
    memset(buf, 0, sizeof(buf));
    m_file->readBlock(buf, 3);
    m_dirDataAddr = convertBufferToInt(buf, 3) + 64;
    memset(buf, 0, sizeof(buf));
    m_file->readBlock(buf, 3);
    m_formulaAddr = convertBufferToInt(buf, 3) + 64;
    memset(buf, 0, sizeof(buf));
    m_file->readBlock(buf, 3);
    m_pictureAddr = convertBufferToInt(buf, 3) + 64;
    memset(buf, 0, sizeof(buf));
    m_file->readBlock(buf, 3);
    m_textAddr = convertBufferToInt(buf, 3) + 64;
}

void NK2Driver::inntDirStruct(int addr, NK2Dir *dir)
{
    char buf[4];
    m_file->at(addr + m_dirAddr);
    memset(buf, 0, sizeof(buf));
    m_file->readBlock(buf, 3);
    dir->setUpperDirAddr(convertBufferToInt(buf, 3));
    memset(buf, 0, sizeof(buf));
    m_file->readBlock(buf, 2);
    int sum = convertBufferToInt(buf, 2);
    dir->setCurrDirItemSum(sum);
    memset(buf, 0, sizeof(buf));
    m_file->readBlock(buf, 3);
    dir->setCurrDirDataAddr(convertBufferToInt(buf, 3));
    for (int i = 0; i < sum; i++) {
        memset(buf, 0, sizeof(buf));
        m_file->readBlock(buf, 1);
        dir->addNextDirMarker(convertBufferToInt(buf, 1));
        memset(buf, 0, sizeof(buf));
        m_file->readBlock(buf, 3);
        dir->addNextDirAddr(convertBufferToInt(buf, 3));
    }
}

NK2Dir *NK2Driver::getCurrDir()
{
    return m_dir;
}

void NK2Driver::enterIntoNewDir(int addr)
{
    int level = m_dir->getLevel();
    m_dir = new NK2Dir;
    m_dir->setLevel(level + 1);
    inntDirStruct(addr, m_dir);
    m_dirs->append(m_dir);
}

void NK2Driver::leaveCurrDir()
{
    std::cout << "NK2Driver::leaveCurrDir(),count = " << m_dirs->count() << std::endl;
    if (!m_dirs->isEmpty()) {
        m_dirs->removeLast();
        m_dir = m_dirs->last();
    }
    std::cout << "NK2Driver::leaveCurrDir(),count = " << m_dirs->count() << std::endl;
}

void NK2Driver::readDirData(char *data, int addr)
{
    char buf[2];
    memset(buf, 0, sizeof(buf));
    m_file->at(addr);
    m_file->readBlock(buf, 2);
    m_file->readBlock(data, convertBufferToInt(buf, 2));
}

// The names of the entries, separated by tabs.
std::vector<QString> *NK2Driver::getDirData()
{
    char *data = new char[5120];
    char *name = new char[5120];
    QString str;
    memset(data, 0, 5120);
    memset(name, 0, 5120);
    readDirData(data, m_dir->getCurrDirDataAddr() + m_dirDataAddr);
    m_dirData->clear();
    int n = 0;
    int i = 0;
    while (true) {
        if (data[i] == '\t') {
            name[n] = 0;
            str = name;
            m_dirData->push_back(str);
            memset(name, 0, 5120);
            n = 0;
        } else if (data[i] == 0) {
            name[n] = 0;
            str = name;
            m_dirData->push_back(str);
            memset(name, 0, 5120);
            break;
        } else {
            name[n] = data[i];
            n++;
        }
        i++;
    }
    delete name;
    delete data;
    return m_dirData;
}

QList<QString> *NK2Driver::getFirstFormcal()
{
    if (m_dir->getNextDirMarker() == 1) {
        char buf[1];
        m_current = -1;
        m_file->at(m_dir->getNextDirAddr() + m_formulaAddr);
        memset(buf, 0, sizeof(buf));
        m_file->readBlock(buf, 1);
        m_sum = convertBufferToInt(buf, 1);
        readFormcalInfo(true);
        return m_info;
    }
    m_info->clear();
    return m_info;
}

QList<QString> *NK2Driver::getNextFormcal()
{
    if (m_dir->getNextDirMarker() == 1) {
        readFormcalInfo(true);
        return m_info;
    }
    m_info->clear();
    return m_info;
}

QList<QString> *NK2Driver::getPreviousFormcal()
{
    if (m_dir->getNextDirMarker() == 1) {
        readFormcalInfo(false);
        return m_info;
    }
    m_info->clear();
    return m_info;
}

// A formula: text, constants and equations, the first two end with a tab, the last with 0.
void NK2Driver::readFormcalInfo(bool next)
{
    char *data = new char[5120];
    char buf[4];
    memset(data, 0, 5120);
    if (m_current != -1) {
        if (next) {
            m_current++;
            if (m_current >= m_sum)
                m_current = 0;
        } else {
            m_current--;
            if (m_current < 0)
                m_current = m_sum - 1;
        }
    } else
        m_current = 0;
    int addr = m_dir->getNextDirAddr();
    addr += m_formulaAddr + 1;
    m_file->at(addr + m_current * 3);
    memset(buf, 0, sizeof(buf));
    m_file->readBlock(buf, 3);
    m_file->at(convertBufferToInt(buf, 3) + m_formulaAddr);
    int n = 0;
    while (true) {
        memset(buf, 0, sizeof(buf));
        if (m_file->readBlock(buf, 1) != 1) {
            std::cout << "Read file display information Error!!!" << std::endl;
            break;
        }
        if (buf[0] == '\t')
            break;
        data[n++] = buf[0];
    }
    m_display = tr(data);
    memset(data, 0, 5120);
    n = 0;
    while (true) {
        memset(buf, 0, sizeof(buf));
        if (m_file->readBlock(buf, 1) != 1)
            break;
        if (buf[0] == '\t') {
            data[n] = 0;
            break;
        }
        data[n++] = buf[0];
    }
    m_constant = data;
    memset(data, 0, 5120);
    n = 0;
    do {
        memset(buf, 0, sizeof(buf));
        if (m_file->readBlock(buf, 1) != 1) {
            std::cout << "Read file calcultor information Error!!!" << std::endl;
            break;
        }
        data[n++] = buf[0];
    } while (buf[0] != 0);
    for (int i = 0; data[i]; i++) {
        if (data[i] == '=' && data[i + 1] == '\r') {
            memset(data, 0, 5120);
            break;
        }
    }
    m_calculate = data;
    memset(data, 0, 5120);
    delete data;
}

QPixmap *NK2Driver::getHuaXiePixmap()
{
    if (m_dir->getNextDirMarker() != 2) {
        return &m_pixmap;
    }
    char buf[4];
    int addr = m_dir->getNextDirAddr() + m_pictureAddr;
    m_file->at(addr);
    std::cout << "--picture pos = " << addr << std::endl;
    memset(buf, 0, sizeof(buf));
    m_file->readBlock(buf, 2);
    int len = convertBufferToInt(buf, 2);
    char *data = new char[len + 1];
    memset(data, 0, len + 1);
    m_file->readBlock(data, len);
    if (!m_pixmap.loadFromData((uchar *)data, len, ".gif"))
        std::cout << "QPixmap load error!!!" << std::endl;
    delete data;
    return &m_pixmap;
}

QString *NK2Driver::getTextString()
{
    if (m_dir->getNextDirMarker() != 3) {
        m_textString = "";
        return &m_textString;
    }
    char buf[4];
    int addr = m_dir->getNextDirAddr();
    m_file->at(addr + m_textAddr);
    memset(buf, 0, sizeof(buf));
    m_file->readBlock(buf, 2);
    int len = convertBufferToInt(buf, 2);
    char *data = new char[len + 1];
    memset(data, 0, len + 1);
    m_file->readBlock(data, len);
    m_textString = data;
    delete data;
    return &m_textString;
}
