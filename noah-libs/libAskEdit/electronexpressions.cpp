// ElectronExpressions: the number of the symbol for <electronExpressions> (libAskEdit.so).
#include "symbolselect.h"

QString ElectronExpressions::select(QDomNode node)
{
    qDebug("QString ElectronExpressions::select(QDomNode node)");
    static const QString table[5][2] = {
        { "1-2", "2013" },
        { "1-4", "2015" },
        { "1-6", "2016" },
        { "1-8", "2012" },
        { "2-10", "2014" },
    };
    QString s = "";
    if (node.isElement()) {
        QDomNamedNodeMap map = node.attributes();
        QDomNode atomic = map.namedItem("atomic");
        QDomNode electron = map.namedItem("electron");
        QString value1 = atomic.isNull() ? QString("") : atomic.nodeValue();
        QString value2 = electron.isNull() ? QString("") : electron.nodeValue();
        QString value = value1 + "-" + value2;
        qDebug(("value: " + value).latin1());
        for (int i = 0; i < 5; i++) {
            if (table[i][0] == value) {
                s = table[i][1];
                break;
            }
        }
    }
    qDebug(("name: " + s).latin1());
    return s;
}
