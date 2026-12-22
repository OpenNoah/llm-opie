/*
 * mapstrlistbox.h: MapStrListBox, a list box that keeps a string (a file's
 * path) for every item.
 *
 * Reconstructed from the vendor binary (sizeof 0xc8); the member's name is
 * ours.
 */
#ifndef MAPSTRLISTBOX_H
#define MAPSTRLISTBOX_H

#include <qlistbox.h>
#include <qmap.h>
#include <qstring.h>

class MapStrListBox : public QListBox
{
    Q_OBJECT
public:
    MapStrListBox(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~MapStrListBox();

    void clear();
    void insertItem(QString path, const QString &text, int index = -1);
    QString PATH(const QListBoxItem *item);

private:
    QMap<QListBoxItem *, QString> *m_pMap;  /* +0xc4 */
};

#endif
