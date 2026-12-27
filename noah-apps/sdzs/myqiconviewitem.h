// MyQIconViewItem: an icon with the path of its package.

#ifndef MYQICONVIEWITEM_H
#define MYQICONVIEWITEM_H

#include <qiconview.h>

class MyQIconViewItem : public QIconViewItem
{
public:
    MyQIconViewItem(QIconView *parent, const QString &text);
    MyQIconViewItem(QIconView *parent, const QString &text, const QPixmap &icon);
    ~MyQIconViewItem();
    virtual void setKey(const QString &key);
    QString key();

private:
    QString m_path;
};

#endif
