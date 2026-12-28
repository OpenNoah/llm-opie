// Mtable: the number of the symbol for <mtable>: "06", the rows, "0", the columns (libAskEdit.so).
#include "symbolselect.h"

QString Mtable::select(QDomNode node)
{
    QString s;
    if (node.isNull())
        return s;
    int rows = 0;
    int cols = 0;
    QDomNodeList list = node.childNodes();
    if (list.length() != 0) {
        rows = list.length();
        QDomNode row = list.item(0);
        if (!row.isNull() && row.nodeName() == "mtr") {
            if (row.childNodes().length() != 0)
                cols = row.childNodes().length();
        }
    }
    QString cmd = "06";
    QString num = "";
    num.sprintf("%d", rows);
    cmd += num;
    num = "";
    num.sprintf("0%d", cols);
    cmd += num;
    if (rows == 2 && cols == 1)
        s = "0602";
    else
        s = cmd;
    return s;
}
