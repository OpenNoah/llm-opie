// SymbolSelect: the number of the symbol for a node of MathML (libAskEdit.so).
#include "symbolselect.h"

QString SymbolSelect::select(QDomNode node)
{
    QString name = node.nodeName();
    QString s;
    if (name == "mrow")
        s = Mrow::select(node);
    else if (name == "mi" || name == "mo")
        s = MoMi::select(node);
    else if (name == "mover")
        s = Mover::select(node);
    else if (name == "mstyle")
        s = Mstyle::select(node);
    else if (name == "msup")
        s = Msup::select(node);
    else if (name == "mtable")
        s = Mtable::select(node);
    else if (name == "munder")
        s = Munder::select(node);
    else if (name == "electronExpressions")
        s = ElectronExpressions::select(node);
    else
        s = Simple::select(node);
    return s;
}
