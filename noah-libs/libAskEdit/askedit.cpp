// AskEdit: the window of the formula editor (libAskEdit.so).
#include <iostream>

#include "askedit.h"
#include "askeditconst.h"
#include "bbox.h"
#include "editpane.h"
#include "inputhandle.h"
#include "mathmlimagecreator.h"
#include "mathmltemplets.h"
#include "nk2qtabbar.h"
#include "picturedata.h"
#include "selector.h"

#include <qpe/global.h>

#include <qapplication.h>
#include <qcopchannel_qws.h>
#include <qdatastream.h>
#include <qdir.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpopupmenu.h>
#include <qregexp.h>

#include <stdio.h>
#include <string.h>

static const QString TAB_BAR_NAMES[] = { "Maths Formula", "Special Graph", "Chymist Symbol" };

// The symbols on the tab bars; an empty text ends a bar.
const char *AskEdit::GraphKey[TAB_BARS][TAB_KEYS] = {
    {
        "0002", "0001", "0003", "0007", "0008", "0009", "0501", "0502", "0401", "0404",
        "0405", "0409", "1901", "1902", "0203", "0205", "0208", "0201", "0202", "0204",
        "0004", "0005", "0006", "0402", "0406", "0407", "0408", "0503", "0504", "0505",
        "0506", "0507", "0508", "0403", "0206", "0207", "0301", "0302", "0303", "0304",
        "0305", "0306", "0307", "0308", "0309", "0602", "",
    },
    {
        "1903", "1303", "1304", "1305", "1306", "1307", "1308", "1402", "0311", "0312",
        "1405", "0913", "0101", "0102", "0103", "0104", "0105", "0106", "0107", "0108",
        "0109", "0110", "0703", "0704", "0708", "0701", "0702", "0705", "0706", "0707",
        "0709", "0803", "0804", "0808", "0809", "0907", "1406", "1407", "1408", "1107",
        "1108", "1109", "1110", "1201", "1007", "1008", "1005", "1006", "0908", "1203",
        "1202", "0910", "",
    },
    {
        "2001", "2002", "2003", "2004", "2005", "2006", "2007", "2008", "2009", "2010",
        "2011", "1912", "1913", "1914", "0209", "2013", "2015", "2016", "2012", "2014",
        "0023", "0710", "",
    },
};

AskEdit::AskEdit(QWidget *parent, const char *name)
    : AEQDialog(parent, name), path("/tmp")
{
    clearWFlags(WStyle_Minimize);
    QFont f = font();
    f.setPointSize(12);
    setFont(f);
    SetCustomButtons(5);
    initUI();
    imeShown = false;
    channel = new QCopChannel(ASKCOPCHANNELSTR, this);
    if (QCopChannel::isRegistered(ASKCOPCHANNELSTR))
        printf("qcopchannel success\n");
}

AskEdit::~AskEdit()
{
    if (channel) {
        delete channel;
        channel = 0;
    }
#ifndef __mips__
    if (root)
#endif
    root->clear();      // RE: vendor: before the test for 0
    if (root) {
        delete root;
        root = 0;
    }
    if (handle) {
        delete handle;
        handle = 0;
    }
    if (menu) {
        delete menu;
        menu = 0;
    }
    for (int i = 0; i < TAB_BARS; i++) {
        if (tabBars[i]) {
            delete tabBars[i];
            tabBars[i] = 0;
        }
    }
    if (plblPane) {
        delete plblPane;
        plblPane = 0;
    }
    if (editPane) {
        delete editPane;
        editPane = 0;
    }
    if (layout) {
        delete layout;
        layout = 0;
    }
}

void AskEdit::initUI()
{
    mathml = "";
    tabBarShow = ",0,1,";
    readConfigue();
    timer = 0;
    unused = 0;
    handle = new InputHandle;
    setCaption(tr("ASK Editor"));
    initCaptionButtons();

    root = BBox::createStandardBox(handle);
    root->setID("#1#");
    root->setMathTag(MT_ROW);
    root->setLocation(CANVAS_MARGIN_SIZE, CANVAS_MARGIN_SIZE);
    handle->setCurrentBox(root);
    handle->setRoot(root);

    plblPane = new QLabel(this);
    plblPane->setMinimumSize(0, 0);
    editPane = new EditPane(this, 0, 0);
    editPane->setFocusPolicy(StrongFocus);
    editPane->setFocus();
    editPane->setMinimumSize(0, 0);
    editPane->setHandle(handle);
    handle->setEditPane(editPane);
    connect(editPane, SIGNAL(keyEnterPressed()), this, SLOT(doOK()));
    connect(editPane, SIGNAL(keyEscPressed()), this, SLOT(close()));
    editPane->resize(320, 214);

    layout = new QVBoxLayout(this);
    layout->addWidget(plblPane);
    for (uint i = 0; i < TAB_BARS; i++) {
        tabBars[i] = new NK2QTabBar(this);
        layout->addWidget(tabBars[i]);
        menu->insertItem(tr(TAB_BAR_NAMES[i].latin1()), i);
        tabBarAddTabs(i);
        if (tabBarShow.find(QString(",%1,").arg(i)) >= 0)
            menu->setItemChecked(i, true);
        else {
            menu->setItemChecked(i, false);
            tabBars[i]->hide();
        }
        connect(tabBars[i], SIGNAL(clicked()), this, SLOT(procTabBarClicked()));
    }

    handle->createFormMathML(mathml);
    mathml = "";
    handle->setCurrentBox(root);
    root->setDot(0);
    root->setCaretX(0L);
    root->setCaretY(0);
}

void AskEdit::initCaptionButtons()
{
    menu = new QPopupMenu(this);
    QFont f = font();
    f.setPointSize(12);
    menu->setFont(f);
    connect(menu, SIGNAL(activated(int)), this, SLOT(procPopupMenuClicked(int)));
}

void AskEdit::tabBarAddTabs(long n)
{
    if (n < 0 || n >= TAB_BARS)
        return;
    if (tabBars[n]->count() > 0)
        return;
    for (int i = 0; i < TAB_KEYS; i++) {
        if (!strcmp(GraphKey[n][i], ""))
            break;
        tabBars[n]->addTab(new NK2QTab(GraphKey[n][i]));
    }
}

void AskEdit::procTabBarClicked()
{
    const QObject *s = sender();
    int no = -1;
    for (int i = 0; i < TAB_BARS; i++) {
        if (s == tabBars[i]) {
            no = i;
            break;
        }
    }
    if (no < 0)
        return;
    int n = tabBars[no]->currentTab();
    qDebug("procTabBarClicked, no=%d, n=%d, key=%s", no, n, GraphKey[no][n]);
    BBox *current = handle->getCurrentBox();
    BBox *box = Selector::select(GraphKey[no][n], handle);
    if (box)
        current->insertBox(box);
    handle->ensureCaretVisible();
}

void AskEdit::procPopupMenuClicked(int id)
{
    if (id < 0 || id >= TAB_BARS)
        return;
    bool checked = menu->isItemChecked(id);
    menu->setItemChecked(id, !checked);
    if (!checked)
        tabBars[id]->show();
    else
        tabBars[id]->hide();
    resizeEditPane();
}

void AskEdit::readConfigue()
{
    char file[MAX_PATH_LEN];
    strcpy(file, CONFIG_PATH.latin1());
    strcat(file, CONFIGUE_FILENAME);
    FILE *fp = fopen(file, "rb");
    if (fp == 0) {
        qDebug("Open file %s for read failed!", file);
        return;
    }
    fseek(fp, 0, SEEK_END);
    int size = ftell(fp);
    QString text = "";
    if (size > 0) {
        char *buf = new char[size + 1];
        if (buf) {
            fseek(fp, 0, SEEK_SET);
            fread(buf, size, 1, fp);
            buf[size] = 0;
            text = QString::fromUtf8(buf);
            delete[] buf;
        }
    }
    fclose(fp);
    if (text != "") {
        int from = text.find("TAB_BAR_SHOW=") + 13;
        int to = text.find("\n", from);
        if (from > 0 && to > from)
            tabBarShow = text.mid(from, to - from);
        from = text.find("MathML=") + 7;
        to = text.find("\n", from);
        if (from > 0 && to > from)
            mathml = text.mid(from, to - from);
    }
    qDebug(("TAB_BAR_SHOW=" + tabBarShow).latin1());
    qDebug(("MathML=" + mathml).latin1());
}

void AskEdit::writeConfigue()
{
    QDir dir(CONFIG_PATH);
    if (!dir.exists())
        dir.mkdir(CONFIG_PATH);
    char file[MAX_PATH_LEN];
    strcpy(file, CONFIG_PATH.latin1());
    strcat(file, CONFIGUE_FILENAME);
    FILE *fp = fopen(file, "wb");
    if (fp == 0) {
        qDebug("Open file %s for write failed!", file);
        return;
    }
    QString text = CONFIGUE_FILE_SCRIPT + "TAB_BAR_SHOW=%1\n" + "MathML=%2\n";
    QString s = handle->getMathML();
    QString show = ",";
    for (int i = 0; i < TAB_BARS; i++) {
        if (tabBars[i]->isVisible()) {
            show += (char)('0' + i);
            show += ",";
        }
    }
    text = text.arg(show).arg(s);
    int len = strlen(text.utf8());
    char *buf = new char[len + 1];
    if (buf) {
        strcpy(buf, text.utf8());
        buf[len] = 0;
        fwrite(buf, strlen(buf), 1, fp);
        delete[] buf;
    }
    fclose(fp);
}

void AskEdit::doOK()
{
    MathMLImageCreator creator;
    mathml = handle->getMathML();
    QString s = mathml;
    s.replace(QRegExp("<mo>-</mo>"), "<mo> - </mo>");
    image = creator.create(path, s);
    close();
}

void AskEdit::doClear()
{
    root->clear();
    handle->setCurrentBox(root);
    handle->repaint();
}

void AskEdit::doDelete()
{
    editPane->doDelete();
}

// RE: vendor: a timer that still runs is not stopped.
void AskEdit::resizeEditPane()
{
#ifndef __mips__
    if (timer)
        killTimer(timer);
#endif
    timer = startTimer(20);
}

void AskEdit::resizeEvent(QResizeEvent *e)
{
    QWidget::resizeEvent(e);
    resizeEditPane();
}

void AskEdit::timerEvent(QTimerEvent *e)
{
    if (!e)
        return;
    QWidget::timerEvent(e);
    if (e->timerId() == timer) {
        killTimer(timer);
        int x = plblPane->x();
        int y = plblPane->y();
        int w = plblPane->width();
        int h = plblPane->height();
        timer = 0;
        printf("m_plblPane width height is %d, %d\n", w, h);
        editPane->move(x, y);
        editPane->resize(w, h);
    }
}

void AskEdit::closeEvent(QCloseEvent *e)
{
    writeConfigue();
    Global::hideInputMethod();
    AEQDialog::closeEvent(e);
}

// The window gets smaller while the input method is shown.
void AskEdit::receive(const QCString &msg, const QByteArray &data)
{
    QDataStream stream(data, IO_ReadOnly);
    printf(" AskEdit::receive const QCString is %s\n", (const char *)msg);
    if (strcmp(msg, ASKIMESHOWMSG) == 0) {
        if (!imeShown) {
            int height;
            stream >> height;
            resize(320, 214 - height);
            imeShown = true;
        }
    } else if (strcmp(msg, ASKIMEHIDEMSG) == 0) {
        imeShown = true;
        resize(320, 214);
        imeShown = false;
    }
}

bool AskEdit::event(QEvent *e)
{
    if (!e)
        return false;
    if (e->type() == QEvent::WindowDeactivate) {
        printf("MainWindow:: event is deactivate\n");
        imeShown = false;
#ifndef NOAH_HOST_RESIZE         // no input method of the device's
        resize(320, 214);
#endif
        disconnect(channel, SIGNAL(received(const QCString &, const QByteArray &)), this, SLOT(receive(const QCString &, const QByteArray &)));
    } else if (e->type() == QEvent::WindowActivate) {
        QByteArray data;
        QDataStream stream(data, IO_WriteOnly);
        stream << 20 << 20;
        QCopChannel::send("QPE/IME", "cursorPosChanged(int,int)", data);
        connect(channel, SIGNAL(received(const QCString &, const QByteArray &)), this, SLOT(receive(const QCString &, const QByteArray &)));
    }
    return NMQWidget::event(e);
}

QImage AskEdit::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    switch (button) {
    case WindowDecorationInterface::ExtraA:
        if ((state & 1) && (state & 2))
            return QImage(qembed_findData("png/formula_clk.png"));
        return QImage(qembed_findData("png/formula.png"));
    case WindowDecorationInterface::ExtraB:
        if ((state & 1) && (state & 2))
            return QImage(qembed_findData("png/clear_clk.png"));
        return QImage(qembed_findData("png/clear.png"));
    case WindowDecorationInterface::ExtraC:
        if ((state & 1) && (state & 2))
            return QImage(qembed_findData("png/delete_clk.png"));
        return QImage(qembed_findData("png/delete.png"));
    case WindowDecorationInterface::ExtraD:
        if ((state & 1) && (state & 2))
            return QImage(qembed_findData("png/confirm_clk.png"));
        return QImage(qembed_findData("png/confirm.png"));
    case WindowDecorationInterface::ExtraE:
        if ((state & 1) && (state & 2))
            return QImage(qembed_findData("png/keypanel_clk.png"));
        return QImage(qembed_findData("png/keypanel.png"));
    }
    return NMTitleButtonsInterface::GetButtonImage(button, state);
}

void AskEdit::ButtonClicked(WindowDecorationInterface::Button button)
{
    switch (button) {
    case WindowDecorationInterface::ExtraA:
#ifdef NOAH_HOST_RESIZE
        menu->exec(mapToGlobal(QPoint(width(), 0)));        // Qt keeps it inside the window
#else
        menu->exec(QPoint(320 - menu->width(), 26));
#endif
        break;
    case WindowDecorationInterface::ExtraB:
        doClear();
        break;
    case WindowDecorationInterface::ExtraC:
        doDelete();
        break;
    case WindowDecorationInterface::ExtraD:
        doOK();
        break;
    case WindowDecorationInterface::ExtraE:
        Global::showInputMethod();
        break;
    }
}

int AskEdit::GetButtonWidth(WindowDecorationInterface::Button button)
{
    switch (button) {
    case WindowDecorationInterface::ExtraA:
    case WindowDecorationInterface::ExtraB:
    case WindowDecorationInterface::ExtraC:
    case WindowDecorationInterface::ExtraD:
    case WindowDecorationInterface::ExtraE:
        return NMTitleButtonsInterface::GetButtonWidth(button);
    }
    return NMTitleButtonsInterface::GetButtonWidth(button);
}

int AskEdit::GetButtonIntervalWidth(WindowDecorationInterface::Button button)
{
    switch (button) {
    case WindowDecorationInterface::ExtraA:
    case WindowDecorationInterface::ExtraB:
    case WindowDecorationInterface::ExtraC:
    case WindowDecorationInterface::ExtraD:
    case WindowDecorationInterface::ExtraE:
        return 2;
    default:
        return NMTitleButtonsInterface::GetButtonIntervalWidth(button);
    }
}

QString AskEdit::GetButtonTip(WindowDecorationInterface::Button button)
{
    switch (button) {
    case WindowDecorationInterface::ExtraA:
        return tr("Expressions");
    case WindowDecorationInterface::ExtraB:
        return tr("Clear");
    case WindowDecorationInterface::ExtraC:
        return tr("Delete");
    case WindowDecorationInterface::ExtraD:
        return tr("OK");
    }
    return NMTitleButtonsInterface::GetButtonTip(button);
}
