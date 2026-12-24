#include "nk2artist.h"

#include "drawpad.h"
#include "nk2artisttool.h"
#include "nk2colordialog.h"
#include "nk2savefiledlg.h"
#include "stampselectdialog.h"

#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#include <qpe/noahresize.h>
#endif
#include <iostream>
#include <stdlib.h>

#include <nmfilebrowser.h>

#include <qapplication.h>
#include <qfile.h>
#include <qmessagebox.h>
#include <qtextcodec.h>

NK2Artist::NK2Artist(QWidget* parent, const char* name)
    : NMQWidget(parent, name, 0, true)
{
    setCaption(tr("诺亚画王"));
    setFixedSize(320, 240);
    clearWFlags(WStyle_Minimize);
    setWFlags(WStyle_ContextHelp);
    setFont(QFont("noah", 16, 50));
    qApp->installEventFilter(this);
    SetCustomButtons(6);
    initUI();
}

NK2Artist::NK2Artist(QString fileName, QWidget* parent, const char* name)
    : NMQWidget(parent, name, 0, true)
{
    setCaption(tr("诺亚画王"));
    setFixedSize(320, 240);
    clearWFlags(WStyle_Minimize);
    setWFlags(WStyle_ContextHelp);
    setFont(QFont("noah", 16, 50));
    qApp->installEventFilter(this);
    SetCustomButtons(6);
    initUI();

    QTextCodec* codec = QTextCodec::codecForName("GBK");
    emit sendloadSignal(codec->toUnicode(fileName.latin1()));
}

NK2Artist::~NK2Artist()
{
    if (m_pFileBrowser) {
        delete m_pFileBrowser;
        m_pFileBrowser = 0;
    }
}

void NK2Artist::initUI()
{
    m_pTool = new NK2ArtistTool(this);
    m_pTool->setGeometry(0, 0, 54, 214);

    m_pDrawPad = new DrawPad(this);
    m_pDrawPad->setGeometry(54, 0, 266, 214);

    connect(m_pTool, SIGNAL(dispStampDlg()), this, SLOT(dispStampSelectDlg()));
    connect(m_pTool, SIGNAL(dispColorDlg()), this, SLOT(dispColorSelectDlg()));
    connect(m_pTool, SIGNAL(setPainterMode(int,int)), m_pDrawPad, SLOT(setPainterMode(int,int)));
    connect(this, SIGNAL(sendPasteSignal()), m_pDrawPad, SLOT(pastePixmap()));
    connect(this, SIGNAL(sendCutSignal()), m_pDrawPad, SLOT(cutPixmap()));
    connect(this, SIGNAL(sendCopySignal()), m_pDrawPad, SLOT(copyPixmap()));
    connect(this, SIGNAL(sendSaveSignal(const QString &)), m_pDrawPad, SLOT(savePixmap(const QString &)));
    connect(this, SIGNAL(sendNewSignal()), m_pDrawPad, SLOT(newPixmap()));
    connect(this, SIGNAL(sendloadSignal(const QString &)), m_pDrawPad, SLOT(loadPixmap(const QString &)));
    connect(this, SIGNAL(sendStampSignal(const QString &)), m_pDrawPad, SLOT(setStamp(const QString &)));
    connect(this, SIGNAL(sendColorSignal(const QColor &)), m_pDrawPad, SLOT(setPainterColor(const QColor &)));
    connect(m_pDrawPad, SIGNAL(sendSaveFileSignal()), this, SLOT(savefileDialog()));
    connect(m_pDrawPad, SIGNAL(sendStampToolChange(int)), m_pTool, SLOT(showToolItemStamp(int)));

    m_color = m_pDrawPad->pen().color();
    m_pTool->dispCurrColor(m_color, -1);
    m_pFileBrowser = 0;
#ifdef NOAH_HOST_RESIZE
    new NoahPageSize(this, QSize(320, 214));
    setBackgroundColor(QColor(219, 219, 219));    // below the tools
#endif
}

#ifdef NOAH_HOST_RESIZE
/* Host resize: the picture gets the room, the tools stay. */
void NK2Artist::resizeEvent(QResizeEvent* e)
{
    NMQWidget::resizeEvent(e);
    if (size() == QSize(320, 240))      // the device shows the top 214 rows
        m_pDrawPad->setGeometry(54, 0, 266, 214);
    else
        m_pDrawPad->setGeometry(54, 0, width() - 54, height());
}
#endif

void NK2Artist::closeEvent(QCloseEvent* e)
{
    if (m_pDrawPad->isEdited()) {
        if (!m_pDrawPad->saveEditFile())
            return;
    }
    QWidget::closeEvent(e);
}

bool NK2Artist::eventFilter(QObject* o, QEvent* e)
{
    if (e->type() == QEvent::KeyPress) {
        QKeyEvent* k = (QKeyEvent*)e;
        if (k->key() == Key_Escape) {
            if (isActiveWindow()) {
                close();
                return true;
            }
        } else {
            QWidget::keyPressEvent(k);
        }
    }
    return QObject::eventFilter(o, e);
}

QString NK2Artist::GetButtonImageSrc(WindowDecorationInterface::Button button, int state) const
{
    QString path = getenv("OPIEDIR");
    if (path.right(1) != "/")
        path += QString("/");
    path += QString("pics/np1000/artist/");
    switch (button) {
    case WindowDecorationInterface::ExtraA:
        path += QString((state & 1) && (state & 2) ? "paste_clk.png" : "paste.png");
        break;
    case WindowDecorationInterface::ExtraB:
        path += QString((state & 1) && (state & 2) ? "cut_clk.png" : "cut.png");
        break;
    case WindowDecorationInterface::ExtraC:
        path += QString((state & 1) && (state & 2) ? "copy_clk.png" : "copy.png");
        break;
    case WindowDecorationInterface::ExtraD:
        path += QString((state & 1) && (state & 2) ? "save_clk.png" : "save.png");
        break;
    case WindowDecorationInterface::ExtraE:
        path += QString((state & 1) && (state & 2) ? "new_clk.png" : "new.png");
        break;
    case WindowDecorationInterface::ExtraF:
        path += QString((state & 1) && (state & 2) ? "open_clk.png" : "open.png");
        break;
    default:
        break;
    }
    return path;
}

QImage NK2Artist::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    QString path = getenv("OPIEDIR");
    if (path.right(1) != "/")
        path += QString("/");
    path += QString("pics/np1000/artist/");
    switch (button) {
    case WindowDecorationInterface::ExtraA:
        path += QString((state & 1) && (state & 2) ? "paste_clk.png" : "paste.png");
        break;
    case WindowDecorationInterface::ExtraB:
        path += QString((state & 1) && (state & 2) ? "cut_clk.png" : "cut.png");
        break;
    case WindowDecorationInterface::ExtraC:
        path += QString((state & 1) && (state & 2) ? "copy_clk.png" : "copy.png");
        break;
    case WindowDecorationInterface::ExtraD:
        path += QString((state & 1) && (state & 2) ? "save_clk.png" : "save.png");
        break;
    case WindowDecorationInterface::ExtraE:
        path += QString((state & 1) && (state & 2) ? "new_clk.png" : "new.png");
        break;
    case WindowDecorationInterface::ExtraF:
        path += QString((state & 1) && (state & 2) ? "open_clk.png" : "open.png");
        break;
    default:
        break;
    }
    return QImage(path);
}

void NK2Artist::ButtonClicked(WindowDecorationInterface::Button button)
{
    switch (button) {
    case WindowDecorationInterface::ExtraF:
        if (m_pDrawPad->isEdited()) {
            if (!m_pDrawPad->saveEditFile())
                break;
        }
        openFileDialog();
        break;
    case WindowDecorationInterface::ExtraE:
        emit sendNewSignal();
        break;
    case WindowDecorationInterface::ExtraD:
        savefileDialog();
        break;
    case WindowDecorationInterface::ExtraC:
        emit sendCopySignal();
        break;
    case WindowDecorationInterface::ExtraB:
        emit sendCutSignal();
        break;
    case WindowDecorationInterface::ExtraA:
        emit sendPasteSignal();
        break;
    default:
        break;
    }
}

QString NK2Artist::GetButtonTip(WindowDecorationInterface::Button button)
{
    QString tip("");
    switch (button) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("粘贴图片");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("剪切图片");
        break;
    case WindowDecorationInterface::ExtraC:
        tip = tr("复制图片");
        break;
    case WindowDecorationInterface::ExtraD:
        tip = tr("保存图片");
        break;
    case WindowDecorationInterface::ExtraE:
        tip = tr("新建画板");
        break;
    case WindowDecorationInterface::ExtraF:
        tip = tr("打开文件");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(button);
        break;
    }
    return tip;
}

void NK2Artist::dispStampSelectDlg()
{
    m_pDrawPad->dealSpecial();

    StampSelectDialog* dialog = new StampSelectDialog(this);
    connect(dialog, SIGNAL(stampSelected( const QString &)), this, SLOT(setStampName(const QString &)));
    int result = dialog->exec(false);
    delete dialog;

    if (result == QDialog::Accepted) {
        emit sendStampSignal(m_stampName);
    } else {
        int mode = m_pTool->lastMode();
        m_pTool->setToolBtnOn(mode);
        m_pTool->showToolItem(mode);
    }
}

void NK2Artist::dispColorSelectDlg()
{
    NK2ColorDialog* dialog = new NK2ColorDialog(Qt::black, this);
#ifdef NOAH_HOST_RESIZE
    dialog->setGeometry(QRect(QPoint(64, 54) + noahWindowShift(this), dialog->size()));
#else
    dialog->setGeometry(64, 54, dialog->width(), dialog->height());
#endif
    connect(dialog, SIGNAL(colorSelected(const QColor&, int)), m_pDrawPad, SLOT(setPainterColor(const QColor &)));
    connect(dialog, SIGNAL(colorSelected(const QColor&, int)), m_pTool, SLOT(dispCurrColor(const QColor &, int)));
    dialog->show();

    QColor color(m_pDrawPad->color());
    if (dialog->exec(false) != QDialog::Accepted) {
        m_pDrawPad->setPainterColor(color);
        m_pTool->dispCurrColor(color, -1);
    }
    delete dialog;
}

void NK2Artist::reDispalyColor()
{
    update();
}

void NK2Artist::setStampName(const QString& name)
{
    m_stampName = name;
}

void NK2Artist::openFileDialog()
{
    if (!m_pFileBrowser) {
        m_pFileBrowser = new NMFileBrowser(0, 0, false, 0);
        connect(m_pFileBrowser, SIGNAL(lostFocus()), this, SLOT(endOpenFileDialog()));
    }
    QString path = QTextCodec::codecForName("GBK")->toUnicode("/mnt/UsrDisk/娱乐/诺亚画王/");
    QString filter("*.jpg; *.jpeg; *.bmp; *.png");
    m_pFileBrowser->setDir(path);
    m_pFileBrowser->setNameFilter(filter);
    m_pFileBrowser->setMultiSelection(false);
    m_pFileBrowser->showMaximized();
}

void NK2Artist::endOpenFileDialog()
{
    if (m_pFileBrowser->result() == QDialog::Accepted && !m_pFileBrowser->isMultiSelection() && m_pFileBrowser->selectedItem()) {
        QString fileName = m_pFileBrowser->selectedItem()->getFilePath();
        emit sendloadSignal(fileName);
    }
}

void NK2Artist::savefileDialog()
{
    if (!m_pDrawPad->isEdited())
        return;

    QString name = m_pDrawPad->fileName();
    int pos = name.findRev(".");
    QString format = name.mid(pos + 1).upper();
    name = name.remove(name.findRev("."), name.length() - name.findRev("."));

    NK2SaveFileDlg* dialog = new NK2SaveFileDlg(name, format, this, "rename file dialog");
    dialog->showMaximized();
    connect(dialog, SIGNAL(renameFile( QString &)), this, SLOT(endSaveFileDialog( QString & )));
    dialog->exec(false);
    delete dialog;
}

void NK2Artist::endSaveFileDialog(QString& name)
{
    QString path = QTextCodec::codecForName("GBK")->toUnicode("/mnt/UsrDisk/娱乐/诺亚画王/");
    QString fileName = path + name;

    if (QFile::exists(fileName)) {
        int result = QMessageBox::information(this, QObject::tr("替换文件"), tr("确实要覆盖同名文\n件:") + name + "?",
                                              QObject::tr("是"), QObject::tr("否"), QString::null, 0, 1);
        switch (result) {
        case 0:
            QFile::remove(fileName);
            emit sendSaveSignal(fileName);
            break;
        case 1:
            break;
        }
    } else {
        emit sendSaveSignal(fileName);
    }
}
