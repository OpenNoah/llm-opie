#ifndef MSERRTRAIN_H
#define MSERRTRAIN_H

#include "nmqdialog.h"
#include <qimage.h>
#include <qlist.h>
#include <qstring.h>
#include <iostream>

class MSErrFavorite;
class MSMenuView;
class MSTextBox;
class QEvent;
class QObject;
class QWidget;

class MSErrTrain : public NMQDialog
{
    Q_OBJECT
public:
    MSErrTrain(QWidget *parent = 0, const char *name = 0);
    ~MSErrTrain();
    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    void isBtnUsable();
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
    void init();

private slots:
    virtual void languageChange();
    void m_pNodeClicked(int);

private slots:
    void setSection();
    void setBtnIsUsable();
    virtual bool eventFilter(QObject *, QEvent *);

signals:
    void captureAllSub();
    void updateImage();

public:
    MSTextBox *m_pChapterBox;
    MSMenuView *m_pView;
    MSErrFavorite *m_pErrFavorite;
    int m_iReserved1;
    int m_iReserved2;
    bool m_bReserved3;
    QString m_strPath;
    QList<QString> m_chapters;
    QList<QString> m_sections;
};

#endif
