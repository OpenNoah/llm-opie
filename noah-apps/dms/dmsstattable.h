// DMSStatTable: the statistics table of libdms. Only what bin/dms uses is declared; the class
// itself belongs to the reconstruction of libdms (sizeof 356, members unknown so far).
#ifndef DMSSTATTABLE_H
#define DMSSTATTABLE_H

#include "nmqwidget.h"
#include <qstring.h>

class DMSStatTable : public NMQWidget
{
public:
    DMSStatTable(QWidget *parent = 0, char *name = 0, WFlags f = 0);
    ~DMSStatTable();
    void ReadDataFromFile(const QString &fileName);
    void showTable(bool flag);

private:
    char m_members[356 - sizeof(NMQWidget)];        // stand-in
};

#endif
