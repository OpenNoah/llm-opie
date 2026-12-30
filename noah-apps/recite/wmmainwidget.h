/*
 * wmmainwidget.h: WMMainWidget, the first window: study, review list, history list and the word book as icons.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's; member names are ours.
 */
#ifndef WMMAINWIDGET_H
#define WMMAINWIDGET_H

#include <nmqwidget.h>

class QIconView;
class QIconViewItem;
class QHBoxLayout;

class WMMainWidget : public NMQWidget
{
    Q_OBJECT
public:
    WMMainWidget(QWidget *parent = 0, const char *name = 0);
    ~WMMainWidget();
    void initUI();
    bool eventFilter(QObject *o, QEvent *e);

protected slots:
    void slotSelectItem(QIconViewItem *item);

private:
    QIconView *m_iconView;          /* +0xc8 */
    QHBoxLayout *m_layout;          /* +0xcc */
};

#endif
