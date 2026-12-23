/*
 * mainwindow.h: MainWindow of 双向翻译 (translate): three picture buttons for
 * English to Chinese, Chinese to English and translating a text file.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 364); member names are ours.
 */
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <iostream>
#include <qpixmap.h>
#include "nmqwidget.h"

class QLabel;
class MySkinButton;
class TranslateMainWindow;
class MyQfileDialog;

class MainWindow : public NMQWidget
{
    Q_OBJECT
public:
    MainWindow(int w, int h, QWidget *parent = 0, const char *name = 0, WFlags f = 0,
               bool hasTaskBar = FALSE);
    ~MainWindow();

    void toDrawXiahHua(int button, bool normal);

    enum Choice { E2C = 1, C2E = 2, F2F = 3 };

protected:
    void keyPressEvent(QKeyEvent *e);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *e);
#endif

private:
    MySkinButton *m_btnC2E;             /* +0xc8 */
    MySkinButton *m_btnE2C;             /* +0xcc */
    MySkinButton *m_btnFile;            /* +0xd0 */
    QLabel *m_back;                     /* +0xd4 */
    int m_current;                      /* +0xd8 Choice */
    QPixmap m_pmDisabled;               /* +0xdc never loaded */
    QPixmap m_pmBack;                   /* +0xec Form1.png */
    QPixmap m_pmE2C;                    /* +0xfc ec_1.png */
    QPixmap m_pmE2CSel;                 /* +0x10c e2c_fx.png */
    QPixmap m_pmC2E;                    /* +0x11c ce_1.png */
    QPixmap m_pmC2ESel;                 /* +0x12c c2e_fx.png */
    QPixmap m_pmFile;                   /* +0x13c file_1.png */
    QPixmap m_pmFileSel;                /* +0x14c file_fx.png */
    TranslateMainWindow *m_translate;   /* +0x15c */
    MyQfileDialog *m_fileDialog;        /* +0x160 never set */
    int m_w;                            /* +0x164 */
    int m_h;                            /* +0x168 */

public slots:
    void TranslateBeginC2E();
    void TranslateBeginE2C();
    void TranslateBeginF2F();
};

#endif
