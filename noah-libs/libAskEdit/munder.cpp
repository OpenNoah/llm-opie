// Munder: the number of the symbol for <munder> (libAskEdit.so).
#include "symbolselect.h"

QString Munder::select(QDomNode node)
{
    QString s;
    QDomNodeList list = node.childNodes();
    if (list.length() == 2) {
        QDomNode node1 = list.item(0);
        QDomNode node2 = list.item(1);
        if (node1.nodeName() == "mrow" && node2.nodeName() == "mrow") {
            QDomNode child = node1.firstChild();
            if (!child.isNull() && child.nodeName() == "mi" && child.toElement().text() == "lim") {
                QDomNodeList list2 = node2.childNodes();
                if (list2.length() != 0) {
                    for (uint i = 0; i < list2.length(); i++) {
                        QDomNode n = list2.item(i);
                        if (!n.isNull() && n.nodeName() == "mo" && n.toElement().text() == "&rarr;") {
                            s = "0401";
                            break;
                        }
                    }
                }
            } else
                s = "0004";
        }
    }
    return s;
}
