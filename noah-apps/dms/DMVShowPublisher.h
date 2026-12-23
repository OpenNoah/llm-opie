// DMVShowPublisher: the packages found on the disk and the SD card, as icons.
#ifndef DMVSHOWPUBLISHER_H
#define DMVSHOWPUBLISHER_H

#include "nmqdialog.h"
#include <qstring.h>
#include <qstringlist.h>
#include <qmap.h>
#include <qcstring.h>
#include "dmspublic.h"

class QIconView;
class QIconViewItem;
class DMVParseISO9660;
class DMVDirView;

class DMVShowPublisher : public NMQDialog
{
    Q_OBJECT
public:
    // All packages: the list of the last search, or a new search.
    DMVShowPublisher(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    // One package.
    DMVShowPublisher(QString fileName, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~DMVShowPublisher();

    // Left with a button or Escape, not with the window's close button.
    bool isBack() const { return m_back; }

public slots:
    void openDir(QIconViewItem *item);
    void loadPushliserInfo();
    void addFileName(const QString &fileName);
    void closeDirWidget();
    void cardMessage(const QCString &msg, const QByteArray &data);

signals:
    void signalClose();

protected:
    bool eventFilter(QObject *o, QEvent *e);
    void closeEvent(QCloseEvent *e);
    void paintEvent(QPaintEvent *e);
    QString GetButtonImageSrc(WindowDecorationInterface::Button b, int state) const;
    QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button b);
    QString GetButtonTip(WindowDecorationInterface::Button b);

private:
    void initUI();
    void loadConfig();
    void saveConfig();
    void deleteFormConfig(QString fileName);
    QIconViewItem *getSelectedItem();

    QIconView *m_iconView;
    DMVParseISO9660 *m_parse;
    DMVDirView *m_dirView;
    bool m_back;
    bool m_onePackage;
    QStringList m_fileNames;
    QMap<QString, QString> m_names;     // file name -> name of the package
    bool m_hasCard;
    bool m_connectCard;         // the card's channel is still to be connected
    bool m_needReload;          // the card changed while the window was not active
    bool m_searched;            // the list in dmv.conf can be used
};

#endif
