#include <stdlib.h>
#include <qfont.h>
#include <qimage.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qmessagebox.h>
#include <qpixmap.h>
#include <qtimer.h>
#include <qpe/qpeapplication.h>
#include <qpe/resource.h>
#include "NK2RemarkEditor.h"
#include "pelineedit.h"
#include "pelineeditdate.h"
#include "petextedit.h"
#include "pewidget.h"

NK2RemarkEditor::NK2RemarkEditor(const QValueList<PimRecordCell> &record, QWidget *parent, const char *name,
                                 bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    clearWFlags(WStyle_Minimize);
    setFont(QFont("noah", 16));
    setName("NK2RemarkEditor");
    qt_vendor_reserved = TRUE;
    setFixedSize(320, 214);
    m_record = record;
    m_count = m_record.count();
    SetCustomButtons(2);
    createEditChildWidget();
    m_layout = new QVBoxLayout(this, 0, 4);
    m_layout->setAlignment(AlignTop);
    m_layout->addSpacing(2);
    m_layout->addWidget(m_widget);
    m_children = m_widget->children();
    ((QWidget *)((QObjectList *)m_children)->at(2))->setFocus();
}

NK2RemarkEditor::~NK2RemarkEditor()
{
}

QValueList<PimRecordCell> NK2RemarkEditor::get_PimRecord() const
{
    return m_record;
}

void NK2RemarkEditor::createEditChildWidget()
{
    m_widget = new PEWidget(this);
    QImage image = Resource::loadImage("np1000/pimimages/editbg");
    QPixmap pixmap;
    pixmap.convertFromImage(image.smoothScale(width(), height()));
    m_widget->setBackgroundPixmap(pixmap);
    m_grid = new QGridLayout(m_widget, m_count, 2, 10, 5);
    m_grid->setAlignment(AlignTop);
    QValueList<PimRecordCell>::Iterator it = m_record.begin();
    for (uint i = 0; i < m_count; i++) {
        m_type = (*it).getType();
        if (m_type < 1 || m_type > 20) {
            qDebug("invalid field value = %ld\n", m_type);
            return;
        }
        m_label = new QLabel((*it).getName(), m_widget);
        m_label->setFixedHeight(25);
        m_grid->addWidget(m_label, i, 0, AlignTop);
        switch (m_type) {
        case PimDate: {
            QString date = (*it).getValue();
            m_date = new PELineEditDate(date, m_widget);
            m_date->setFixedSize(153, 25);
            m_grid->addWidget(m_date, i, 1, AlignLeft);
            connect(m_date, SIGNAL(PE_ReturnPress( INT32 )), this, SLOT(dealwithKeyPress(INT32 )));
            break;
        }
        case PimText:
            m_text = new PETextEdit(m_widget);
            m_text->setMaxLength(300);
            m_text->setWordWrap(QMultiLineEdit::WidgetWidth);
            m_text->setWrapPolicy(QMultiLineEdit::Anywhere);
            m_text->setText((*it).getValue());
            m_text->setEdited(FALSE);
            m_grid->addWidget(m_text, i, 1);
            connect(m_text, SIGNAL(PE_ReturnPress( INT32 )), this, SLOT(dealwithKeyPress(INT32 )));
            break;
        default:
            m_line = new PELineEdit(m_widget);
            m_line->setMaxLength(50);
            m_line->setFixedHeight(25);
            m_line->setText((*it).getValue());
            m_line->setEdited(FALSE);
            m_line->setDefInputMethods(0x3fff, 8);
            m_grid->addWidget(m_line, i, 1);
            connect(m_line, SIGNAL(PE_ReturnPress( INT32 )), this, SLOT(dealwithKeyPress(INT32 )));
            break;
        }
        it++;
    }
}

void NK2RemarkEditor::keyPressEvent(QKeyEvent *e)
{
    if (!e || e->key() == Key_Escape)
        return;
    QDialog::keyPressEvent(e);
}

// The keys that the edit widgets pass on: moves the focus.
void NK2RemarkEditor::dealwithKeyPress(long key)
{
    m_children = m_widget->children();
    switch (key) {
    case Key_Left:
    case Key_Up:
        if ((QWidget *)((QObjectList *)m_children)->at(2) != m_widget->focusWidget())
            m_widget->focusNextPrevChild(FALSE);
        break;
    case Key_Return:
    case Key_Enter:
    case Key_Right:
    case Key_Down:
        if ((QWidget *)((QObjectList *)m_children)->at(m_count * 2) != m_widget->focusWidget())
            m_widget->focusNextPrevChild(TRUE);
        break;
    case Key_Escape:
        close();
        break;
    }
}

bool NK2RemarkEditor::pimEdited()
{
    m_children = m_widget->children();
    for (uint i = 0; i < m_count; i++) {
        m_type = m_record[i].getType();
        switch (m_type) {
        case PimDate:
            m_date = (PELineEditDate *)((QObjectList *)m_children)->at(2 * i + 2);
            if (m_date->edited())
                return TRUE;
            break;
        case PimText:
            m_text = (PETextEdit *)((QObjectList *)m_children)->at(2 * i + 2);
            if (m_text->edited())
                return TRUE;
            break;
        default:
            m_line = (PELineEdit *)((QObjectList *)m_children)->at(2 * i + 2);
            if (m_line->edited())
                return TRUE;
            break;
        }
    }
    return FALSE;
}

void NK2RemarkEditor::clearEditRecord()
{
    m_children = m_widget->children();
    for (uint i = 0; i < m_count; i++) {
        m_type = m_record[i].getType();
        switch (m_type) {
        case PimDate:
            m_date = (PELineEditDate *)((QObjectList *)m_children)->at(2 * i + 2);
            m_date->setTextDefault();
            m_date->setEdited(FALSE);
            break;
        case PimText:
            m_text = (PETextEdit *)((QObjectList *)m_children)->at(2 * i + 2);
            m_text->clear();
            m_text->setEdited(FALSE);
            break;
        default:
            m_line = (PELineEdit *)((QObjectList *)m_children)->at(2 * i + 2);
            m_line->clear();
            m_line->setEdited(FALSE);
            break;
        }
    }
}

void NK2RemarkEditor::savePimRecord()
{
    m_children = m_widget->children();
    for (uint i = 0; i < m_count; i++) {
        m_type = m_record[i].getType();
        switch (m_type) {
        case PimDate:
            m_date = (PELineEditDate *)((QObjectList *)m_children)->at(2 * i + 2);
            m_record[i] = PimRecordCell(m_type, m_record[i].getName(), m_date->text());
            m_date->setEdited(FALSE);
            break;
        case PimText:
            m_text = (PETextEdit *)((QObjectList *)m_children)->at(2 * i + 2);
            m_record[i] = PimRecordCell(PimText, m_record[i].getName(), m_text->text());
            m_text->setEdited(FALSE);
            break;
        default:
            m_line = (PELineEdit *)((QObjectList *)m_children)->at(2 * i + 2);
            m_record[i] = PimRecordCell(m_type, m_record[i].getName(), m_line->text());
            m_line->setEdited(FALSE);
            break;
        }
    }
}

// TRUE: the subject or the text is not empty.
bool NK2RemarkEditor::nameExist()
{
    m_children = m_widget->children();
    m_line = (PELineEdit *)((QObjectList *)m_children)->at(4);
    m_text = (PETextEdit *)((QObjectList *)m_children)->at(6);
    return !m_line->text().isEmpty() || !m_text->text().isEmpty();
}

void NK2RemarkEditor::showNoName()
{
    QMessageBox box(tr("提示"), tr("主题与内容不能同时为空！"), QMessageBox::Information,
                    QMessageBox::Yes | QMessageBox::Default, 0, 0, this);
    box.setButtonText(QMessageBox::Yes, tr("确定"));
    QTimer::singleShot(1000, &box, SLOT(close()));
    box.exec();
}

void NK2RemarkEditor::to_SavePimRecord()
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

void NK2RemarkEditor::to_ClearEditRecord()
{
    QMessageBox box(tr("提示"), tr("清空当前内容？"), QMessageBox::Information, QMessageBox::Yes,
                    QMessageBox::No | QMessageBox::Default | QMessageBox::Escape, 0, this);
    box.setButtonText(QMessageBox::Yes, tr("是"));
    box.setButtonText(QMessageBox::No, tr("否"));
    if (box.exec() == QMessageBox::Yes)
        clearEditRecord();
}

void NK2RemarkEditor::closeEvent(QCloseEvent *e)
{
    if (!pimEdited()) {
        e->accept();
        setResult(Rejected);
        return;
    }
    QMessageBox box(tr("提示"), tr("记录已更改,是否保存?"), QMessageBox::Information, QMessageBox::Yes,
                    QMessageBox::No, QMessageBox::Cancel | QMessageBox::Default | QMessageBox::Escape, this);
    box.setButtonText(QMessageBox::Yes, tr("是"));
    box.setButtonText(QMessageBox::No, tr("否"));
    box.setButtonText(QMessageBox::Cancel, tr("取消"));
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
    default:
        e->ignore();
        break;
    }
}

void NK2RemarkEditor::ButtonClicked(WindowDecorationInterface::Button b)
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

QString NK2RemarkEditor::GetButtonTip(WindowDecorationInterface::Button b)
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

#define ICON(name) (QString(getenv("OPIEDIR")) + "/pics/np1000/pimimages/titleicon/" + name)

QImage NK2RemarkEditor::GetButtonImage(WindowDecorationInterface::Button b, int state) const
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
