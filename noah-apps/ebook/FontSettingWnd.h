/*
 * FontSettingWnd.h: FontSettingWnd, the settings of the text as a window. Created, but never shown:
 * CSettingWnd took its place.
 *
 * Reconstructed from the vendor binary (272 bytes); member names are ours.
 */
#ifndef FONTSETTINGWND_H
#define FONTSETTINGWND_H

#include "AbstractWnd.h"
#include "commonfuncs.h"

class QButtonGroup;
class QLabel;
class QRadioButton;
class QSlider;
class QVBoxLayout;

class FontSettingWnd : public AbstractWnd
{
    Q_OBJECT
public:
    FontSettingWnd(QWidget *parent = 0);
    ~FontSettingWnd();
    E_WndFlag Flag();
    int Activate();
    int Unactivate();
    int SetReadCfg(T_ReadCfg *cfg);
    E_FontType GetFontSize();
    void SetFontSize(E_FontType size);

public slots:
    void procOk();
    void procBack();
    void procRight();
    void procLeft();
    void procBtnGroup(int id);
    void procIni();

protected:
    int InitConstructData();
    int FreeConstructData();
    void ReturnFileOperationWnd();
    void drawColorCell(QPainter &p);
    void drawPreviewZoow(QPainter &p);
    void mousePressEvent(QMouseEvent *e);
    void keyPressEvent(QKeyEvent *e);
    void paintEvent(QPaintEvent *e);
    void closeEvent(QCloseEvent *e)
    {
        procBack();
        e->accept();
    }

private:
    E_FontType m_fontSize;
    INT32 m_color;
    INT32 m_background;         /* 0: white */
    T_ReadCfg *m_cfg;
    NMQPushButton *m_left;
    NMQPushButton *m_right;
    QRadioButton *m_small;
    QRadioButton *m_middle;
    QRadioButton *m_large;
    QButtonGroup *m_group;
    QLabel *m_lblSize;
    QLabel *m_lblColor;
    QLabel *m_lblBackground;
    QLabel *m_search;           /* shown while the font is changed */
    QLabel *m_change;
    QLabel *m_wait;
    NMQPushButton *m_btnOK;
    NMQPushButton *m_btnCancel;
};

#endif
