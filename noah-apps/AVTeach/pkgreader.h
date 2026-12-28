#ifndef PKGREADER_H
#define PKGREADER_H

#include <qstring.h>

class PKGReader
{
public:
    PKGReader(const QString &fileName);
    virtual ~PKGReader();
    QString packageName();
    QString fileName() { return m_fileName; }

    QString m_fileName;
};

#endif
