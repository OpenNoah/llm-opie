// SelectPkg: the start window: the packages as icons.

#ifndef SELECTPKG_H
#define SELECTPKG_H

#include <nmqdialog.h>
#include <qcstring.h>
#include "askpublic.h"

class MainWindow;
class MyQIconViewItem;
class ProgressDialog;
class QIconView;
class QIconViewItem;
class QLabel;

class SelectPkg : public NMQDialog
{
    Q_OBJECT
public:
    SelectPkg(QWidget *parent = 0, const char *name = 0);
    ~SelectPkg();

    virtual void ButtonClicked(WindowDecorationInterface::Button button);
    virtual QImage GetButtonImage(WindowDecorationInterface::Button button, int state) const;
    virtual int GetButtonWidth(WindowDecorationInterface::Button button);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button button);

public slots:
    void freshPkg();
    void select();
    void cardMessage(const QCString &message, const QByteArray &data);

private slots:
    void AddOnePackage(QString path);
    void itemSelect(QIconViewItem *item);

protected:
    void closeEvent(QCloseEvent *e);
    void timerEvent(QTimerEvent *e);
    void showEvent(QShowEvent *e);
    bool eventFilter(QObject *o, QEvent *e);

private:
    void ListAllPackage(bool search);
    void FreshPackageRecord();
    int AddOnePackageItem(const QString &path);
    QString GetOneColumn(const char *text, const char *key);
    int pkgCount();
    void setItemSelect(MyQIconViewItem *item);

    QIconView *m_view;
    QLabel *m_label;                // no package
    ProgressDialog *m_progress;     // while it searches
    MainWindow *m_window;           // made when the first package is opened
};

#endif
