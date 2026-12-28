#include <stdio.h>
#include <string.h>

#include "readzip.h"

#define ENTRY 12
#define HEAD 48

int lowhigh2highlow(unsigned char *p, int n)
{
    int value = 0;
    for (int i = 0; i < n; i++)
        value += *p++ << (i * 8);
    return value;
}

CReadZip::CReadZip(const char *file)
{
    m_type = -1;
    m_error = 0;
    m_mark[0] = 0;
    m_version[0] = 0;
    m_count = 0;
    m_info[0] = 0;
    m_info[1] = 0;
    m_info[2] = 0;
    m_info[3] = 0;              /* Vendor bug: the other four are not set */
#ifndef __mips__
    memset(m_info, 0, sizeof(m_info));
#endif
    m_indexSize = 0;
    m_names = 0;
    m_index = 0;
    m_file = 0;
    if (!file) {
        m_error = 4;
        return;
    }
    int n = strlen(file) + 1;
    m_file = new char[n];
    memset(m_file, 0, n);
    if (m_file)
        strcpy(m_file, file);
    else
        m_error = 4;
    loadHead();
}

CReadZip::~CReadZip()
{
    if (m_file) {
        delete[] m_file;
        m_file = 0;
    }
    if (m_names) {
        delete[] m_names;
        m_names = 0;
    }
    if (m_index) {
        delete[] m_index;
        m_index = 0;
    }
}

/* Everything below the folder: from its own entry down and up while the names begin with it */
int CReadZip::getFolderList(const char *folder, std::vector<tagFolderItem> *items)
{
    char path[258] = "";
    if (m_error != 0)
        return m_error;
    if (!folder || strlen(folder) > 255 || !items)
        return 1;
    if (folder[0] == '/') {
        strcpy(path, folder);
    } else {
        path[0] = '/';
        strcpy(path + 1, folder);
    }
    if (folder[strlen(folder) - 1] != '/')
        path[strlen(path)] = '/';
    items->clear();

    int low = 1, high = m_count;
    while (low <= high) {
        int mid = (low + high) / 2;
        char name[256];
        unsigned int start = lowhigh2highlow((unsigned char *)m_index + mid * ENTRY - 12, 4);
        int offset = lowhigh2highlow((unsigned char *)m_index + mid * ENTRY - 8, 4);
        int size = lowhigh2highlow((unsigned char *)m_index + mid * ENTRY - 4, 4);
        memset(name, 0, 256);
        for (int i = 0; m_names[start + i] != '\r' && m_names[start + i] && i < 256; i++)
            name[i] = m_names[start + i];
        int r = strcmp(path, name);
        if (r == 0) {
            tagFolderItem item;
            for (int k = mid - 1; k > 0; k--) {
                start = lowhigh2highlow((unsigned char *)m_index + k * ENTRY - 12, 4);
                item.offset = lowhigh2highlow((unsigned char *)m_index + k * ENTRY - 8, 4);
                item.size = lowhigh2highlow((unsigned char *)m_index + k * ENTRY - 4, 4);
                memset(item.name, 0, 256);
                for (int i = 0; m_names[start + i] != '\r' && m_names[start + i] && i < 256; i++)
                    item.name[i] = m_names[start + i];
                if (strncmp(path, item.name, strlen(path)) != 0)
                    break;
                if (item.name[strlen(item.name) - 1] == '/')
                    item.isFile = 0;
                else
                    item.isFile = 1;
                items->push_back(item);
            }
            for (int k = mid + 1; k <= m_count; k++) {
                start = lowhigh2highlow((unsigned char *)m_index + k * ENTRY - 12, 4);
                item.offset = lowhigh2highlow((unsigned char *)m_index + k * ENTRY - 8, 4);
                item.size = lowhigh2highlow((unsigned char *)m_index + k * ENTRY - 4, 4);
                memset(item.name, 0, 256);
                for (int i = 0; (m_names + start)[i] != '\r' && (m_names + start)[i] && i < 256; i++)
                    item.name[i] = (m_names + start)[i];
                if (strncmp(path, item.name, strlen(path)) != 0)
                    break;
                if (item.name[strlen(item.name) - 1] == '/')
                    item.isFile = 0;
                else
                    item.isFile = 1;
                items->push_back(item);
            }
            return 0;
        }
        if (r < 0)
            high = mid - 1;
        else
            low = mid + 1;
    }
    return 4;
}

int CReadZip::search_file(const char *name, int *offset, int *size)
{
    int error = m_error;
    if (error != 0)
        return error;
    int low = 1, high = m_count;
    while (low <= high) {
        int mid = (low + high) / 2;
        char path[1024];
        unsigned int start = lowhigh2highlow((unsigned char *)m_index + mid * ENTRY - 12, 4);
        int fileOffset = lowhigh2highlow((unsigned char *)m_index + mid * ENTRY - 8, 4);
        int fileSize = lowhigh2highlow((unsigned char *)m_index + mid * ENTRY - 4, 4);
        memset(path, 0, 1024);
#ifdef __mips__
        for (int i = 0; m_names[start + i] != '\r' && m_names[start + i]; i++)
#else
        for (int i = 0; m_names[start + i] != '\r' && m_names[start + i] && i < 1023; i++)
#endif
            path[i] = m_names[start + i];
        int r;
        if (name[0] == '/')
            r = strcmp(name, path);
        else
            r = strcmp(name, path + 1);
        if (r == 0) {
            *offset = fileOffset;
            *size = fileSize;
            return error;
        }
        if (r < 0)
            high = mid - 1;
        else
            low = mid + 1;
    }
    error = 4;
    return error;
}

void CReadZip::loadHead()
{
    if (!m_file) {
        m_error = 4;
        return;
    }
    FILE *f = fopen(m_file, "rb");
    if (!f) {
        m_error = 4;
        return;
    }
    fseek(f, -HEAD, SEEK_END);
    unsigned char head[HEAD];
    int j;
    if (fread(head, 1, HEAD, f) != HEAD) {
        m_error = 2;
    } else {
        int i;
        for (i = 0, j = 0; j < 4; i++, j++)
            m_mark[j] = head[i];
        /* Vendor: the mark ends at m_version[0], which is 0 until now */
        if (strcmp(m_mark, "NOAH") == 0 || strcmp(m_mark, "TEST") == 0) {
            m_type = 0;
        } else if (strcmp(m_mark, "HIST") == 0) {
            m_type = 1;
        } else if (strcmp(m_mark, "GEOG") == 0) {
            m_type = 2;
        } else if (strcmp(m_mark, "POLI") == 0) {
            m_type = 3;
        } else if (strcmp(m_mark, "BIOL") == 0) {
            m_type = 4;
        } else {
            m_error = 2;
            fclose(f);
            return;
        }
        for (j = 0; j < 4; i++, j++)
            m_version[j] = head[i];
        m_count = lowhigh2highlow(head + 8, 4);
        m_info[0] = lowhigh2highlow(head + 12, 4);
        m_info[1] = lowhigh2highlow(head + 16, 4);
        m_info[2] = lowhigh2highlow(head + 20, 4);
        m_info[3] = lowhigh2highlow(head + 24, 4);
        m_info[4] = lowhigh2highlow(head + 28, 4);
        m_info[5] = lowhigh2highlow(head + 32, 4);
        m_info[6] = lowhigh2highlow(head + 36, 4);
        m_info[7] = lowhigh2highlow(head + 40, 4);
        m_indexSize = lowhigh2highlow(head + 44, 4);
    }
    fclose(f);
}

bool CReadZip::init()
{
    if (m_error != 0)
        return false;
    loadData();
    return m_error == 0;
}

void CReadZip::loadData()
{
    if (m_error != 0)
        return;
    if (m_names) {
        delete[] m_names;
        m_names = 0;
    }
    if (m_index) {
        delete[] m_index;
        m_index = 0;
    }
    FILE *f = fopen(m_file, "rb");
    if (!f) {
        m_error = 3;
        return;
    }
    fseek(f, -m_indexSize, SEEK_END);
    m_index = new char[m_count * ENTRY + 1];
    memset(m_index, 0, m_count * ENTRY + 1);
    fread(m_index, 1, m_count * ENTRY, f);
    m_names = new char[m_indexSize - HEAD - m_count * ENTRY + 1];
    memset(m_names, 0, m_indexSize - HEAD - m_count * ENTRY + 1);
    fread(m_names, 1, m_indexSize - HEAD - m_count * ENTRY, f);
    fclose(f);
}

char *CReadZip::zipFileName()
{
    return m_file;
}

bool CReadZip::isValid()
{
    return m_error == 0;
}
