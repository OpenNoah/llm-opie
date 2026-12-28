#ifndef PELINEEDITDATE_H
#define PELINEEDITDATE_H

#include <nmpushbutton.h>
#include "mydate.h"

// The date of a record: a button with the date as text; it opens the date dialog.
class PELineEditDate : public NMPushButton
{
    Q_OBJECT
public:
    PELineEditDate(QWidget *parent = 0, const char *name = 0, WFlags f = 0);       // not used
    PELineEditDate(const QString &date, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~PELineEditDate();

    void setEdited(bool edited);
    bool edited() const;

public slots:
    void setTextDefault();

signals:
    void PE_ReturnPress(INT32 key);
    void setupDate(MyDate &date);

protected:
    void keyPressEvent(QKeyEvent *e);
    void focusInEvent(QFocusEvent *e);
    void focusOutEvent(QFocusEvent *e);
    void paintEvent(QPaintEvent *e);
    void mousePressEvent(QMouseEvent *e);
#ifdef NOAH_HOST_PORT
    void mouseReleaseEvent(QMouseEvent *e);
#endif

private:
    void initSet();
    void toSetupDate();

    bool m_edited;
    bool m_focus;
    bool m_busy;            // the dialog is open
};

#endif
