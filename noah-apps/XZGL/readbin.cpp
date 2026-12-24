/*
 * readbin.cpp: CReadBin, the header of xzgl.bin (see readbin.h).
 *
 * Reconstructed from the vendor binary. Numbers are little endian, of 2 to 4 bytes.
 */
#include <qpe/noahrootfs.h>      // NOAH_PATH_C: host builds
#include <stdio.h>
#include <math.h>
#include <qfile.h>
#include <qobject.h>
#include "readbin.h"

CReadBin::CReadBin(QString &file)
    : m_file(file)
{
    m_error = 0;
    m_error = parse();
}

CReadBin::CReadBin(const char *file)
    : m_file(file)
{
    m_error = 0;
    m_error = parse();
}

CReadBin::~CReadBin()
{
}

int CReadBin::setFile(const QString &file)
{
    m_file = file;
    return parse();
}

int CReadBin::parse()
{
    if (m_file == QString::null || !QFile::exists(m_file))
        return NotExist;
    FILE *fp = fopen(NOAH_PATH_C(m_file.latin1()), "rb");
    if (fp == NULL)
        return OpenFailed;

    unsigned char buf[16];
    int i, n;
    fseek(fp, 0, SEEK_SET);
    n = fread(buf, 1, 8, fp);
    buf[n] = 0;
    m_type = (char *)buf;
    if (m_type != ".bin") {
        fclose(fp);
        return UnknownType;
    }
    n = fread(buf, 1, 4, fp);
    buf[n] = 0;
    m_version = (char *)buf;
    if (m_version > QString("V%1.%2").arg(1).arg(0)) {
        fclose(fp);
        return BadVersion;
    }

    n = fread(buf, 1, 4, fp);
    buf[n] = 0;
    m_fileSize = 0;
    for (i = 0; i < n; i++)
        m_fileSize += (int)(buf[i] * pow(16, i * 2));

    n = fread(buf, 1, 2, fp);
    buf[n] = 0;
    m_headSize = 0;
    for (i = 0; i < n; i++)
        m_headSize += (int)(buf[i] * pow(16, i * 2));

    n = fread(buf, 1, 12, fp);
    buf[n] = 0;
    m_date = (char *)buf;

    n = fread(buf, 1, 2, fp);
    buf[n] = 0;
    m_id1 = 0;
    for (i = 0; i < n; i++)
        m_id1 += (int)(buf[i] * pow(16, i * 2));

    n = fread(buf, 1, 2, fp);
    buf[n] = 0;
    m_id2 = 0;
    for (i = 0; i < n; i++)
        m_id2 += (int)(buf[i] * pow(16, i * 2));

    fread(&m_flag[0], 1, 1, fp);
    fread(&m_flag[1], 1, 1, fp);
    fread(&m_flag[2], 1, 1, fp);
    fread(&m_flag[3], 1, 1, fp);

    char *title = new char[m_headSize - 38 + 1];
    fread(title, 1, m_headSize - 38, fp);
    title[m_headSize - 38] = 0;
    m_title = title;
    delete[] title;

    n = fread(buf, 1, 3, fp);
    buf[n] = 0;
    m_catalogOffset = 0;
    for (i = 0; i < n; i++)
        m_catalogOffset += (int)(buf[i] * pow(16, i * 2));

    n = fread(buf, 1, 3, fp);
    buf[n] = 0;
    m_dataOffset = 0;
    for (i = 0; i < n; i++)
        m_dataOffset += (int)(buf[i] * pow(16, i * 2));

    fclose(fp);
    return 0;
}

QString CReadBin::ErrMsg(int err)
{
    switch (err) {
    case NotExist:
        return QObject::tr("文件不存在！");
    case OpenFailed:
        return QObject::tr("打开文件失败！");
    case UnknownType:
        return QObject::tr("未知类型文件！");
    case BadVersion:
        return QObject::tr("文件版本不兼容！");
    }
    return QString::null;
}
