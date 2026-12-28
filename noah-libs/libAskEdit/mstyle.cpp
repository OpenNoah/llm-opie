// Mstyle: the number of the symbol for <mstyle> (libAskEdit.so).
#include "symbolselect.h"

QString Mstyle::select(QDomNode node)
{
    QString s;
    QDomAttr attr = node.toElement().attributeNode("displaystyle");
    if (attr.isNull())
        s = "0011";
    else
        s = "0502";
    return s;
}
