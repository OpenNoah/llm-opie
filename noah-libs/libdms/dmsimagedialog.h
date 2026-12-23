#ifndef DMSIMAGEDIALOG_H
#define DMSIMAGEDIALOG_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"
#include <qpixmap.h>
#include <qprogressbar.h>
#include <qstring.h>

class DMSProgressBar;
class QFile;
class QImage;
class QLabel;
class QLineEdit;
class QPushButton;
class QTimer;
class QWidget;

class DMSImageDialog : public NMQDialog
{
    Q_OBJECT
public:
    DMSImageDialog(QString &, QWidget *parent = 0, const char *name = 0);
    virtual ~DMSImageDialog();
    unsigned int scanHeaderJPG(QFile &, bool &);
    void ScalePixmap(int, int);
    void scanHeaderPNG(QFile &, bool &);
    void scanHeaderBMP(QFile &, bool &);
    int scanHeaderXPM(QFile &, bool &);

public slots:
    int clickedPreviewBtn();
    void clickedEnterBtn();
    void loadPixmap();
    void createThread();
    void delelteProgressBar();
    void waitLoad();

public:
    QLabel *                m_212;
    QLabel *                m_216;
    QLabel *                m_220;
    QLineEdit *             m_224;
    QLineEdit *             m_228;
    QPushButton *           m_232;
    QPushButton *           m_236;
    QPixmap                 m_240;
    QImage *                m_256;
    int                     m_260;
    int                     m_264;
    QString                 m_268;
    DMSProgressBar *        m_272;
    int                     m_276;
};

class DMSProgressBar : public QProgressBar
{
    Q_OBJECT
public:
    DMSProgressBar(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    virtual ~DMSProgressBar();

public slots:
    void addNumber();

public:
    QTimer *                m_212;
    int                     m_216;
};

#endif
