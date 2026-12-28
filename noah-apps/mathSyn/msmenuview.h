#ifndef MSMENUVIEW_H
#define MSMENUVIEW_H

#include <qscrollview.h>
#include <qlist.h>
#include <qstring.h>
#include "mskecbutton.h"

class QWidget;

class MSMenuView : public QScrollView
{
    Q_OBJECT
public:
    MSMenuView(QWidget *parent = 0, const char *name = 0);
    ~MSMenuView();
    int AddItem(QString);
    void removeItem(MSKecButton *);

public slots:
    void onButtonClicked();
    void FocusButton(int);
    void FocusButtonForward();
    void FocusButtonBackward();
    void clear();
    MSKecButton * getFocusButton();

signals:
    void ButtonClicked(int);

public:
    QList<MSKecButton> m_buttons;
    QWidget *m_pPage;
    int m_iTop;
    int m_iSpacing;
    int m_iBtnWidth;
    int m_iBtnHeight;
    int m_iCurrent;
    int m_iFirst;
};

#endif
