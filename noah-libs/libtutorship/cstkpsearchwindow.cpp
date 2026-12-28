// CSTKpSearchWindow, CKpCombobox: looks for a knowledge point by its name (libtutorship.so).
#include "cstkpsearchwindow.h"

#include <qaccel.h>
#include <qapplication.h>
#include <qhbox.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlineedit.h>
#include <qpushbutton.h>
#include <qvbox.h>

#include "cstmsgwindow.h"
#include "tutorship.h"

#define TITLE_BUTTON ((WindowDecorationInterface::Button)4)

QImage CSTKpSearchWindow::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    switch (b) {
    case TITLE_BUTTON:
        if ((state & 1) && (state & 2))
            return QImage(nk2_qembed_findData("DELETE_CLK.png"));
        else
            return QImage(nk2_qembed_findData("DELETE_NOR.png"));
    default:
        return NMTitleButtonsInterface::GetButtonImage(b, state);
    }
}

CSTKpSearchWindow::CSTKpSearchWindow(QList<tagKp> *l, QWidget *parent, const char *name)
    : STQDialog(parent, name, 0, true)
{
    clearWFlags(WStyle_Minimize);
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    SetCustomButtons(1);
    kps = l;
    kp = NULL;
    QWidget::setCaption(tr("知识点查找"));
    QVBox *box = new QVBox(this);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(box);
    QLabel *label = new QLabel(tr("请输入知识点名称"), box);
    label->setAlignment(AlignCenter);
    label->setFixedHeight(32);
    QHBox *row = new QHBox(box);
    combo = new CKpCombobox(kps, row);
    combo->setFixedWidth(200);
    QVBox *buttons = new QVBox(row);
    buttons->setFixedWidth(60);
    QPushButton *ok = new QPushButton(tr("确定"), buttons);
    new QLabel(buttons);
    ok->setFixedSize(60, 22);
    connect(ok, SIGNAL(clicked()), this, SLOT(slot_ok()));
    QLabel *space = new QLabel(box);
    space->setFixedHeight(16);
    QAccel *a = new QAccel(this);
    a->connectItem(a->insertItem(Key_Enter), this, SLOT(slot_ok()));
    QAccel *b = new QAccel(this);
    b->connectItem(b->insertItem(Key_Escape), this, SLOT(close()));
}

CKpCombobox::CKpCombobox(QList<tagKp> *l, QWidget *parent)
    : QFrame(parent), kps(l)
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    QHBox *row = new QHBox(this);
    edit = new QLineEdit(row);
    edit->setDefInputMethods(29, 8);
    box = new QListBox(this);
    box->setFocusPolicy(NoFocus);
    box->setHScrollBarMode(QScrollView::AlwaysOff);
    layout->addWidget(row);
    layout->addWidget(box);
    connect(edit, SIGNAL(textChanged (const QString &)), this, SLOT(filter(const QString &)));
    connect(box, SIGNAL(selected(const QString &)), this, SLOT(selected(const QString &)));
    connect(box, SIGNAL(clicked ( QListBoxItem * )), this, SLOT(selected(QListBoxItem *)));
    connect(box, SIGNAL(returnPressed ( QListBoxItem * )), this, SLOT(selected(QListBoxItem *)));
    connect(box, SIGNAL(pressed ( QListBoxItem * )), this, SLOT(selected(QListBoxItem *)));
    connect(box, SIGNAL(selected ( QListBoxItem * )), this, SLOT(selected(QListBoxItem *)));
    filter("");
}

void CKpCombobox::filter(const QString &text)
{
    box->clear();
    if (text == "" || text == QString::null) {
        for (uint i = 0; i != kps->count(); i++) {
            tagKp *k = kps->at(i);
            new CKpListBoxItem(box, k);
        }
    } else {
        if (kps->count() == 0)
            return;
        int low = 0;
        int high = kps->count() - 1;
        while (low <= high) {
            int mid = (low + high) / 2;
            int r = text.compare(kps->at(mid)->name.left(text.length()));
            if (r == 0) {
                // all that begin with the text stand around this one
                low = mid - 1;
                while (low >= 0) {
                    if (text.compare(kps->at(low)->name.left(text.length())) != 0)
                        break;
                    low--;
                }
                high = mid + 1;
                while (high < (int)kps->count()) {
                    if (text.compare(kps->at(high)->name.left(text.length())) != 0)
                        break;
                    high++;
                }
                for (int i = low + 1; i < high; i++) {
                    tagKp *k = kps->at(i);
                    new CKpListBoxItem(box, k);
                }
                return;
            } else if (r < 0)
                high = mid - 1;
            else
                low = mid + 1;
        }
    }
    edit->setFocus();
}

void CSTKpSearchWindow::slot_ok()
{
    kp = combo->getSelected();
    if (kp)
        close();
}

tagKp *CKpCombobox::getSelected()
{
    if (edit->text() == QString::null || edit->text() == "") {
        CSTMsgWindow w(tr("请输入知识点名称"), 2000);
        w.exec();
        return NULL;
    }
    if (box->firstItem())
        return ((CKpListBoxItem *)box->firstItem())->kp;
    else {
        CSTMsgWindow w(tr("对不起，无对应知识点"), 2000);
        w.exec();
        return NULL;
    }
}

void CSTKpSearchWindow::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case TITLE_BUTTON:
        combo->delete_clk();
        break;
    default:
        break;
    }
}

void CKpCombobox::delete_clk()
{
    if (edit->cursorPosition() == 0)
        QApplication::sendEvent(edit, new QKeyEvent(QEvent::KeyPress, Key_Delete, 0, 0));
    else
        QApplication::sendEvent(edit, new QKeyEvent(QEvent::KeyPress, Key_Backspace, 0, 0));
}

int CSTKpSearchWindow::GetButtonWidth(WindowDecorationInterface::Button b)
{
    switch (b) {
    case TITLE_BUTTON:
        return NMTitleButtonsInterface::GetButtonWidth(b);
    default:
        return NMTitleButtonsInterface::GetButtonWidth(b);
    }
}

void CKpCombobox::selected(const QString &text)
{
    edit->setText(text);
    edit->setFocus();
}

int CSTKpSearchWindow::GetButtonIntervalWidth(WindowDecorationInterface::Button b)
{
    switch (b) {
    case TITLE_BUTTON:
        return 2;
    default:
        return NMTitleButtonsInterface::GetButtonIntervalWidth(b);
    }
}

QString CSTKpSearchWindow::GetButtonTip(WindowDecorationInterface::Button b)
{
    switch (b) {
    case TITLE_BUTTON:
        return tr("删除");
    default:
        return NMTitleButtonsInterface::GetButtonTip(b);
    }
}

void CKpCombobox::selected(QListBoxItem *item)
{
    if (item)
        edit->setText(((CKpListBoxItem *)item)->kp->name);
    edit->setFocus();
}
