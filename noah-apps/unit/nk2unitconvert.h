#ifndef NK2UNITCONVERT_H
#define NK2UNITCONVERT_H

#include <qlabel.h>
#include <nmqmainwindow.h>

class NK2unitWidget;

// The bar with the eight kinds of units: a single picture.
class NK2BigLabel : public QLabel
{
    Q_OBJECT
public:
    NK2BigLabel(QWidget *parent = 0, const char *name = 0, WFlags f = 0);

signals:
    void my_mousePressEvent(int x, int y);

protected:
    void mousePressEvent(QMouseEvent *e);
};

// The window of 单位换算.
class NK2unitConvert : public NMQMainWindow
{
    Q_OBJECT
public:
    NK2unitConvert(QWidget *parent = 0, const char *name = 0, WFlags f = WType_TopLevel, bool hasTaskBar = false);
    ~NK2unitConvert();

    void setMyLabelBackground();

    QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button b);
    int GetButtonWidth(WindowDecorationInterface::Button b);
    int GetButtonIntervalWidth(WindowDecorationInterface::Button b);

public slots:
    void setLabelDifferentPicture(int x, int y);
    void pressQuitWindow();

signals:
    void F1SignToCleanLineEdit();       // not used
    void signalToClrInputText();        // not used

protected:
    void paintEvent(QPaintEvent *e);
    void keyPressEvent(QKeyEvent *e);

private:
    NK2BigLabel *m_label;
    NK2unitWidget *m_widget;
    int m_unused[2];
};

#endif
