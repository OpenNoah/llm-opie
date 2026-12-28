#ifndef MSSEARCHLIB_H
#define MSSEARCHLIB_H

#include "nmqdialog.h"
#include <qimage.h>
#include <qlist.h>
#include <qstring.h>
#include <qstringlist.h>
#include <qcstring.h>
#include "nk2pushbutton.h"
#include <iostream>

class QEvent;
class QObject;
class QPaintEvent;
class QScrollView;
class QVBoxLayout;
class QWidget;

class MSSearchLib : public NMQDialog
{
    Q_OBJECT
public:
    MSSearchLib(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~MSSearchLib();
    virtual void paintEvent(QPaintEvent *);
    virtual bool eventFilter(QObject *, QEvent *);
    void initUI();
    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int) const;
    void deleteFormConfig(QString);
    void saveConfig();
    void loadConfig();
    virtual void ButtonClicked(WindowDecorationInterface::Button);

public slots:
    void onButtonClicked();
    void loadLibInfo();
    void addFileName(const QString &);
    void cardMessage(const QCString &, const QByteArray &);

public:
    QScrollView *m_pView;
    QVBoxLayout *m_pLayout;
    QWidget *m_pPage;
    QString m_strFile;
    bool m_bExit;
    bool m_bReload;
    QStringList m_files;
    QList<NK2PushButton> m_buttons;
    bool m_bReserved;
    bool m_bFirst;
    bool m_bCardChanged;
    bool m_bUseConfig;
};

#endif
