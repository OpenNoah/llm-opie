/*
 * CSettingWnd_Font.h: CSettingWnd_Font, the page of CSettingWnd for the size and color of the text
 * and the background.
 *
 * Reconstructed from the vendor binary (208 bytes); member names are ours.
 */
#ifndef CSETTINGWND_FONT_H
#define CSETTINGWND_FONT_H

#include <qwidget.h>
#include "commonfuncs.h"

class QButtonGroup;
class QLabel;
class QPushButton;
class QRadioButton;

class CSettingWnd_Font : public QWidget
{
    Q_OBJECT
public:
    CSettingWnd_Font(QWidget *parent, T_ReadCfg &cfg);
    ~CSettingWnd_Font();
    int Activate();

public slots:
    void procRight();
    void procLeft();
    void procBtnGroup(int id);
    void procIni();

protected:
    int InitConstructData();
    void drawColorCell(QPainter &p);
    void drawPreviewZoow(QPainter &p);
    void mousePressEvent(QMouseEvent *e);
    void keyPressEvent(QKeyEvent *e);
    void paintEvent(QPaintEvent *e);

private:
    friend class CSettingWnd;
    QPushButton *m_left;
    QPushButton *m_right;
    QRadioButton *m_small;
    QRadioButton *m_middle;
    QRadioButton *m_large;
    QButtonGroup *m_group;
    QLabel *m_lblSize;
    QLabel *m_lblColor;
    QLabel *m_lblBackground;
    int m_unusedC0;
    E_FontType m_fontSize;
    INT32 m_color;
    INT32 m_background;         /* 0: white */
};

#endif
