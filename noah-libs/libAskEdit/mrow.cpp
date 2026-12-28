// Mrow: the number of the symbol for <mrow> (libAskEdit.so).
#include "symbolselect.h"

QString Mrow::select(QDomNode node)
{
    QString s = "0010";
    QDomNodeList list = node.childNodes();
    if (list.length() == 0)
        return s;
    int n = list.length();
    if (n == 4) {
        QDomNode node1 = list.item(0);
        QDomNode node2 = list.item(1);
        QDomNode node3 = list.item(2);
        QDomNode node4 = list.item(3);
        if (node1.nodeName() == "msubsup" && node2.nodeName() == "mrow" && node3.nodeName() == "mo" && node4.nodeName() == "mrow")
            s = parseMsubsupMrowMoMrow(list);
        else if (node1.nodeName() == "mo" && node2.nodeName() == "mrow" && node3.nodeName() == "mo" && node4.nodeName() == "mrow")
            s = parseMoMrowMoMrow(list);
    } else if (n == 2) {
        QDomNode node1 = list.item(0);
        QDomNode node2 = list.item(1);
        QString name1 = node1.nodeName();
        QString name2 = node2.nodeName();
        if (name1 == "munderover" && name2 == "mrow")
            s = parseMunderoverMrow(list);
        else if (name1 == "munder" && name2 == "mrow")
            s = parseMunderMrow(list);
    } else if (n == 1) {
        QDomNode node1 = list.item(0);
        if (node1.nodeName() == "mfrac")
            s = parseMfrac(list);
    }
    if (s == "0010" && n >= 2) {
        QDomNode node1 = list.item(0);
        if (node1.nodeName() == "munderover")
            s = parseMunderover_Hasmore(list);
        else if (node1.nodeName() == "mo")
            s = parseMo_Hasmore(list);
    }
    return s;
}

QString Mrow::parseMunderover_Hasmore(QDomNodeList list)
{
    QString s = "0010";
    QDomNode node = list.item(0);
    QDomNodeList children = node.childNodes();
    if (children.length() >= 3) {
        QDomNode node1 = children.item(0);
        QDomNode node2 = children.item(1);
        QDomNode node3 = children.item(2);
        if (node1.nodeName() == "mo" && node2.nodeName() == "mrow" && node3.nodeName() == "mrow" && node1.toElement().text() == "&sum;")
            s = "0501";
    }
    return s;
}

QString Mrow::parseMo_Hasmore(QDomNodeList list)
{
    QString s = "0010";
    QDomNode node = list.item(0);
    if (node.toElement().text() == "&nabla;&sdot;")
        s = "0508";
    else if (node.toElement().text() == "&nabla;")
        s = "0507";
    else if (node.toElement().text() == "&nabla;&times;")
        s = "0509";
    return s;
}

QString Mrow::parseMfrac(QDomNodeList list)
{
    QString s = "0010";
    QDomNode node = list.item(0);
    QDomNodeList children = node.childNodes();
    if (children.length() == 2) {
        QDomNode node1 = children.item(0);
        QDomNode node2 = children.item(1);
        if (node1.nodeName() == "mrow" && node2.nodeName() == "mrow") {
            QDomNodeList list1 = node1.childNodes();
            QDomNodeList list2 = node2.childNodes();
            if (list1.length() == 1 && list2.length() >= 2) {
                QDomNode mo1 = list1.item(0);
                QDomNode mo2 = list2.item(0);
                if (mo1.nodeName() == "mo" && mo2.nodeName() == "mo") {
                    if (mo1.toElement().text() == "&DifferentialD;" && mo2.toElement().text() == "&DifferentialD;")
                        s = "0402";
                    else if (mo1.toElement().text() == "&part;" && mo2.toElement().text() == "&part;")
                        s = "0403";
                }
            }
        }
    }
    return s;
}

QString Mrow::parseMunderMrow(QDomNodeList list)
{
    QString s = "0010";
    QDomNodeList children = list.item(0).childNodes();
    if (children.length() == 2) {
        QDomNode node1 = children.item(0);
        QDomNode node2 = children.item(1);
        if (node1.nodeName() == "mo" && node2.nodeName() == "mrow") {
            if (node1.toElement().text() == "&prod;")
                s = "0504";
        }
    }
    return s;
}

QString Mrow::parseMunderoverMrow(QDomNodeList list)
{
    QString s = "0010";
    QDomNode node = list.item(0).firstChild();
    if (node.toElement().text() == "&prod;")
        s = "0503";
    return s;
}

QString Mrow::parseMoMrowMoMrow(QDomNodeList list)
{
    QString s = "0010";
    QDomNode node1 = list.item(0);
    QDomNode node2 = list.item(2);
    if (node1.toElement().text() == "&int;" && node2.toElement().text() == "&DifferentialD;")
        s = "0404";
    return s;
}

QString Mrow::parseMsubsupMrowMoMrow(QDomNodeList list)
{
    QString s = "0010";
    QDomNode node1 = list.item(0);
    QDomNode node2 = list.item(2);
    if (node2.toElement().text() == "&DifferentialD;") {
        QDomNodeList children = node1.childNodes();
        if (children.length() == 3) {
            QDomNode child1 = children.item(0);
            QDomNode child2 = children.item(1);
            QDomNode child3 = children.item(2);
            if (child2.nodeName() == "mrow" && child3.nodeName() == "mrow") {
                if (child1.nodeName() == "mo" && child1.toElement().text() == "&int;")
                    s = "0405";
            }
        }
    }
    return s;
}
