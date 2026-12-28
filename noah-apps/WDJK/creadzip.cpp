#include <stdio.h>
#include <string.h>
#include "creadzip.h"
#include <qpe/noahrootfs.h>

enum { HeadSize = 48, EntrySize = 12 };

int lowhigh2highlow(unsigned char *p, int len)
{
    int value = 0;
    for (int i = 0; i < len; i++) {
        value += *p << (i * 8);
        p++;
    }
    return value;

}

CReadZip::CReadZip(const char *path)
{
    m_error = 0;
    m_mark[0] = 0;
    m_version[0] = 0;
    m_fileNum = 0;
    m_head1 = 0;
    m_head2 = 0;
    m_head3 = 0;
    m_head4 = 0;
    m_tableSize = 0;
    m_names = 0;
    m_table = 0;
    m_path = 0;
    if (path == 0) {
        m_error = 10003;
        return;
    }
    int len = strlen(path) + 1;
    m_path = new char[len];
    memset(m_path, 0, len);
    if (m_path == 0)
        m_error = 10003;
    else
        strcpy(m_path, path);
    loadHead();
}

CReadZip::~CReadZip()
{
    if (m_path) {
        delete[] m_path;
        m_path = 0;
    }
    if (m_names) {
        delete[] m_names;
        m_names = 0;
    }
    if (m_table) {
        delete[] m_table;
        m_table = 0;
    }
}

bool CReadZip::isValid()
{
    return m_error == 0;
}

const char *CReadZip::path()
{
    return m_path;
}

bool CReadZip::init()
{
    if (m_error)
        return false;
    loadData();
    return m_error == 0;
}

void CReadZip::loadHead()
{
    unsigned char head[HeadSize];
    FILE *fp;
    if (m_path == 0) {
        m_error = 10003;
        return;
    }
    fp = fopen(NOAH_PATH_C(m_path), "rb");
    if (fp == 0) {
        m_error = 10003;
        return;
    }
    fseek(fp, -HeadSize, SEEK_END);
    if (fread(head, 1, HeadSize, fp) != HeadSize) {
        m_error = 10001;
    } else {
        int i;
        for (i = 0; i < 4; i++)
            m_mark[i] = head[i];
        if (strcmp(m_mark, "SENT") != 0) {
            m_error = 10001;
            fclose(fp);
            return;
        }
        for (i = 0; i < 4; i++)
            m_version[i] = head[4 + i];
        m_fileNum = lowhigh2highlow(head + 8, 4);
        m_head1 = lowhigh2highlow(head + 12, 4);
        m_head2 = lowhigh2highlow(head + 16, 4);
        m_head3 = lowhigh2highlow(head + 20, 4);
        m_head4 = lowhigh2highlow(head + 24, 4);
        m_head5 = lowhigh2highlow(head + 28, 4);
        m_head6 = lowhigh2highlow(head + 32, 4);
        m_head7 = lowhigh2highlow(head + 36, 4);
        m_head8 = lowhigh2highlow(head + 40, 4);
        m_tableSize = lowhigh2highlow(head + 44, 4);
    }
    fclose(fp);
}

struct Entry { int a, b, c; };
void CReadZip::loadData()
{
    if (m_error)
        return;
    if (m_names) {
        delete[] m_names;
        m_names = 0;
    }
    if (m_table) {
        delete[] m_table;
        m_table = 0;
    }
    FILE *fp = fopen(NOAH_PATH_C(m_path), "rb");
    if (fp == 0) {
        m_error = 10002;
        return;
    }
    fseek(fp, -m_tableSize, SEEK_END);
    m_table = new unsigned char[m_fileNum * EntrySize + 1];
    memset(m_table, 0, m_fileNum * EntrySize + 1);
    fread(m_table, 1, m_fileNum * EntrySize, fp);
    m_names = new char[m_tableSize - HeadSize - m_fileNum * EntrySize + 1];
    memset(m_names, 0, m_tableSize - HeadSize - m_fileNum * EntrySize + 1);
    fread(m_names, 1, m_tableSize - HeadSize - m_fileNum * EntrySize, fp);
    fclose(fp);
}

// The names are sorted and start with '/'; each ends with a carriage return.
int CReadZip::search_file(const char *name, int *offset, int *size)
{
    if (m_error)
        return m_error;
    int low = 1, high = m_fileNum;
    while (low <= high) {
        int mid = (low + high) / 2;
        int nameOffset = lowhigh2highlow(m_table + (mid - 1) * EntrySize, 4);
        int fileOffset = lowhigh2highlow(m_table + (mid - 1) * EntrySize + 4, 4);
        int fileSize = lowhigh2highlow(m_table + (mid - 1) * EntrySize + 8, 4);
        char buf[1024];
        memset(buf, 0, 1024);
        for (int i = 0; m_names[nameOffset + i] != '\r' && m_names[nameOffset + i] != 0; i++)
            buf[i] = m_names[nameOffset + i];
        int cmp;
        if (name[0] == '/')
            cmp = strcmp(name, buf);
        else
            cmp = strcmp(name, buf + 1);
        if (cmp == 0) {
            *offset = fileOffset;
            *size = fileSize;
            return 0;
        }
        if (cmp < 0)
            high = mid - 1;
        else
            low = mid + 1;
    }
    return 10003;
}
