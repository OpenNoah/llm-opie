#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include "nk2shorthandedit.h"

#include <iostream>
#include <unistd.h>
#include <qdatastream.h>
#include <qdir.h>
#include <qfile.h>
#include <qimage.h>
#include <qlayout.h>
#include <qmessagebox.h>
#include <qpainter.h>
#include <qtimer.h>
#include "nk2colorselector.h"
#include "nk2renfiledlg.h"
#include "nk2shorthandinput.h"
#include "nk2shorthandsettime.h"
#include "nk2shorthandtextview.h"

static QString s_setPath("/Settings/shorthand/");
NK2ShortHandEdit::NK2ShortHandEdit(QWidget *parent, const char *name)
    : NMQDialog(parent, name, true)
{
    setFont(QFont("noah", 16));
    setCaption(tr("新建--未命名"));
    qt_vendor_reserved = TRUE;
    m_fileName = "";
    initUI();
}

void NK2ShortHandEdit::initUI()
{
    NOAH_VIEW_SCALED(this)
    setName("addhelp");
    setWFlags(getWFlags() | WStyle_ContextHelp);
    clearWFlags(WStyle_Minimize);
    setBackgroundColor(QColor(167, 172, 176));
    SetCustomButtons(3);
    initIntervalValue();
    if (m_fileName == "") {
        m_newFile = true;
        m_pTextView = new NK2ShortHandTextView(this, "textview");
    } else {
        m_newFile = false;
        m_pTextView = new NK2ShortHandTextView(m_fileName, this, "textview");
    }
    m_pTextView->setFocus();
    m_pInput1 = new NK2ShortHandInput(this, "hand input1");
    m_pInput2 = new NK2ShortHandInput(this, "hand input2");
    m_pInput1->setIntervalTime(m_intervalTime);
    m_pInput2->setIntervalTime(m_intervalTime);
    m_pColorSelector = new NK2ColorSelector(this, "color selector");
    connect(m_pColorSelector, SIGNAL( setColor( QColor & ) ), m_pInput1, SLOT( setColor( QColor &) ));
    connect(m_pColorSelector, SIGNAL( setColor( QColor & ) ), m_pInput2, SLOT( setColor( QColor &) ));
    connect(m_pInput1, SIGNAL( getData( T_HandFont &) ), m_pTextView, SLOT( addWord(T_HandFont &) ));
    connect(m_pInput2, SIGNAL( getData( T_HandFont &) ), m_pTextView, SLOT( addWord(T_HandFont &) ));
    connect(m_pTextView, SIGNAL( fileChange() ), this, SLOT( setEditFlag() ));
    m_pStatus = new NK2ShortHandStatus(true, this);
    connect(m_pTextView, SIGNAL( sendRowColSignal(char,char) ), m_pStatus, SLOT( setRowColInfo(char,char) ));
    connect(m_pTextView, SIGNAL( sendPageInfoSignal(char,char) ), m_pStatus, SLOT( setPageInfo(char,char) ));
    m_pStatus->setPageInfo(m_pTextView->getCurPage(), m_pTextView->getPageNum());
    QTimer::singleShot(0, m_pStatus, SLOT( repaint() ));
    m_edited = false;
    m_pInputLayout = new QVBoxLayout();
    m_pInputLayout->addSpacing(2);
    m_pInputLayout->addWidget(m_pInput1);
    m_pInputLayout->addSpacing(3);
    m_pInputLayout->addWidget(m_pInput2);
    m_pInputLayout->addSpacing(3);
    m_pInputLayout->addWidget(m_pColorSelector);
    m_pInputLayout->addStretch();
    m_pTopLayout = new QHBoxLayout();
    m_pTopLayout->addWidget(m_pTextView);
    m_pTopLayout->addSpacing(1);
    m_pTopLayout->addLayout(m_pInputLayout);
    m_pMainLayout = new QVBoxLayout(this);
    m_pMainLayout->addLayout(m_pTopLayout);
    m_pMainLayout->addWidget(m_pStatus);
    m_pMainLayout->setResizeMode(QLayout::FreeResize);
    showMaximized();
    setFixedSize(320, 214);
    setSizePolicy(QSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed));
}

void NK2ShortHandEdit::setInternalTime()
{
    NK2ShortHandSetTime *dialog = new NK2ShortHandSetTime(m_intervalTime, this);
    if (dialog->exec(false) == QDialog::Accepted) {
        int time = dialog->getIntervalTime();
        if (time != m_intervalTime) {
            m_intervalTime = time;
            saveIntervalValue();
            m_pInput1->setIntervalTime(m_intervalTime);
            m_pInput2->setIntervalTime(m_intervalTime);
        }
    }
    if (dialog)
        delete dialog;
}

void NK2ShortHandEdit::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (m_edited)
            saveFile();
        break;
    case WindowDecorationInterface::ExtraB:
        setInternalTime();
        break;
    case WindowDecorationInterface::ExtraC:
        m_pTextView->DealDeletekey();
        break;
    }
}

NK2ShortHandStatus::NK2ShortHandStatus(bool showRowCol, QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    m_showRowCol = showRowCol;
    setFixedSize(320, 24);
    setBackgroundPixmap(QPixmap(PicPath + "bottomBack.png"));
    m_rowColInfo = tr("第") + "1" + tr("行,第") + "0" + tr("列");
    m_pageInfo = tr("第") + "0" + tr("页,共") + "0" + tr("页");
}

void NK2ShortHandEdit::saveIntervalValue()
{
    QDir dir(s_setPath);
    if (!dir.exists())
        dir.mkdir(s_setPath);
    QFile file(s_setPath + "shorthand.ini");
    if (!file.open(IO_WriteOnly))
        return;
    QDataStream stream(&file);
    stream << m_intervalTime;
    file.close();
#ifndef NOAH_NO_SYNC
    sync();
#endif
}

void NK2ShortHandEdit::initIntervalValue()
{
    QFile file(s_setPath + "shorthand.ini");
    if (!file.exists()) {
        m_intervalTime = 600;
        return;
    }
    if (!file.open(IO_ReadOnly)) {
        m_intervalTime = 600;
        return;
    }
    QDataStream stream(&file);
#ifndef __mips__
    m_intervalTime = 600;       // for an empty file
#endif
    stream >> m_intervalTime;
    file.close();
}

void NK2ShortHandEdit::closeEvent(QCloseEvent *e)
{
    if (m_edited) {
        editSaveFile();
#ifdef NOAH_HOST_PORT           // not saved after all (取消, or the disk is full): the text was lost
        if (m_edited) {
            e->ignore();
            return;
        }
#endif
        m_edited = false;
    }
    e->accept();
}

void NK2ShortHandEdit::editSaveFile()
{
    QString text;
    if (m_newFile)
        text = tr("保存文件吗?");
    else
        text = tr("文件已修改，保存文件?");
    QMessageBox box(tr("保存文件"), text, QMessageBox::Information, QMessageBox::Yes, QMessageBox::No, 0, this);
    box.setButtonText(QMessageBox::Yes, tr("是"));
    box.setButtonText(QMessageBox::No, tr("否"));
#ifdef NOAH_HOST_PORT
    switch (box.exec()) {
    case QMessageBox::Yes:
        saveFile();
        break;
    case QMessageBox::No:
        m_edited = false;
        break;
    }
#else
    if (box.exec() == QMessageBox::Yes)
        saveFile();
#endif
}

NK2ShortHandEdit::~NK2ShortHandEdit()
{
    if (m_pInputLayout)
        delete m_pInputLayout;
    m_pInputLayout = 0;
    if (m_pTopLayout)
        delete m_pTopLayout;
    m_pTopLayout = 0;
    if (m_pMainLayout)
        delete m_pMainLayout;
    m_pMainLayout = 0;
    if (m_pStatus)
        delete m_pStatus;
    m_pStatus = 0;
    if (m_pColorSelector)
        delete m_pColorSelector;
    m_pColorSelector = 0;
    if (m_pInput2)
        delete m_pInput2;
    m_pInput2 = 0;
    if (m_pInput1)
        delete m_pInput1;
    m_pInput1 = 0;
    if (m_pTextView)
        delete m_pTextView;
    m_pTextView = 0;
}

NK2ShortHandStatus::~NK2ShortHandStatus()
{
}

void NK2ShortHandStatus::setRowColInfo(char row, char col)
{
    erase();
    m_rowColInfo = tr("第") + QString::number(row + 1) + tr("行,第") + QString::number(col) + tr("列");
    repaint();
}

void NK2ShortHandStatus::setPageInfo(char page, char pages)
{
    erase();
    m_pageInfo = tr("第") + QString::number(page) + tr("页,共") + QString::number(pages) + tr("页");
    repaint();
}

void NK2ShortHandEdit::saveFile()
{
    QString name(m_fileName);
    name = name.remove(name.length() - 4, 4);
    NK2RenFileDlg *dialog = new NK2RenFileDlg(name, this, "rename file dialog", true, 0, true);
    if (dialog->exec(false) == QDialog::Accepted) {
        QString fileName = dialog->getFileName() + ".shd";
#ifdef NOAH_HOST_PORT           // the name stays if it fails
        bool saved = m_pTextView->saveFile(fileName);
        if (saved)
            m_fileName = fileName;
#else
        m_fileName = fileName;
        bool saved = m_pTextView->saveFile(fileName);
#endif
#ifndef NOAH_NO_SYNC
        sync();
#endif
        if (saved) {
#ifdef NOAH_HOST_PORT           // the list shows the new time of a file saved again
            emit addFile(fileName);
            setCaption(tr("编辑--") + fileName.left(fileName.length() - 4));
#else
            if (!dialog->getFileState())
                setCaption(tr("编辑--") + fileName.left(fileName.length() - 4));
            else {
                emit addFile(fileName);
                setCaption(tr("编辑--") + fileName.left(fileName.length() - 4));
            }
#endif
        } else {
            QString text = tr("保存文件失败,可能\n由磁盘空间不足引起");
            QMessageBox box(tr("提示"), text, QMessageBox::Information, 0, 0, 0, this);
            box.setButtonText(QMessageBox::Ok, tr("确定"));
            QTimer::singleShot(2000, &box, SLOT( reject() ));
            box.exec();
        }
#ifdef NOAH_HOST_PORT           // closing asks again
        if (saved)
#endif
        m_edited = false;
    }
    if (dialog)
        delete dialog;
}

QImage NK2ShortHandEdit::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path(PicPath);
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        path += QString((state & 1) && (state & 2) ? "savef_CLK.png" : "savef.png");
        break;
    case WindowDecorationInterface::ExtraB:
        path += QString((state & 1) && (state & 2) ? "setf_CLK.png" : "setf.png");
        break;
    case WindowDecorationInterface::ExtraC:
        path += QString((state & 1) && (state & 2) ? "del_CLK.png" : "del.png");
        break;
    }
    return QImage(path);
}

QString NK2ShortHandEdit::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("保存");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("设置");
        break;
    case WindowDecorationInterface::ExtraC:
        tip = tr("删除一个字");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

NK2ShortHandEdit::NK2ShortHandEdit(QString &fileName, QWidget *parent, const char *name)
    : NMQDialog(parent, name, true), m_fileName(fileName)
{
    setFont(QFont("noah", 16));
    setCaption(tr("编辑--") + fileName.left(fileName.length() - 4));
    qt_vendor_reserved = TRUE;
    initUI();
}

void NK2ShortHandStatus::paintEvent(QPaintEvent *)
{
    QPainter painter;
    painter.begin(this);
    painter.setRasterOp(CopyROP);
    painter.setFont(QFont("times", 16));
    if (m_showRowCol) {
        painter.drawText(10, 20, m_rowColInfo);
        painter.drawText(200, 20, m_pageInfo);
    } else
        painter.drawText(120, 20, m_pageInfo);
    painter.end();
}

void NK2ShortHandEdit::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    if (e->key() == Key_Escape)
        close();
    else
        QDialog::keyPressEvent(e);
}

void NK2ShortHandEdit::setEditFlag()
{
    m_edited = true;
}
