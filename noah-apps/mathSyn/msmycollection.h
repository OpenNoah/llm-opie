#ifndef MSMYCOLLECTION_H
#define MSMYCOLLECTION_H

#include "nmqdialog.h"
#include <qimage.h>
#include <qlist.h>
#include <qstring.h>

class MSFavorites;
class MSMenuView;
class MSTextBox;
class QEvent;
class QObject;
class QWidget;

class MSMyCollection : public NMQDialog
{
    Q_OBJECT
public:
    MSMyCollection(QWidget *parent = 0, const char *name = 0);
    ~MSMyCollection();
    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
    void isBtnUsable();
    virtual int GetButtonWidth(WindowDecorationInterface::Button);
    void init();

private slots:
    virtual void languageChange();
    void m_pNodeClicked(int);

private slots:
    void setSection();
    void setBtnIsUsable();
    virtual bool eventFilter(QObject *, QEvent *);

public:
    MSTextBox *m_pChapterBox;
    MSMenuView *m_pView;
    MSFavorites *m_pFavorites;
    QString *m_pText;
    QString m_strPath;
    QList<QString> m_chapters;
    QList<QString> m_sections;
};

#endif
