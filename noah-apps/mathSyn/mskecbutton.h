#ifndef MSKECBUTTON_H
#define MSKECBUTTON_H

#include <qbutton.h>
#include <qlist.h>
#include <qpixmap.h>
#include <qstring.h>

class QFocusEvent;
class QMouseEvent;
class QPainter;
class QWidget;

class MSKecButton : public QButton
{
    Q_OBJECT
public:
    MSKecButton(int, QString, QWidget *parent = 0, const char *name = 0);
    MSKecButton(QString, QWidget *parent = 0, const char *name = 0);
    ~MSKecButton();
    bool isEnabled();
    virtual void focusOutEvent(QFocusEvent *);
    virtual void focusInEvent(QFocusEvent *);
    void setButtonSatus(int);
    virtual void setEnabled(bool);
    void setShowFlag(int);
    virtual void setDown(bool);
    virtual void mouseReleaseEvent(QMouseEvent *);
    virtual void mousePressEvent(QMouseEvent *);
    virtual void drawButton(QPainter *);
    QPixmap * getLocalImg(QString);
    void setText(QString);
    void initUI();

signals:
    void clicked();

public:
    bool m_bFocus;
    QPixmap *m_pBackground;
    QPixmap *m_pSelected;
    QPixmap *m_pDisabled;
    QPixmap *m_pGloryMedal;
    QPixmap *m_pSpecialMedal;
    QPixmap *m_pArrow;
    QPixmap *m_pArrowGray;
    bool m_bFlag;
    int m_iStatus;
    QString m_strText;
    int m_iShowFlag;
    int m_iReserved;
    int m_iType;
    int m_iNumber;
    static QList<MSKecButton> m_myAllList;
};

#endif
