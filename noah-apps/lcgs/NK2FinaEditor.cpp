#include <stdlib.h>
#include "pecombobox.h"
#include <qpixmap.h>
#include <qtimer.h>
#include <qlayout.h>
#include <qpe/resource.h>
#include <qlabel.h>
#include <qmessagebox.h>
#include <qpe/qpeapplication.h>
#include "NK2FinaEditor.h"
#include <qdatetime.h>          // not needed; with it the compiler makes the same code as the vendor's
#include "pelineeditdate.h"
#include "petextedit.h"
#include "pelineedit.h"
#include "pewidget.h"
#include <qimage.h>
#include <qfont.h>
#include <qapplication.h>       // not needed; with it the compiler makes the same code as the vendor's

NK2FinaEditor::~NK2FinaEditor()
{
}

void NK2FinaEditor::to_ClearEditRecord()
{
    if (QMessageBox::information(this, tr("提示"), tr("清空当前内容？"), tr("是"), tr("否"), QString::null, 0, 1) == 0)
        clearEditRecord();
}

QValueList<PimRecordCell> NK2FinaEditor::get_PimRecord() const
{
    return m_record;
}

void NK2FinaEditor::createEditChildWidget()
{
    m_widget = new PEWidget(this);
    m_grid = new QGridLayout(m_widget, m_count - 1, 4, 10, 5);
    m_grid->setAlignment(AlignTop);
    QImage image = Resource::loadImage("np1000/pimimages/editbg");
    QPixmap pixmap;
    pixmap.convertFromImage(image.smoothScale(width(), height()));
    m_widget->setBackgroundPixmap(pixmap);

    m_label = new QLabel(m_record[0].getName(), m_widget);
    m_label->setFixedHeight(21);
    m_grid->addWidget(m_label, 0, 0, AlignTop);
    m_combo = new PEComboBox(FALSE, m_widget);
    m_combo->setFixedSize(60, 21);
    m_combo->insertStringList(m_record[0].getList());
    QStringList kinds = m_record[0].getList();
    QString kind = m_record[0].getValue();
    int index = kinds.findIndex(kind);
    m_combo->setCurrentItem(index);
    m_combo->setEdited(FALSE);
    m_grid->addWidget(m_combo, 0, 1, AlignLeft);
    connect(m_combo, SIGNAL(PE_ReturnPress( INT32 )), this, SLOT(dealwithKeyPress(INT32 )));

    m_label = new QLabel(m_record[1].getName(), m_widget);
    m_label->setFixedHeight(21);
    m_grid->addWidget(m_label, 0, 2, AlignRight);
    QString date = m_record[1].getValue();
    m_date = new PELineEditDate(date, m_widget);
    m_date->setFixedSize(100, 21);
    m_grid->addWidget(m_date, 0, 3, AlignLeft);
    connect(m_date, SIGNAL(PE_ReturnPress( INT32 )), this, SLOT(dealwithKeyPress(INT32 )));

    m_label = new QLabel(m_record[2].getName(), m_widget);
    m_label->setFixedHeight(21);
    m_grid->addWidget(m_label, 1, 0, AlignTop);
    m_line = new PELineEdit(m_widget);
    m_line->setDefInputMethods(0x16, 2);
    m_line->setFixedHeight(21);
    m_line->setText(m_record[2].getValue());
    m_line->setMaxLength(15);
    m_line->setEdited(FALSE);
    m_grid->addMultiCellWidget(m_line, 1, 1, 1, 3);
    connect(m_line, SIGNAL(textChanged(const QString & )), this, SLOT(dealwithSumInput(const QString & )));
    connect(m_line, SIGNAL(PE_ReturnPress( INT32 )), this, SLOT(dealwithKeyPress(INT32 )));

    m_label = new QLabel(m_record[3].getName(), m_widget);
    m_label->setFixedHeight(21);
    m_grid->addWidget(m_label, 2, 0, AlignTop);
    m_text = new PETextEdit(m_widget);
    m_text->setMaxLength(300);
    m_text->setWordWrap(QMultiLineEdit::WidgetWidth);
    m_text->setWrapPolicy(QMultiLineEdit::Anywhere);
    m_text->setText(m_record[3].getValue());
    m_text->setEdited(FALSE);
    m_grid->addMultiCellWidget(m_text, 2, 2, 1, 3);
    connect(m_text, SIGNAL(PE_ReturnPress( INT32 )), this, SLOT(dealwithKeyPress(INT32 )));
}

void NK2FinaEditor::clearEditRecord()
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
        case PimCombo:
            m_combo = (PEComboBox *)((QObjectList *)m_children)->at(2 * i + 2);
            m_combo->setCurrentItem(0);
            m_combo->setEdited(FALSE);
            break;
        default:
            m_line = (PELineEdit *)((QObjectList *)m_children)->at(2 * i + 2);
            m_line->clear();
            m_line->setEdited(FALSE);
            break;
        }
    }
}

void NK2FinaEditor::ButtonClicked(WindowDecorationInterface::Button b)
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

bool NK2FinaEditor::pimEdited()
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
    return FALSE;
}

void NK2FinaEditor::savePimRecord()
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
        case PimSum: {
            m_line = (PELineEdit *)((QObjectList *)m_children)->at(2 * i + 2);
            QString sum = m_line->text();
            if (sum.find('.') == 0)
                sum = "0" + sum;
            m_record[i] = PimRecordCell(m_type, m_record[i].getName(), sum);
            m_line->setEdited(FALSE);
            break;
        }
        case PimText:
            m_text = (PETextEdit *)((QObjectList *)m_children)->at(2 * i + 2);
            m_record[i] = PimRecordCell(PimText, m_record[i].getName(), m_text->text());
            m_text->setEdited(FALSE);
            break;
        case PimCombo: {
            m_combo = (PEComboBox *)((QObjectList *)m_children)->at(2 * i + 2);
            m_record[i] = PimRecordCell(m_type, m_record[i].getName(), m_combo->currentText(), m_record[i].getList());
            m_combo->setEdited(FALSE);
            break;
        }
        default:
            m_line = (PELineEdit *)((QObjectList *)m_children)->at(2 * i + 2);
            m_record[i] = PimRecordCell(m_type, m_record[i].getName(), m_line->text());
            m_line->setEdited(FALSE);
            break;
        }
    }
}

#define ICON(name) (QString(getenv("OPIEDIR")) + "/pics/np1000/pimimages/titleicon/" + name)

QImage NK2FinaEditor::GetButtonImage(WindowDecorationInterface::Button b, int state) const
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

// The keys that the edit widgets pass on: moves the focus.
void NK2FinaEditor::dealwithKeyPress(long key)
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

QString NK2FinaEditor::GetButtonTip(WindowDecorationInterface::Button b)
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

void NK2FinaEditor::keyPressEvent(QKeyEvent *e)
{
    if (!e || e->key() == Key_Escape)
        return;
    QDialog::keyPressEvent(e);
}

NK2FinaEditor::NK2FinaEditor(const QValueList<PimRecordCell> &record, QWidget *parent, const char *name,
                                 bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    clearWFlags(WStyle_Minimize);
    setFont(QFont("noah", 16));
    setName("NK2FinaEditor");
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

void NK2FinaEditor::to_SavePimRecord()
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

// Only digits and one point, at most 12 digits before it and two after it.
void NK2FinaEditor::dealwithSumInput(const QString &text)
{
    QString s(text);
    int pos = m_line->cursorPosition();
    const QChar &q = pos > 0 ? s.at(pos - 1) : s.at(0);
    uchar c = q.row() ? 0 : q.cell();
    if (c == '.') {
        // a second point: the cursor stays behind the removed place, as in the vendor's program
        if (s.contains('.') < 2)
            return;
        s.remove(pos - 1, 1);
    } else if (c >= '0' && c <= '9') {
        if (s.contains('.') == 1 && pos - s.find('.') > 3) {
            pos--;
            s.remove(pos, 1);
        } else if (s.contains('.') == 0 && s.length() > 12) {
            s.remove(pos - 1, 1);
        } else {
            return;
        }
    } else if (pos > 0) {
        pos--;
        s.remove(pos, 1);
    } else {
        s.remove(0, 1);
        pos--;
    }
    m_line->setText(s);
    m_line->setCursorPosition(pos);
}

// TRUE: there is a sum.
int NK2FinaEditor::nameExist()
{
    m_children = m_widget->children();
    m_line = (PELineEdit *)((QObjectList *)m_children)->at(6);
    if (m_line->text().isEmpty())
        return FALSE;
    return m_line->invalidedContent() == FALSE;
}

void NK2FinaEditor::showNoName()
{
    QMessageBox box(tr("提示"), tr("金额不能为空！"), QMessageBox::Information,
                    QMessageBox::Yes | QMessageBox::Default, 0, 0, this);
    box.setButtonText(QMessageBox::Yes, tr("确定"));
    QTimer::singleShot(1000, &box, SLOT(close()));
    box.exec();
}

void NK2FinaEditor::closeEvent(QCloseEvent *e)
{
    if (!pimEdited()) {
        e->accept();
        setResult(Rejected);
        return;
    }
    switch (QMessageBox::information(this, tr("提示"), tr("记录已更改,是否保存?"), tr("是"), tr("否"), tr("取消"), 0, 2)) {
    case 0:
        if (nameExist()) {
            savePimRecord();
            e->accept();
            setResult(Accepted);
        } else {
            showNoName();
            e->ignore();
        }
        break;
    case 1:
        e->accept();
        setResult(Rejected);
        break;
    default:
        e->ignore();
        break;
    }
}
