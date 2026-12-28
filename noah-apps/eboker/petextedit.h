#ifndef PETEXTEDIT_H
#define PETEXTEDIT_H

#include <qmultilineedit.h>

// The text of a record.
class PETextEdit : public QMultiLineEdit
{
    Q_OBJECT
public:
    PETextEdit(QWidget *parent = 0, const char *name = 0);
    ~PETextEdit();

signals:
    void PE_ReturnPress(INT32 key);
    void PE_ReturnPress(const QString &text);

private slots:
    void slot_update();

protected:
    void focusInEvent(QFocusEvent *e);
    void focusOutEvent(QFocusEvent *e);
    void keyPressEvent(QKeyEvent *e);
    void mousePressEvent(QMouseEvent *e);
#ifdef NOAH_HOST_PORT
    void mouseReleaseEvent(QMouseEvent *e);
#endif
    void paintEvent(QPaintEvent *e);

private:
    void drawTextFrame();

    bool m_focus;
};

#endif
