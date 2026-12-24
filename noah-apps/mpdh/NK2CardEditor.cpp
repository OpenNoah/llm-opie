#include <qscrollbar.h>
#include <qimage.h>
#include <qlabel.h>
#include <qlayout.h>
#include "NK2CardEditor.h"
#include <stdio.h>              // not needed; with it the compiler makes the same code as the vendor's
#include <qpe/qpeapplication.h>
#include "pelineeditpic.h"
#include "pelineeditdate.h"
#include <qtimer.h>
#include "pelineedit.h"
#include "NK2Card.h"
#include <stdlib.h>
#include <qfont.h>
#include "pecombobox.h"
#include <qpixmap.h>
#include "pescrollview.h"
#include "NK2PimSelectPic.h"
#include <qmessagebox.h>

void NK2CardEditor::showNoName()
{
    QMessageBox box(tr("提示"), tr("姓名不能为空！"), QMessageBox::Information,
                    QMessageBox::Yes | QMessageBox::Default, 0, 0, this);
    box.setButtonText(QMessageBox::Yes, tr("确定"));
    QTimer::singleShot(1000, &box, SLOT(close()));
    box.exec();
}

#define ICON(name) (QString(getenv("OPIEDIR")) + "/pics/np1000/pimimages/titleicon/" + name)

QImage NK2CardEditor::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QImage image;
    bool pressed = (state & 1) && (state & 2);
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        image = QImage(pressed ? ICON("save_clk.png") : ICON("save.png"));
        break;
    case WindowDecorationInterface::ExtraB:
        image = QImage(pressed ? ICON("clear_clk.png") : ICON("clear.png"));
        break;
    }
    return image;
}

NK2CardEditor::NK2CardEditor(const QValueList<PimRecordCell> &record, QWidget *parent, const char *name, bool modal,
                             WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    clearWFlags(WStyle_Minimize);
    m_cleared = FALSE;
    setName("NK2CardEditor");
    qt_vendor_reserved = TRUE;
    setFont(QFont("times", 16));
    m_record = record;
    m_count = m_record.count();
    SetCustomButtons(2);
    createEditChildWidget();
    m_layout = new QVBoxLayout(this, 0, 0);
    m_layout->setAlignment(AlignTop);
    m_layout->addWidget(m_scroll);
    m_children = m_page->children();
    ((QWidget *)((QObjectList *)m_children)->at(2))->setFocus();
}

void NK2CardEditor::clearEditRecord()
{
    m_cleared = TRUE;
    m_children = m_page->children();
    for (uint i = 0; i < m_count; i++) {
        m_type = m_record[i].getType();
        switch (m_type) {
        case PimDate:
            m_date = (PELineEditDate *)((QObjectList *)m_children)->at(2 * i + 2);
            m_date->setTextDefault();
            m_date->setEdited(FALSE);
            break;
        case PimPicture:
            m_picture = (PELineEditPic *)((QObjectList *)m_children)->at(2 * i + 2);
            m_picture->setCurrentItem(0);
            m_file = "";
            m_picture->setEdited(FALSE);
            break;
        case PimCombo:
            m_combo = (PEComboBox *)((QObjectList *)m_children)->at(2 * i + 2);
            m_combo->setCurrentItem(0);
            m_combo->setEdited(FALSE);
            break;
        default: {
            m_line = (PELineEdit *)((QObjectList *)m_children)->at(2 * i + 2);
            m_line->clear();
            QString hint = "<" + qApp->translate(CARD_TABLE, cardFields[i]) + ">";
            m_line->setInvalidedText(hint);
            m_record[i] = PimRecordCell(m_type, m_record[i].getName(), "");
            m_line->setEdited(FALSE);
            break;
        }
        }
    }
}

void NK2CardEditor::activated_Ph(int index)
{
    if (index == 1) {
        NK2PimSelectPic dlg(this, 0, TRUE);
        dlg.showMaximized();
        connect(&dlg, SIGNAL(picSelected( const QString & )), this, SLOT(picSelected(const QString &)));
        dlg.exec(FALSE);
        if (m_file.isEmpty())
            m_picture->setCurrentItem(0);
        else
            m_picture->setCurrentItem(1);
    } else {
        m_file = "";
        m_picture->setEdited(TRUE);
    }
    update();
}

NK2CardEditor::~NK2CardEditor()
{
}

void NK2CardEditor::to_ClearEditRecord()
{
    QMessageBox box(tr("提示"), tr("清空当前内容？"), QMessageBox::Information, QMessageBox::Yes, QMessageBox::No, 0, this);
    box.setButtonText(QMessageBox::Yes, tr("是"));
    box.setButtonText(QMessageBox::No, tr("否"));
    if (box.exec() == QMessageBox::Yes)
        clearEditRecord();
}

// The keys that the edit widgets pass on: moves the focus and scrolls.
void NK2CardEditor::dealwithKeyPress(long key)
{
    m_children = m_page->children();
    QRect r = m_scroll->focusWidget()->frameGeometry();
    int y1 = r.top();
    int y2 = r.bottom();
    QPoint a(0, y1);
    QPoint p = m_scroll->contentsToViewport(a);
    QPoint b(0, y2);
    QPoint q = m_scroll->contentsToViewport(b);
    int top = p.y();
    int bottom = q.y();
    switch (key) {
    case Key_Left:
    case Key_Up:
        if ((QWidget *)((QObjectList *)m_children)->at(2) != m_scroll->focusWidget()) {
            if (top < 3)
                m_scroll->verticalScrollBar()->subtractLine();
            m_scroll->focusNextPrevChild(FALSE);
        }
        break;
    case Key_Return:
    case Key_Enter:
    case Key_Right:
    case Key_Down:
        if ((QWidget *)((QObjectList *)m_children)->at(m_count * 2) != m_scroll->focusWidget()) {
            if (bottom >= m_scroll->height() - 21)
                m_scroll->verticalScrollBar()->addLine();
            m_scroll->focusNextPrevChild(TRUE);
        }
        break;
    case Key_Escape:
        close();
        break;
    }
    if ((QWidget *)((QObjectList *)m_children)->at(2) == m_scroll->focusWidget()) {
        int value = m_scroll->verticalScrollBar()->minValue();
        m_scroll->verticalScrollBar()->setValue(value);
    } else if ((QWidget *)((QObjectList *)m_children)->at(m_count * 2) == m_scroll->focusWidget()) {
        int value = m_scroll->verticalScrollBar()->maxValue();
        m_scroll->verticalScrollBar()->setValue(value);
    }
}

QString NK2CardEditor::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("保存");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("清空");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

QValueList<PimRecordCell> NK2CardEditor::get_PimRecord() const
{
    return m_record;
}

// TRUE: there is a name.
bool NK2CardEditor::nameExist()
{
    m_children = m_page->children();
    m_line = (PELineEdit *)((QObjectList *)m_children)->at(4);
    if (m_line->text().isEmpty())
        return FALSE;
    return m_line->invalidedContent() == FALSE;
}

void NK2CardEditor::to_SavePimRecord()
{
    if (!pimEdited()) {
        close();
        return;
    }
    if (nameExist()) {
        savePimRecord();
        close();
        setResult(Accepted);
    } else {
        showNoName();
    }
}

void NK2CardEditor::picSelected(const QString &file)
{
    m_file = file;
    m_picture->setEdited(TRUE);
    update();
}

void NK2CardEditor::resizeEvent(QResizeEvent *e)
{
    if (!e)
        return;
    QDialog::resizeEvent(e);
    m_page->setFixedWidth(m_scroll->width() - 15);
}

bool NK2CardEditor::pimEdited()
{
    m_children = m_page->children();
    for (uint i = 0; i < m_count; i++) {
        m_type = m_record[i].getType();
        switch (m_type) {
        case PimDate:
            m_date = (PELineEditDate *)((QObjectList *)m_children)->at(2 * i + 2);
            if (m_date->edited())
                return TRUE;
            break;
        case PimPicture:
            m_picture = (PELineEditPic *)((QObjectList *)m_children)->at(2 * i + 2);
            if (m_picture->edited())
                return TRUE;
            break;
        case PimCombo:
            m_combo = (PEComboBox *)((QObjectList *)m_children)->at(2 * i + 2);
            if (m_combo->edited())
                return TRUE;
            break;
        default:
            m_line = (PELineEdit *)((QObjectList *)m_children)->at(2 * i + 2);
            if (m_line->edited())
                return TRUE;
            break;
        }
    }
    return m_cleared;
}

void NK2CardEditor::createEditChildWidget()
{
    m_scroll = new PEScrollView(this);
    m_scroll->setResizePolicy(QScrollView::AutoOneFit);
    m_scroll->setFrameStyle(QFrame::NoFrame);
    m_scroll->setVScrollBarMode(QScrollView::AlwaysOn);
    m_scroll->setHScrollBarMode(QScrollView::AlwaysOff);
    m_page = new QWidget(m_scroll->viewport());
    m_scroll->addChild(m_page);
    addChildInContainer();
    m_scroll->verticalScrollBar()->setLineStep(24);
}

void NK2CardEditor::savePimRecord()
{
    m_cleared = FALSE;
    m_children = m_page->children();
    for (uint i = 0; i < m_count; i++) {
        m_type = m_record[i].getType();
        switch (m_type) {
        case PimDate:
            m_date = (PELineEditDate *)((QObjectList *)m_children)->at(2 * i + 2);
            m_record[i] = PimRecordCell(m_type, m_record[i].getName(), m_date->text());
            m_date->setEdited(FALSE);
            break;
        case PimPicture:
            m_picture = (PELineEditPic *)((QObjectList *)m_children)->at(2 * i + 2);
            m_record[i] = PimRecordCell(m_type, m_record[i].getName(), m_file);
            m_picture->setEdited(FALSE);
            break;
        case PimCombo:
            m_combo = (PEComboBox *)((QObjectList *)m_children)->at(2 * i + 2);
            m_record[i] = PimRecordCell(m_type, m_record[i].getName(), m_combo->currentText(), m_record[i].getList());
            m_combo->setEdited(FALSE);
            break;
        default:
            m_line = (PELineEdit *)((QObjectList *)m_children)->at(2 * i + 2);
            if (m_line->edited())
                m_record[i] = PimRecordCell(m_type, m_record[i].getName(), m_line->text());
            m_line->setEdited(FALSE);
            break;
        }
    }
}

void NK2CardEditor::closeEvent(QCloseEvent *e)
{
    if (!pimEdited()) {
        e->accept();
        setResult(Rejected);
        return;
    }
    QMessageBox box(tr("提示"), tr("记录已更改,是否保存?"), QMessageBox::Information, QMessageBox::Yes, QMessageBox::No, 0,
                    this);
    box.setButtonText(QMessageBox::Yes, tr("是"));
    box.setButtonText(QMessageBox::No, tr("否"));
    switch (box.exec()) {
    case QMessageBox::Yes:
        if (nameExist()) {
            savePimRecord();
            e->accept();
            setResult(Accepted);
        } else {
            showNoName();
            e->ignore();
        }
        break;
    case QMessageBox::No:
        e->accept();
        setResult(Rejected);
        break;
    }
}

void NK2CardEditor::keyPressEvent(QKeyEvent *e)
{
    if (!e || e->key() == Key_Escape)
        return;
    QDialog::keyPressEvent(e);
}

// An icon and an edit widget for every field. The picture comes before the blog on the
// screen, but not in the order of the fields.
void NK2CardEditor::addChildInContainer()
{
    m_grid = new QGridLayout(m_page, m_count, 2, 2, 3);
    QValueList<PimRecordCell>::Iterator it = m_record.begin();
    for (uint i = 0; i < m_count; ++it, i++) {
        m_type = (*it).getType();
        if (m_type < PimCombo || m_type > PimMSN)
            break;
        m_label = new QLabel(m_page);
        m_label->setPixmap(QPixmap(QString(getenv("OPIEDIR")) + "/pics/np1000/pimimages/cardediticon/" + (*it).getName()));
        m_label->setFixedHeight(21);
        if (i >= 6 && i < 10) {
            // the picture stands above the blog
            if (i == 9)
                m_row = 6;
            else
                m_row = i + 1;
        } else {
            m_row = i;
        }
        m_grid->addWidget(m_label, m_row, 0);
        switch (m_type) {
        case PimCombo: {
            m_combo = new PEComboBox(FALSE, m_page);
            m_combo->setFixedHeight(21);
            m_combo->insertStringList((*it).getList());
            QStringList kinds = (*it).getList();
            QString kind = (*it).getValue();
            int index = kinds.findIndex(kind);
            m_combo->setCurrentItem(index);
            m_combo->setEdited(FALSE);
            m_grid->addWidget(m_combo, m_row, 1, AlignLeft);
            connect(m_combo, SIGNAL(PE_ReturnPress( INT32 )), this, SLOT(dealwithKeyPress(INT32 )));
            break;
        }
        case PimMobile:
        case PimHomeTel:
        case PimQQ: {
            QString value = (*it).getValue();
            m_line = new PELineEdit(value, m_page);
            m_line->setMaxLength(30);
            QString hint = "<" + qApp->translate(CARD_TABLE, cardFields[i]) + ">";
            m_line->setInvalidedText(hint);
            if (!value.isEmpty()) {
                m_line->setText(value);
                m_line->setInvalidedContent(FALSE);
            }
            m_line->setEdited(FALSE);
            m_line->setFixedHeight(21);
            m_line->setDefInputMethods(0x381f, 1);
            m_grid->addWidget(m_line, m_row, 1);
            connect(m_line, SIGNAL(PE_ReturnPress( INT32 )), this, SLOT(dealwithKeyPress(INT32 )));
            break;
        }
        case PimEmail:
        case PimBlog:
        case PimMSN: {
            QString value = (*it).getValue();
            m_line = new PELineEdit(value, m_page);
            m_line->setMaxLength(60);
            QString hint = "<" + qApp->translate(CARD_TABLE, cardFields[i]) + ">";
            m_line->setInvalidedText(hint);
            if (!value.isEmpty()) {
                m_line->setText(value);
                m_line->setInvalidedContent(FALSE);
            }
            m_line->setEdited(FALSE);
            m_line->setFixedHeight(21);
            m_line->setDefInputMethods(0x381f, 1);
            m_grid->addWidget(m_line, m_row, 1);
            connect(m_line, SIGNAL(PE_ReturnPress( INT32 )), this, SLOT(dealwithKeyPress(INT32 )));
            update();
            break;
        }
        case PimDate: {
            QString value = (*it).getValue();
            m_date = new PELineEditDate(value, m_page);
            m_date->setFixedHeight(21);
            m_grid->addWidget(m_date, m_row, 1);
            connect(m_date, SIGNAL(PE_ReturnPress( INT32 )), this, SLOT(dealwithKeyPress(INT32 )));
            break;
        }
        case PimPicture: {
            m_picture = new PELineEditPic(FALSE, m_page);
            m_picture->setFixedHeight(21);
            QStringList list;
            list << tr("无头像") << tr("修改头像");
            m_picture->insertStringList(list);
            if ((*it).getValue().isEmpty()) {
                m_file = "";
                m_picture->setCurrentItem(0);
            } else {
                m_file = (*it).getValue();
                m_picture->setCurrentItem(1);
            }
            m_picture->setEdited(FALSE);
            m_grid->addWidget(m_picture, m_row, 1, AlignLeft);
            connect(m_picture, SIGNAL(PE_ReturnPress( INT32 )), this, SLOT(dealwithKeyPress(INT32 )));
            connect(m_picture, SIGNAL(activated(int )), this, SLOT(activated_Ph(int )));
            break;
        }
        case PimRemark: {
            QString value = (*it).getValue();
            m_line = new PELineEdit(value, m_page);
            m_line->setMaxLength(100);
            QString hint = "<" + qApp->translate(CARD_TABLE, cardFields[i]) + ">";
            m_line->setInvalidedText(hint);
            if (!value.isEmpty()) {
                m_line->setText(value);
                m_line->setInvalidedContent(FALSE);
            }
            m_line->setEdited(FALSE);
            m_line->setFixedHeight(21);
            m_line->setDefInputMethods(0x381f, 8);
            m_grid->addWidget(m_line, m_row, 1);
            connect(m_line, SIGNAL(PE_ReturnPress( INT32 )), this, SLOT(dealwithKeyPress(INT32 )));
            break;
        }
        default: {
            QString value = (*it).getValue();
            m_line = new PELineEdit(value, m_page);
            m_line->setMaxLength(60);
            QString hint = "<" + qApp->translate(CARD_TABLE, cardFields[i]) + ">";
            m_line->setInvalidedText(hint);
            if (!value.isEmpty()) {
                m_line->setText(value);
                m_line->setInvalidedContent(FALSE);
            }
            m_line->setEdited(FALSE);
            m_line->setFixedHeight(21);
            m_line->setDefInputMethods(0x381f, 8);
            m_grid->addWidget(m_line, m_row, 1);
            connect(m_line, SIGNAL(PE_ReturnPress( INT32 )), this, SLOT(dealwithKeyPress(INT32 )));
            break;
        }
        }
    }
}

void NK2CardEditor::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        to_SavePimRecord();
        break;
    case WindowDecorationInterface::ExtraB:
        to_ClearEditRecord();
        break;
    }
}
