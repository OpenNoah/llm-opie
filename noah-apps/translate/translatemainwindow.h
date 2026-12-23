/*
 * translatemainwindow.h: TranslateMainWindow, the window with the text to
 * translate above and the translation below; a combo box holds the direction,
 * the title bar has the buttons translate, file, clear and read aloud.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 292); member names are ours.
 */
#ifndef TRANSLATEMAINWINDOW_H
#define TRANSLATEMAINWINDOW_H

#include <iostream>
#include <qpixmap.h>
#include <qstring.h>
#include "nmqdialog.h"

class QMultiLineEdit;
class QComboBox;
class QLabel;
class QTextCodec;
class MyQfileDialog;
class nkMyTTS;

class TranslateMainWindow : public NMQDialog
{
    Q_OBJECT
public:
    /* mode: 1 English to Chinese, 2 Chinese to English */
    TranslateMainWindow(int mode, QWidget *parent = 0, const char *name = 0, bool modal = FALSE,
                        WFlags f = 0, bool hasTaskBar = FALSE);
    ~TranslateMainWindow();

    /* Translates a text of another application; the direction follows its
       first character. */
    void query(const QString &text);
#ifdef NOAH_HOST_PORT
    /* 0 English to Chinese, 1 Chinese to English */
    void setDirection(int direction);
    void translateText(int direction);
#endif

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);
    void keyPressEvent(QKeyEvent *e);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *e);
#endif

private:
    void changeEndSingle(unsigned char *text);
    void translate_c2e();
    void translate_e2c();

    QMultiLineEdit *m_source;   /* +0xd4 */
    QMultiLineEdit *m_result;   /* +0xd8 */
    void *m_unused1[4];         /* +0xdc */
    QComboBox *m_direction;     /* +0xec 0 English to Chinese, 1 Chinese to English */
    QPixmap m_pmBack;           /* +0xf0 Form2.png */
    MyQfileDialog *m_fileDialog;/* +0x100 */
    QString m_unused2;          /* +0x104 */
    QString m_text;             /* +0x108 */
    QString m_unused3;          /* +0x10c */
    QTextCodec *m_codec;        /* +0x110 GBK */
    QString m_unused4;          /* +0x114 */
    int m_unused5;              /* +0x118 */
    char *m_speech;             /* +0x11c the text being read aloud */
    nkMyTTS *m_tts;             /* +0x120 */

#ifdef NOAH_HOST_RESIZE
    QLabel *m_back;
    QLabel *m_labels[2];
#endif

public slots:
    void translateMainProg();
    void clearScr();
    void translateFullFile();
    void checkForSound();
    QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button b);
    void setInputMethod(int direction);
};

#endif
