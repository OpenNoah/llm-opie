// Msup: the number of the symbol for <msup> (libAskEdit.so).
#include "symbolselect.h"

QString Msup::select(QDomNode node)
{
    QString s;
    QDomNodeList list = node.childNodes();
    if (list.length() == 2) {
        QDomNode node1 = list.item(0);
        QDomNode node2 = list.item(1);
        if (node1.nodeName() == "mrow" && node2.nodeName() == "mo" && node2.toElement().text() == "&prime;")
            s = "0108";
        else
            s = "0002";
    }
    return s;
}
