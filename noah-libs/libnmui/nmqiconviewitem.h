/*
 * nmqiconviewitem.h -- libnmui's QIconViewItem with a highlighted current item.
 * Same declarations as the vendor's SDK header (noahmobile/nmqiconviewitem.h).
 */
#ifndef _NMQICONVIEWITEM_H_
#define _NMQICONVIEWITEM_H_
#include <stdio.h>
#include <stdlib.h>
#include <qbrush.h>
#include <qpalette.h>
#include <qiconview.h>

class NMQIconViewItem : public QIconViewItem
{
  public:

	NMQIconViewItem(QIconView * parent );
	NMQIconViewItem(QIconView * parent, QIconViewItem * after );
	NMQIconViewItem(QIconView * parent, const QString & text );
	NMQIconViewItem(QIconView * parent, QIconViewItem * after, const QString & text );
	NMQIconViewItem(QIconView * parent, const QString & text, const QPixmap & icon );
	NMQIconViewItem(QIconView * parent, QIconViewItem * after, const QString & text, const QPixmap & icon );

	~NMQIconViewItem();

	void setKey( const QString &k );
	void paintItem( QPainter *p, const QColorGroup &cg );
};

#endif // _LAUNCHER_ITEM_H
