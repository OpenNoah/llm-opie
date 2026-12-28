#include "nk2pub.h"
#include "pkgreader.h"

PKGReader::PKGReader(const QString &fileName)
{
    m_fileName = fileName;
}

PKGReader::~PKGReader()
{
}

/* The file name without directory and extension */
QString PKGReader::packageName()
{
    QString name = m_fileName.left(m_fileName.findRev('.'));
    name = name.right(name.length() - name.findRev('/') - 1);
    return name;
}
