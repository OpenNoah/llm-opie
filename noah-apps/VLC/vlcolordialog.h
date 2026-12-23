#ifndef VLCOLORDIALOG_H
#define VLCOLORDIALOG_H

#include "nk2dialog.h"

#include <qcolor.h>

class QLabel;
class QPushButton;
class QMouseEvent;

class vlColorDialog : public NK2Dialog
{
    Q_OBJECT
public:
    vlColorDialog(QColor color, QWidget *parent = 0, char *name = 0);
    ~vlColorDialog();

    QColor getColor();

protected:
    void mouseReleaseEvent(QMouseEvent *);

public slots:
    void showChoiceColor(const QColor &color);
    void clickOk();

signals:
    void selected(const QColor &color);

private:
    void addColor(const int *rgb, int x, int y);

    QLabel      *m_preview;       /* +236 — the colour preview swatch */
    QPushButton *m_okButton;      /* +240 — tr("确定") */
    QPushButton *m_cancelButton;  /* +244 — tr("取消") */
};

#endif /* VLCOLORDIALOG_H */