// Dialog: choose a picture. Reads the sizes of PNG, BMP and JPEG files from their headers.

#include <iostream>     // vendor: not used
#include "dmscolortable.h"
#include "dmsnames.h"

#include <fstream>
#include <pthread.h>
#include <unistd.h>

#include <qfile.h>
#include <qimage.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qprogressbar.h>
#include <qpushbutton.h>
#include <qtimer.h>

#include "dmsglobals.h"
#include "dmsimagedialog.h"
#include "nmqdialog.h"
#include "dmshostinit.h"

void *TTSThread(void *);

int convertBufferToInt(char *name, int n3);

void *TTSThread(void *arg)
{
    DMSImageDialog *dlg = (DMSImageDialog *)arg;
    dlg->loadPixmap();
    dlg->delelteProgressBar();
    return 0;
}

void DMSImageDialog::loadPixmap()
{
    QFile file(m_268);
    bool tooBig = true;
    if (m_268.right(4) == ".png" || m_268.right(4) == ".PNG") {
        if (!scanHeaderPNG(file, tooBig)) {
            m_276 = 1;
            return;
        }
    } else if (m_268.right(4) == ".bmp" || m_268.right(4) == ".BMP") {
        if (!scanHeaderBMP(file, tooBig)) {
            m_276 = 1;
            return;
        }
    } else if (m_268.right(4) == ".jpg" || m_268.right(4) == ".JPG") {
        if (!scanHeaderJPG(file, tooBig)) {
            m_276 = 1;
            return;
        }
    } else if (m_268.right(4) == ".xpm" || m_268.right(4) == ".XPM") {
        if (!scanHeaderXPM(file, tooBig)) {
            m_276 = 1;
            return;
        }
    } else {
        m_276 = 1;
        return;
    }
#ifndef NOAH_HOST_PORT      // larger than the screen: the vendor leaves the dialog empty, without a word
    if (tooBig) {
        m_276 = 2;
        return;
    }
#endif
    m_240.load(m_268);
    m_256 = new QImage(m_268);
#ifdef NOAH_HOST_PORT
    if (m_256->isNull()) {
        m_276 = 1;
        return;
    }
#endif
    m_260 = m_240.width();
    m_264 = m_240.height();
    if (m_260 > 180 || m_264 > 180) {
#ifdef NOAH_HOST_PORT       // keep the proportions
        const int longer = QMAX(m_260, m_264);
        m_260 = QMAX(1, m_260 * 180 / longer);
        m_264 = QMAX(1, m_264 * 180 / longer);
#endif
        if (m_260 > 180)
            m_260 = 180;
        if (m_264 > 180)
            m_264 = 180;
        ScalePixmap(m_260, m_264);
    }
    m_224->setText(QString::number(m_260));
    m_228->setText(QString::number(m_264));
    m_212->setPixmap(m_240);
    m_276 = 0;
}

DMSImageDialog::~DMSImageDialog()
{
    if (m_212)
        delete m_212;
    if (m_216)
        delete m_216;
    if (m_220)
        delete m_220;
    if (m_224)
        delete m_224;
    if (m_228)
        delete m_228;
    if (m_232)
        delete m_232;
    if (m_256)
        delete m_256;
}

void DMSImageDialog::clickedEnterBtn()
{
    if (clickedPreviewBtn() == 0)
        return;
    accept();
}

int DMSImageDialog::clickedPreviewBtn()
{
    int w = m_224->text().toInt();
    int h = m_228->text().toInt();
    if (w > 0 && w <= 180 && h <= 180 && h > 0) {
        if (w != m_260 || h != m_264) {
            m_260 = w;
            m_264 = h;
            ScalePixmap(w, h);
            m_212->setPixmap(m_240);
        }
        return 1;
    }
    QMessageBox::warning(0, tr("警告"), tr("请输入整数,且长宽均不\n大于") + QString::number(180) + "!");
    return 0;
}

DMSImageDialog::DMSImageDialog(QString &str, QWidget *parent, const char *name)
    : NMQDialog(parent, name, true, 0, true), m_268(str)
{
    clearWFlags(WStyle_ContextHelp);
    setCaption(tr("图片处理"));
    setFont(QFont("times", 16, 50));
    if (gScreenFlag == 1) {
        setFixedSize(320, 220);
        move(80, 16);
#ifndef NOAH_HOST_PORT      // it shows only what the dialog has by now: nothing
    } else {
        showMaximized();
#endif
    }
    m_276 = -1;
    SetCustomButtons(0);
    m_212 = new QLabel(this);
    m_212->move(0, 0);
    m_212->setFixedSize(240, 194);
    m_212->setFrameStyle(18);
    m_212->setLineWidth(2);
    m_212->setAlignment(36);
    QWidget *widget = new QWidget(this);
    widget->move(240, 0);
    widget->setFixedSize(80, 240);
    m_216 = new QLabel(tr("宽度:"), widget);
    m_216->setFixedSize(40, 18);
    m_224 = new QLineEdit(widget);
    m_224->setFixedSize(40, 18);
    m_224->setDefInputMethods(2, 2);
    m_224->setFocus();
    m_220 = new QLabel(tr("高度:"), widget);
    m_220->setFixedSize(40, 18);
    m_228 = new QLineEdit(widget);
    m_228->setFixedSize(40, 18);
    m_228->setDefInputMethods(2, 2);
    m_232 = new QPushButton(tr("预览"), widget);
    m_232->setFixedSize(40, 18);
    m_236 = new QPushButton(tr("确定"), widget);
    m_236->setFixedSize(40, 18);
    QBoxLayout *layout = new QHBoxLayout();
    layout->addWidget(m_216);
    layout->addWidget(m_224);
    QBoxLayout *layout2 = new QHBoxLayout();
    layout2->addWidget(m_220);
    layout2->addWidget(m_228);
    QBoxLayout *layout3 = new QVBoxLayout(widget);
    layout3->addSpacing(15);
    layout3->addLayout(layout);
    layout3->addLayout(layout2);
    layout3->addSpacing(30);
    layout3->addWidget(m_232);
    layout3->addSpacing(10);
    layout3->addWidget(m_236);
    layout3->addStretch();
    connect(m_236, SIGNAL(clicked()), this, SLOT(clickedEnterBtn()));
    connect(m_232, SIGNAL(clicked()), this, SLOT(clickedPreviewBtn()));
    m_256 = 0;
    QFile file(m_268);
    int n = file.size() / 0x6400 + 1;
    m_272 = new DMSProgressBar(this);
    m_272->setGeometry(50, 60, 140, 20);
    m_272->setTotalSteps(n * 2);
    QTimer::singleShot(50, this, "1createThread()");
    QTimer::singleShot(50, this, "1waitLoad()");
#ifdef NOAH_HOST_PORT
    if (gScreenFlag != 1)
        showMaximized();
#endif
}

void DMSImageDialog::waitLoad()
{
    int n;
    for (n = m_276; n == -1; n = m_276)
        usleep(50000);
    if (n == 1)
        QMessageBox::warning(0, tr("警告"), tr("图片格式不支持!!!!"));
}

DMSProgressBar::~DMSProgressBar()
{
    if (m_212) {
        m_212->stop();
        if (m_212)
            delete m_212;
    }
}

bool DMSImageDialog::scanHeaderJPG(QFile &, bool &tooBig)
{
    int h = 0;
    int w = 0;
    bool found = false;
    {
#ifdef NOAH_HOST_PORT       // latin1() loses Chinese names
        std::ifstream in(QFile::encodeName(m_268).data(), std::ios::in | std::ios::binary);
#else
        std::ifstream in(m_268.latin1(), std::ios::in | std::ios::binary);
#endif
        in.seekg(0, std::ios::end);
        int size = in.tellg();
        in.seekg(0, std::ios::beg);
        unsigned char buf[4] HOST_ZERO;     // vendor: not set where the file ends within the size
        unsigned char c = 0;
        if (size > 0) {
            unsigned char c1 = in.get();
            unsigned char c2 = in.get();
            if (c1 == 0xff && c2 == 0xd8 && c != 0xda) {
                unsigned int pos = 2;
                int end = 0;
                while (c != 0xff && !end) {
                    if (pos < (unsigned int)size) {
                        in.seekg(pos, std::ios::beg);
                        in.read((char *)&c, 1);
                        pos++;
                    } else {
                        end = 1;
                    }
                }
                int ok = 0;
                while (c == 0xff && !end) {
                    if (pos < (unsigned int)size) {
                        in.seekg(pos, std::ios::beg);
                        in.read((char *)&c, 1);
                        pos++;
                        if (c >= 0xc0 && c <= 0xc3) {
                            if (pos + 3 < (unsigned int)size) {
                                pos += 3;
                                in.seekg(pos, std::ios::beg);
                                in.read((char *)&buf[0], 1);
                                in.read((char *)&buf[1], 1);
                                in.read((char *)&buf[2], 1);
                                in.read((char *)&buf[3], 1);
                                h = buf[0] << 8 | buf[1];
                                w = buf[2] << 8 | buf[3];
                                if (w > 0 && h > 0) {
                                    ok = 1;
                                    end = 1;
                                } else {
                                    end = 1;
                                }
                            } else {
                                end = 1;
                            }
                            continue;
                        }
                    } else {
                        end = 1;
                    }
                    if (pos + 1 < (unsigned int)size) {
                        in.seekg(pos, std::ios::beg);
                        in.read((char *)&buf[0], 1);
                        in.read((char *)&buf[1], 1);
                        pos += 2;
                        unsigned int len = buf[0] << 8 | buf[1];
                        if (len >= 2 && pos < (unsigned int)size) {
                            pos += len - 2;
                            in.seekg(pos, std::ios::beg);
                            in.read((char *)&c, 1);
                            pos++;
                        } else {
                            end = 1;
                        }
                    }
                }
                in.close();
                found = ok;
            }
        }
    }
    tooBig = false;
    if (w > gScreenWidth)
        tooBig = true;
    if (h > gScreenHeight)
        tooBig = true;
    return found;
}

void DMSProgressBar::addNumber()
{
    m_216++;
    if (m_216 > totalSteps())
        m_216 = totalSteps();
    setProgress(m_216);
    m_212->start(500, true);
}

void DMSImageDialog::createThread()
{
#ifndef __mips__
    // Vendor: a thread, which sets texts and deletes the progress bar while the main thread may be painting.
    TTSThread(this);
#else
    pthread_t thread;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setscope(&attr, PTHREAD_SCOPE_SYSTEM);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    pthread_create(&thread, 0, TTSThread, this);
#endif
}

void DMSImageDialog::ScalePixmap(int n, int n2)
{
#ifndef __mips__
    if (!m_256) // the vendor crashes when 预览 is pressed before the picture is loaded
        return;
#endif
    m_240.convertFromImage(m_256->smoothScale(n, n2));
}

int DMSImageDialog::scanHeaderPNG(QFile &file, bool &tooBig)
{
    char sig[8] = { '\x89', 'P', 'N', 'G', '\r', '\n', '\x1a', '\n' };
    char ihdr[8] = { 'I', 'H', 'D', 'R' };
    if (file.size() < 26)
        return 0;
    if (!file.open(IO_ReadOnly))
        return 0;
    char *buf = new char[8];
    file.readBlock(buf, 8);
    for (int i = 0; i < 8; i++) {
        if (buf[i] != sig[i]) {
            if (buf)
                delete[] buf;
            file.close();
            return 0;
        }
    }
    file.at(12);
    file.readBlock(buf, 4);
    for (int i = 0; i < 4; i++) {
        if (buf[i] != ihdr[i]) {
            if (buf)
                delete[] buf;
            file.close();
            return 0;
        }
    }
    tooBig = false;
    QDataStream s(&file);
    int w = 0;
    s >> w;
    if (w > gScreenWidth)
        tooBig = true;
    int h = 0;
    s >> h;
    if (h > gScreenHeight)
        tooBig = true;
    if (buf)
        delete[] buf;
    file.close();
    return 1;
}

int DMSImageDialog::scanHeaderBMP(QFile &file, bool &tooBig)
{
    char sig[2] = { 'B', 'M' };
    if (file.size() < 55 || !file.open(IO_ReadOnly))
        return 0;
    char *buf = new char[4];
    file.at(0);
    file.readBlock(buf, 2);
    for (int i = 0; i < 2; i++) {
        if (buf[i] != sig[i]) {
            delete[] buf;
            file.close();
            return 0;
        }
    }
    file.at(2);
    file.readBlock(buf, 4);
    if (convertBufferToInt(buf, 4) != (int)file.size()) {
        delete[] buf;
        file.close();
        return 0;
    }
    file.at(14);
    file.readBlock(buf, 4);
    if (convertBufferToInt(buf, 4) != 40) {
        delete[] buf;
        file.close();
        return 0;
    }
    tooBig = false;
    file.readBlock(buf, 4);
    if (convertBufferToInt(buf, 4) > gScreenWidth)
        tooBig = true;
    file.readBlock(buf, 4);
    if (convertBufferToInt(buf, 4) > gScreenHeight)
        tooBig = true;
    delete[] buf;
    file.close();
    return 1;
}

DMSProgressBar::DMSProgressBar(QWidget *parent, const char *name, WFlags wFlags)
    : QProgressBar(parent, name, wFlags)
{
    m_212 = new QTimer();
    m_212->start(500, true);
    m_216 = 0;
    connect(m_212, SIGNAL(timeout()), this, SLOT(addNumber()));
}

void DMSImageDialog::delelteProgressBar()
{
    if (m_272) {
        delete m_272;
        m_272 = 0;
    }
}

int convertBufferToInt(char *name, int n3)
{
    int n;
    int n2 = 0;
    if (n3 > 0) {
        n = (int)*name;
        n2 = n + 256;
        if (n > -1)
            n2 = n;
    }
    if (n3 > 1) {
        n = (int)name[1];
        if (n < 0)
            n += 256;
        n2 += n * 256;
    }
    if (n3 > 2) {
        n = (int)name[2];
        if (n < 0)
            n += 256;
        n2 += n * 0x10000;
    }
    if (n3 > 3) {
        n = (int)name[3];
        if (n < 0)
            n += 256;
        n2 += n * 0x1000000;
    }
    return n2;
}

int DMSImageDialog::scanHeaderXPM(QFile &file, bool &ok)
{
    return 0;
}
