// The number of the symbol for a node of MathML (libAskEdit.so).
#ifndef SYMBOLSELECT_H
#define SYMBOLSELECT_H

#include <qstring.h>
#include <qdom.h>

class SymbolSelect
{
public:
    static QString select(QDomNode node);
};

// One class per kind of node.
class MoMi
{
public:
    static QString select(QDomNode node);
};

class Mover
{
public:
    static QString select(QDomNode node);
};

class Mrow
{
public:
    static QString select(QDomNode node);

private:
    static QString parseMsubsupMrowMoMrow(QDomNodeList list);
    static QString parseMoMrowMoMrow(QDomNodeList list);
    static QString parseMunderoverMrow(QDomNodeList list);
    static QString parseMunderMrow(QDomNodeList list);
    static QString parseMfrac(QDomNodeList list);
    static QString parseMo_Hasmore(QDomNodeList list);
    static QString parseMunderover_Hasmore(QDomNodeList list);
};

class Mstyle
{
public:
    static QString select(QDomNode node);
};

class Msup
{
public:
    static QString select(QDomNode node);
};

class Mtable
{
public:
    static QString select(QDomNode node);
};

class Munder
{
public:
    static QString select(QDomNode node);
};

class Simple
{
public:
    static QString select(QDomNode node);
};

class ElectronExpressions
{
public:
    static QString select(QDomNode node);
};

#endif
