#ifndef NK2COLORDIALOG_H
#define NK2COLORDIALOG_H

// np1501: one of 30 fixed colours (libdms has a copy without the keys)

#include <nmqdialog.h>

#include <qcolor.h>
#include <qframe.h>
#include <qmap.h>

class QGridLayout;
class QPushButton;

class ColorPanelButton : public QFrame
{
    Q_OBJECT

public:
    ColorPanelButton(const QColor& color, int id, QWidget* parent = 0, const char* name = 0);
    ~ColorPanelButton();

    void setActive(bool active);

signals:
    void selected(const QColor& color, int id);

protected:
    void enterEvent(QEvent* e);
    void leaveEvent(QEvent* e);
    void paintEvent(QPaintEvent* e);
    void mousePressEvent(QMouseEvent* e);
    void mouseReleaseEvent(QMouseEvent* e);

private:
    QColor m_color;
    bool m_active : 1;
    int m_id;
};

class NK2ColorDialog : public NMQDialog
{
    Q_OBJECT

public:
    NK2ColorDialog(const QColor& color, QWidget* parent = 0, const char* name = 0);
    ~NK2ColorDialog();

    virtual QString GetButtonImageSrc(WindowDecorationInterface::Button, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button);

signals:
    void colorSelected(const QColor& color, int id);

protected slots:
    void buttonSelected(const QColor& color, int id);
    void enterBtnClicked();

protected:
    void keyPressEvent(QKeyEvent* e);

private:
    void addColor(const int* rgb, int row, int col);

    QColor m_color;
    QWidget* m_pColors;
    QGridLayout* m_pGrid;
    QPushButton* m_pEnterBtn;
    QPushButton* m_pCancelBtn;
    int m_id;
    int m_lastId;
    int m_unused;
    QMap<int, ColorPanelButton*> m_buttons;
};

#endif // NK2COLORDIALOG_H
