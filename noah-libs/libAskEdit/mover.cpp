// Mover: the number of the symbol for <mover> (libAskEdit.so).
#include "symbolselect.h"

QString Mover::select(QDomNode node)
{
    static const QString table[10][2] = {
        { "&macr;", "0101" },
        { "&rarr;", "0102" },
        { "&rharu;", "0103" },
        { "&harr;", "0104" },
        { "&cub;", "0105" },
        { "&dot;", "0109" },
        { "&ddot;", "0110" },
        { "&tilde;", "0107" },
        { "&hat;", "0106" },
        { "&arc;", "0111" },
    };
    QString s;
    QDomNodeList list = node.childNodes();
    if (list.length() == 2) {
        QDomNode node1 = list.item(0);
        QDomNode node2 = list.item(1);
        QString name1 = node1.nodeName();
        QString name2 = node2.nodeName();
        if (name1 == "mrow" && name2 == "mrow")
            s = "0005";
        else if (name1 == "mrow" && name2 == "mo") {
            QString text = node2.toElement().text();
            for (int i = 0; i < 10; i++) {
                if (table[i][0] == text) {
                    s = table[i][1];
                    break;
                }
            }
        }
    }
    return s;
}
