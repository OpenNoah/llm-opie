// MyQIconViewItem (see myqiconviewitem.h).

#include "myqiconviewitem.h"

MyQIconViewItem::MyQIconViewItem(QIconView *parent, const QString &text)
    : QIconViewItem(parent, text)
{
    m_path = QString::null;
}

MyQIconViewItem::MyQIconViewItem(QIconView *parent, const QString &text, const QPixmap &icon)
    : QIconViewItem(parent, text, icon)
{
    m_path = QString::null;
}

MyQIconViewItem::~MyQIconViewItem()
{
}

void MyQIconViewItem::setKey(const QString &key)
{
    m_path = key;
}

QString MyQIconViewItem::key()
{
    return m_path;
}
