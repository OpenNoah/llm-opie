// Simple: the number of the symbol for <munderover>, <mfrac> and others whose name is enough> (libAskEdit.so).
#include "symbolselect.h"

#include <stdlib.h>

QString Simple::select(QDomNode node)
{
    static const QString table[21][2] = {
        { "munderover", "0006" },
        { "mfrac", "0007" },
        { "msqrt", "0008" },
        { "mroot", "0009" },
        { "mtext", "0012" },
        { "msubsup", "0003" },
        { "msub", "0001" },
        { "mlsub", "0021" },
        { "mlsup", "0022" },
        { "mlsublsup", "0023" },
        { "matomic", "2001" },
        { "electronic", "2002" },
        { "marrow", "2003" },
        { "muarrow", "2004" },
        { "mdarrow", "2005" },
        { "mbalance", "2006" },
        { "mubalance", "2007" },
        { "mdbalance", "2008" },
        { "mbalanceharu", "2009" },
        { "mubalanceharu", "2010" },
        { "mdbalanceharu", "2011" },
    };
    if (node.isNull())
        return QString::null;
    QString name = node.nodeName();
    for (int i = 0; i < 21; i++) {
        if (table[i][0] == name)
            return table[i][1];
    }
    return QString::null;
}
