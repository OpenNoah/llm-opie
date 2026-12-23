#ifndef NK2COLORDIALOG_H
#define NK2COLORDIALOG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmtitlebuttonsinterface.h"
#include <qcolor.h>
#include <qstring.h>
#include <qdialog.h>
#include <qframe.h>

class ColorPanelButton;
class NK2ColorDialog;
class QEvent;
class QGridLayout;
class QLabel;
class QMouseEvent;
class QPaintEvent;
class QPushButton;
class QWidget;

class ColorPanelButton : public QFrame
{
    Q_OBJECT
public:
    ColorPanelButton(const QColor &, int, QWidget *parent = 0, const char *name = 0);
    virtual ~ColorPanelButton();
    virtual void paintEvent(QPaintEvent *);
    virtual void mouseReleaseEvent(QMouseEvent *);
    virtual void mousePressEvent(QMouseEvent *);
    virtual void leaveEvent(QEvent *);
    virtual void enterEvent(QEvent *);
    void setActive(bool);

signals:
    void selected(const QColor &, int);

public:
    QColor                  m_188;
    bool                    m_196 : 1;  // the button of the current colour
    int                     m_200;
};

class NK2ColorDialog : public QDialog
{
    Q_OBJECT
public:
    NK2ColorDialog(const QColor &, QWidget *parent = 0, const char *name = 0);
    virtual ~NK2ColorDialog();
    void addColor(const int *, int, int);
    QColor selectedColor() { return m_168; }    // inline in the vendor's header, name ours
    QString GetButtonImageSrc(WindowDecorationInterface::Button, int) const;
    void ButtonClicked(WindowDecorationInterface::Button);

protected slots:
    void buttonSelected(const QColor &, int);
    void enterBtnClicked();

signals:
    void colorSelected(const QColor &, int);

public:
    QColor                  m_168;
    QWidget *               m_176;
    QGridLayout *           m_180;
    QPushButton *           m_184;
    QPushButton *           m_188;
    QLabel *                m_192;
};

#endif
