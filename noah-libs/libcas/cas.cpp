// The algebra program (代数演算) as a widget.

#include "cas.h"

#include <qapplication.h>
#include <qfont.h>
#include <qhbox.h>
#include <qlayout.h>
#include <qpushbutton.h>
#include <qstring.h>
#include <qtextcodec.h>
#include <stdlib.h>
#include <string.h>

#include "ccmainwindow.h"
#include <qpe/noahrootfs.h>
#include <unistd.h>

#define GBK(s) QTextCodec::codecForName("GBK")->toUnicode(s)

#ifdef __mips__
#define COPY_TEXT(to, from) strcpy(to, from)        // vendor: no limit
#else
#define COPY_TEXT(to, from) qstrncpy(to, from, sizeof(to))
#endif

#define PIECE 512

CAS::CAS(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    m_unused = false;
    initUI();
}

void CAS::initUI()
{
    QFont f(font());
    f.setPointSize(9);
    QVBoxLayout *layout = new QVBoxLayout(this);
    m_window = new CCMainWindow(this);
    layout->addWidget(m_window);
    m_bar = new QHBox(this);
    layout->addWidget(m_bar);
    m_calcBt = new QPushButton(m_bar);
    m_calcBt->setText(GBK("计算"));
    m_calcBt->setFont(f);
    m_calcBt->setFixedSize(m_calcBt->sizeHint());
    connect(m_calcBt, SIGNAL(clicked ()), this, SLOT(clickedCalcBt()));
    m_saveBt = new QPushButton(m_bar);
    m_saveBt->setText(GBK("另存"));
    m_saveBt->setFont(f);
    m_saveBt->setFixedSize(m_saveBt->sizeHint());
    connect(m_saveBt, SIGNAL(clicked ()), this, SLOT(clickedSaveBt()));
    m_bar->setFixedHeight(25);
}

int CAS::Play(char type, int x, int y, int w, int h, const char *file, unsigned int offset, unsigned int length,
              int (*read)(FILE *, unsigned char *, int))
{
    char name[4096] = "";
    const char *ext = strrchr(file, '.');
    int differs = 1;
    if (ext) {
        QString s(ext);
        QString cas(".cas");
        differs = cas.compare(s.lower());
    }
    if (differs) {
        unsigned char data[PIECE];
        if (!read)
            return 0;
        FILE *in = fopen(NOAH_PATH_C(file), "rb");
        if (!in)
            return 0;
        char *temp = tempnam("/tmp/", "cas_");      // vendor: the file stays there
        strcpy(name, temp);
        free(temp);
        FILE *out = fopen(NOAH_PATH_C(name), "w");
        if (!out) {
            fclose(in);
            return 0;
        }
        int pieces = length / PIECE + (length % PIECE != 0);
        fseek(in, offset, SEEK_SET);
        int i = 0;
        while (i < pieces) {
            int n;
            i++;
#ifdef NOAH_HOST_PORT
            if (i == pieces && length % PIECE) {
#else
            if (i == pieces) {
#endif
                n = read(in, data, length % PIECE);     // vendor: 0 when the last piece is a whole one
                fwrite(data, 1, n, out);
            } else {
                n = read(in, data, PIECE);
                fwrite(data, 1, n, out);
            }
        }
        fclose(out);
        fclose(in);
    } else {
        COPY_TEXT(name, file);
    }
    QString path(name);
    m_window->procOpen(path);
#ifdef NOAH_HOST_PORT
    if (differs)
        unlink(NOAH_PATH_C(name));
#endif
    setGeometry(x, y, w, h);
    m_window->setss(x, y, w, h - 25);
    return 1;
}

CAS::~CAS()
{
}

void CAS::customEvent(QCustomEvent *e)
{
    if (e->type() == 1102) {
        QCustomEvent *answer = new QCustomEvent(1501);
        QApplication::postEvent(parent(), answer);
    }
    QWidget::customEvent(e);
}

void CAS::clickedSaveBt()
{
    m_window->procSave();
}

void CAS::clickedCalcBt()
{
    m_window->Calc();
}

void CAS::setType(bool showBar)
{
    if (!showBar)
        m_bar->hide();
    else
        m_bar->show();
}
