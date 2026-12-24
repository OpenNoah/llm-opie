#include <stdlib.h>
#include <qdir.h>
#include <qfileinfo.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qscrollbar.h>
#include <qpe/qpeapplication.h>
#include <nmfilebrowser.h>
#include "NK2BKViewPic.h"
#include "NK2Card.h"
#include "NK2PimSelectPic.h"
#include "pescrollview.h"
#include "picpanelcell.h"

#define PICTURES        "*.png;*.bmp;*.jpg;*.gif"
#define PICTURE(name)   (QString(getenv("OPIEDIR")) + "/pics/np1000/pimimages/" + name)
NK2PimSelectPic::~NK2PimSelectPic()
{
    if (m_right) {
        delete m_right;
        m_right = 0;
    }
}

NK2PimSelectPic::NK2PimSelectPic(QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    setCaption(tr("请选择头像"));
    clearWFlags(WStyle_Minimize);
    setName("NK2PimSelectPic");
    qt_vendor_reserved = TRUE;
#ifndef __mips__
    m_count = 0;        // vendor bug: never set, but it is not read either
#endif
    creatPicSelectWidget();
    m_label = new QLabel(tr("预览："), this);
    m_preview = new picPanelCell("", this);
    m_preview->setFocusPolicy(NoFocus);
    m_preview->setFixedSize(74, 80);
    m_preview->setScaledContents(TRUE);
    m_browse = new QPushButton(tr("浏览相册"), this);
    m_browse->setFixedHeight(22);
    m_ok = new QPushButton(tr("确认"), this);
    m_ok->setFixedHeight(22);
    m_cancel = new QPushButton(tr("取消"), this);
    m_cancel->setFixedHeight(22);
    m_right = new QVBoxLayout();
    m_right->addWidget(m_label);
    m_right->addWidget(m_preview);
    m_right->addWidget(m_browse);
    m_right->addStretch();
    m_right->addWidget(m_ok);
    m_right->addWidget(m_cancel);
    m_right->addSpacing(10);
    m_layout = new QHBoxLayout(this, 2, 2);
    m_layout->setAlignment(AlignLeft);
    m_layout->addWidget(m_scroll);
    m_layout->addLayout(m_right);
    connect(m_ok, SIGNAL(clicked()), this, SLOT(enterBtnClicked()));
    connect(m_cancel, SIGNAL(clicked()), this, SLOT(reject()));
    connect(m_browse, SIGNAL(clicked()), this, SLOT(scanfBtnClicked()));
    m_label->setBackgroundColor(backgroundColor());
    m_preview->setBackgroundColor(backgroundColor());
}

void NK2PimSelectPic::picClicked(const QString &file)
{
    m_file = file;
    m_preview->setPixmap(QPixmap(m_file));
}

void NK2PimSelectPic::addChildInContainer(QWidget *page)
{
    m_man = new QWidget(page);
    QString dir = PICTURE("man/");
    QString title = tr("男士头像");
    addPicFile(dir, m_man, title);
    m_woman = new QWidget(page);
    QString dir2 = PICTURE("woman/");
    title = tr("女士头像");
    addPicFile(dir2, m_woman, title);
    m_other = new QWidget(page);
    QString dir3 = PICTURE("other/");
    title = tr("宠物头像");
    addPicFile(dir3, m_other, title);
    m_pageLayout = new QVBoxLayout(page, 0, 0);
    m_pageLayout->setAlignment(AlignTop);
    m_pageLayout->addWidget(m_man);
    m_pageLayout->addWidget(m_woman);
    m_pageLayout->addWidget(m_other);
}

QString NK2PimSelectPic::toNMFileBrowser(const QString &dir)
{
    QString file("");
    NMFileBrowser browser(this, 0, TRUE);
    browser.setDir(dir);
    browser.setNameFilter(PICTURES);
    browser.showMaximized();
    browser.exec(FALSE);
    if (browser.result() == QDialog::Accepted) {
        if (browser.selectedItem())
            file = browser.selectedItem()->getFilePath();
    }
    return file;
}

void NK2PimSelectPic::enterBtnClicked()
{
    emit picSelected(m_file);
    accept();
}

void NK2PimSelectPic::cancelBtnClicked()
{
}

void NK2PimSelectPic::creatPicSelectWidget()
{
    m_scroll = new PEScrollView(this);
    m_scroll->setFixedWidth(240);
    m_scroll->setResizePolicy(QScrollView::AutoOneFit);
    m_scroll->setFrameStyle(QFrame::NoFrame);
    m_scroll->setVScrollBarMode(QScrollView::AlwaysOn);
    m_scroll->setHScrollBarMode(QScrollView::AlwaysOff);
    m_page = new QWidget(m_scroll->viewport());
    m_page->setFixedWidth(222);
    m_scroll->addChild(m_page);
    addChildInContainer(m_page);
    m_scroll->verticalScrollBar()->setLineStep(42);
}

// A file of the album; it is shown on the whole screen first.
void NK2PimSelectPic::scanfBtnClicked()
{
    m_browse->setFocus();
    QString file = tr("/mnt/UsrDisk/娱乐/我的相册/");
    bool again = TRUE;
    while (again) {
        file = toNMFileBrowser(file);
        if (!file.isEmpty()) {
            NK2BKViewPic dlg(file, this, 0, TRUE);
            dlg.setCaption(tr("相片"));
            dlg.showMaximized();
            dlg.exec(FALSE);
            if (dlg.result() == QDialog::Accepted) {
                m_file = file;
                enterBtnClicked();
                again = FALSE;
            } else {
                QFileInfo info(file);
                file = info.dirPath(TRUE);
            }
        } else {
            again = FALSE;
        }
    }
}

// The pictures of a directory, five in a row, below the title.
void NK2PimSelectPic::addPicFile(QString &path, QWidget *parent, QString &title)
{
    QDir dir(path);
    QString filter(PICTURES);
    if (!dir.isReadable())
        return;
    const QFileInfoList *list = dir.entryInfoList(filter, QDir::Files, QDir::Time);
    int n = list->count();
    m_title = new QLabel(title, parent);
    m_title->setFixedHeight(40);
    if (n > 0) {
        m_count += n;
        int rows = (n - 1) / 5 + 2;
        m_grid = new QGridLayout(parent, rows, 5, 1, 2);
        m_grid->addMultiCellWidget(m_title, 0, 0, 0, 4);
        QFileInfoListIterator it(*list);
        int left = n;
        for (int row = 1; row < rows; row++) {
            for (int col = 0; col < 5 && left > 0; col++, left--) {
                QFileInfo *info = it.current();
                if (left > 0 && info) {
                QString file = path + info->fileName();
                m_cell = new picPanelCell(file, parent);
                m_cell->setFixedSize(42, 40);
                connect(m_cell, SIGNAL(selected(const QString & )), this, SLOT(picClicked(const QString & )));
                m_grid->addWidget(m_cell, row, col);
                ++it;
                } else {
                    break;
                }
            }
        }
    } else {
        m_grid = new QGridLayout(parent, 1, 5, 1, 2);
        m_grid->addMultiCellWidget(m_title, 0, 0, 0, 4);
    }
}

void NK2PimSelectPic::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    QDialog::keyPressEvent(e);
}
