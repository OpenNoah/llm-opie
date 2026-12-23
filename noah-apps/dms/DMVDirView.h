// DMVDirView: the directories and pages of a package.
#ifndef DMVDIRVIEW_H
#define DMVDIRVIEW_H

#include "nmqwidget.h"
#include <qstring.h>
#include "dmspublic.h"

class QListView;
class QListViewItem;
class DMVParseISO9660;
class DMVShowWidget;

class DMVDirView : public NMQWidget
{
    Q_OBJECT
public:
    DMVDirView(QString fileName, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~DMVDirView();

    // Left with a button or Escape, not with the window's close button.
    bool isBack() const { return m_back; }

public slots:
    void openDir(QListViewItem *item);
    void closeShowWidget();

signals:
    void signalClose();

protected:
    bool eventFilter(QObject *o, QEvent *e);
    void closeEvent(QCloseEvent *e);
    QString GetButtonImageSrc(WindowDecorationInterface::Button b, int state) const;
    QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button b);
    QString GetButtonTip(WindowDecorationInterface::Button b);

private:
    void openRootDir();
    void loadCurrDir();
    void saveConfig(QString fileName, QString showName);

    QListView *m_list;
    DMVParseISO9660 *m_parse;
    DMVShowWidget *m_showWidget;
    bool m_back;
};

#endif
