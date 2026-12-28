#ifndef MSMENUCHOOSER_H
#define MSMENUCHOOSER_H

#include "nmqdialog.h"
#include <qimage.h>
#include <qlist.h>
#include <qstring.h>
#include <qlist.h>

class NK2PushButton;
class QScrollView;
class QWidget;

class MSMenuChooser : public NMQDialog
{
    Q_OBJECT
public:
    MSMenuChooser(QWidget *parent = 0, const char *name = 0);
    ~MSMenuChooser();
    virtual QImage GetButtonImage(WindowDecorationInterface::Button, int) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button);
    QString getBakData(int);
    virtual QString GetButtonTip(WindowDecorationInterface::Button);
    int AddItem(QString);
    int insertItem(QString);
    int run();
    static MSMenuChooser *getChooser(QWidget *);

public slots:
    void onSelected(int);
    void onButtonClicked();
    void FocusButton(int);
    void FocusButtonForward();
    void FocusButtonBackward();
    void clear();
    NK2PushButton * getFocusButton();

signals:
    void ButtonClicked(int);

public:
    QList<QString> m_bakData;
    QScrollView *m_pView;
    QList<NK2PushButton> m_buttons;
    int m_iSelected;
    int m_iWidth;
    int m_iHeight;
    int m_iFocus;
    NK2PushButton *m_pButton;
    QWidget *m_pBox;
};

#endif
