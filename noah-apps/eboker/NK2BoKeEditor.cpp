#include <errno.h>
#include <qdict.h>
#include <qmap.h>
#include "pimrecord.h"
#include <stdlib.h>
#include <unistd.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qlabel.h>
#include <qmessagebox.h>
#include <qpixmap.h>
#include <qtimer.h>
#include <qpe/global.h>
#include <nk2pimdo.h>
#include "NK2BKSelEmotion.h"
#include "NK2BoKe.h"
#include "NK2BoKeEditor.h"
#include "nk2pimrecplay.h"
#include "nk2recoderdialog.h"
#include "nk2recrename.h"
#include "pecombobox.h"
#include "pelineedit.h"
#include "pelineeditdate.h"
#include "petextedit.h"
#include "pewidget.h"
#include <qlayout.h>

NK2BoKeEditor::NK2BoKeEditor(const QValueList<PimRecordCell> &record, QWidget *parent, const char *name,
                             bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    Global::setInputMethods(0x301f);
    setCaption(tr("写日志"));
    clearWFlags(WStyle_Minimize);
    setName("NK2BoKeEditor");
    qt_vendor_reserved = TRUE;
    setFont(QFont("times", 12));
    if (record.count() == 0)
        m_record = initRecordData();
    else
        m_record = record;
    m_count = m_record.count();
    SetCustomButtons(3);
    createEditChildWidget();
    m_layout = new QVBoxLayout(this, 2, 2);
    m_layout->setAlignment(AlignTop);
    m_layout->addWidget(m_widget);
    m_children = (QObjectList *)m_widget->children();
    ((QWidget *)m_children->at(2))->setFocus();
}

void NK2BoKeEditor::createEditChildWidget()
{
    m_widget = new PEWidget(this);
    m_grid = new QGridLayout(m_widget, 4, 4, 2, 2);
    m_grid->setAlignment(AlignTop);

    m_label = new QLabel(m_record[0].getName(), m_widget);
    m_label->setFixedSize(36, 21);
    m_grid->addWidget(m_label, 0, 0);
    QString date = m_record[0].getValue();
    m_date = new PELineEditDate(date, m_widget);
    m_date->setFixedHeight(21);
    m_grid->addWidget(m_date, 0, 1);
    connect(m_date, SIGNAL(PE_ReturnPress( INT32 )), this, SLOT(dealwithKeyPress(INT32 )));

    m_label = new QLabel(m_record[1].getName(), m_widget);
    m_label->setFixedSize(36, 21);
    m_grid->addWidget(m_label, 0, 2, AlignRight);
    m_combo = new PEComboBox(FALSE, m_widget);
    m_combo->setFixedHeight(21);
    QStringList weather = m_record[1].getList();
    QString cur = m_record[1].getValue();
    QStringList pics;
    pics << tr((BOKE_PIC + "QingTian.png").latin1()) << tr((BOKE_PIC + "DuoYun.png").latin1())
         << tr((BOKE_PIC + "XiaYu.png").latin1()) << tr((BOKE_PIC + "XiaXue.png").latin1())
         << tr((BOKE_PIC + "DaFeng.png").latin1());
    for (int i = 0; i < 5; i++)
        m_combo->insertItem(QPixmap(pics[i]), weather[i], i);
    int index = weather.findIndex(cur);
    m_combo->setCurrentItem(index);
    m_combo->setEdited(FALSE);
    m_grid->addWidget(m_combo, 0, 3, AlignLeft);
    connect(m_combo, SIGNAL(PE_ReturnPress( INT32 )), this, SLOT(dealwithKeyPress(INT32 )));

    m_label = new QLabel(m_record[2].getName(), m_widget);
    m_label->setFixedSize(36, 21);
    m_grid->addWidget(m_label, 1, 0);
    m_line = new PELineEdit(m_widget);
    m_line->setMaxLength(50);
    m_line->setDefInputMethods(0x381f, 8);
    m_line->setFixedHeight(21);
    m_line->setText(m_record[2].getValue());
    m_line->setEdited(FALSE);
    m_grid->addMultiCellWidget(m_line, 1, 1, 1, 3);
    connect(m_line, SIGNAL(PE_ReturnPress( INT32 )), this, SLOT(dealwithKeyPress(INT32 )));

    m_label = new QLabel(m_record[3].getName(), m_widget);
    m_label->setFixedSize(36, 21);
    m_grid->addWidget(m_label, 2, 0, AlignTop);
    m_text = new PETextEdit(m_widget);
    m_text->setMaxLength(500);
    m_text->setWordWrap(QMultiLineEdit::WidgetWidth);
    m_text->setWrapPolicy(QMultiLineEdit::Anywhere);
    m_text->setText(m_record[3].getValue());
    m_text->setEdited(FALSE);
    m_text->setDefInputMethods(0x381f, 8);
    m_grid->addMultiCellWidget(m_text, 2, 2, 1, 3);
    connect(m_text, SIGNAL(PE_ReturnPress( INT32 )), this, SLOT(dealwithKeyPress(INT32 )));

    m_label = new QLabel(m_record[4].getName(), m_widget);
    m_label->setFixedSize(36, 33);
    m_grid->addWidget(m_label, 3, 0);
    m_rec = new PELineEdit(m_widget);
    m_rec->setFixedHeight(26);
    m_rec->setReadOnly(TRUE);
    m_rec->setEnabled(FALSE);
    m_recFile = m_record[4].getValue();
    m_oldRecFile = m_recFile;
    showRecEdit();
    m_rec->setEdited(FALSE);
    m_grid->addMultiCellWidget(m_rec, 3, 3, 1, 3);
    connect(m_rec, SIGNAL(PE_ReturnPress( INT32 )), this, SLOT(dealwithKeyPress(INT32)));
}

void NK2BoKeEditor::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        to_SavePimRecord();
        break;
    case WindowDecorationInterface::ExtraB:
        to_PlayRec();
        break;
    case WindowDecorationInterface::ExtraC:
        to_Record();
        break;
    }
}

void NK2BoKeEditor::to_SavePimRecord()
{
    if (!pimEdited())
        close();
    else if (nameExist()) {
        savePimRecord();
        close();
        setResult(Accepted);
    } else
        showNoName();
}

void NK2BoKeEditor::closeEvent(QCloseEvent *e)
{
    if (pimEdited()) {
        QMessageBox box(tr("提示"), tr("记录已更改,是否保存?"), QMessageBox::Information,
                        QMessageBox::Yes | QMessageBox::Default, QMessageBox::No,
                        QMessageBox::Cancel | QMessageBox::Escape, this);
        box.setButtonText(QMessageBox::Yes, tr("是"));
        box.setButtonText(QMessageBox::No, tr("否"));
        box.setButtonText(QMessageBox::Cancel, tr("取消"));
        switch (box.exec()) {
        case QMessageBox::Yes:
            if (nameExist()) {
                // vendor bug: the old recording is removed also when it is still the page's
#ifdef __mips__
                if (!m_oldRecFile.isEmpty() && QFile::exists(m_oldRecFile))
#else
                if (!m_oldRecFile.isEmpty() && m_oldRecFile != m_recFile && QFile::exists(m_oldRecFile))
#endif
                    QFile::remove(m_oldRecFile);
                savePimRecord();
                e->accept();
                setResult(Accepted);
            } else {
                showNoName();
                e->ignore();
            }
            break;
        case QMessageBox::No:
            if (m_recFile != m_oldRecFile && QFile::exists(m_recFile))
                QFile::remove(m_recFile);
            e->accept();
            setResult(Rejected);
            break;
        default:
            e->ignore();
            break;
        }
    } else {
        e->accept();
        setResult(Rejected);
    }
}

bool NK2BoKeEditor::pimEdited()
{
    m_children = (QObjectList *)m_widget->children();
    for (unsigned int i = 0; i < m_count; i++) {
        m_type = m_record[i].getType();
        switch (m_type) {
        case PimCombo:
            if (m_combo->edited())
                return TRUE;
            break;
        case PimDate:
            if (m_date->edited())
                return TRUE;
            break;
        case PimText:
            m_text = (PETextEdit *)m_children->at((i + 1) * 2);
            if (m_text->edited())
                return TRUE;
            break;
        case PimRec:
            if (m_rec->edited())
                return TRUE;
            break;
        default:
            m_line = (PELineEdit *)m_children->at((i + 1) * 2);
            if (m_line->edited())
                return TRUE;
            break;
        }
    }
    return FALSE;
}

QString NK2BoKeEditor::GetButtonImageSrc(WindowDecorationInterface::Button b, int state) const
{
    QString path = BOKE_PIC;
    bool pressed = (state & 1) && (state & 2);
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        path += pressed ? "save_clk.png" : "save.png";
        break;
    case WindowDecorationInterface::ExtraB:
        path += pressed ? "play_clk.png" : "play.png";
        break;
    case WindowDecorationInterface::ExtraC:
        path += pressed ? "record_clk.png" : "record.png";
        break;
    }
    return path;
}

NK2BoKeEditor::~NK2BoKeEditor()
{
}

void NK2BoKeEditor::savePimRecord()
{
    m_children = (QObjectList *)m_widget->children();
    for (unsigned int i = 0; i < m_count; i++) {
        m_type = m_record[i].getType();
        switch (m_type) {
        case PimDate:
            m_date = (PELineEditDate *)m_children->at((i + 1) * 2);
            m_record[i] = PimRecordCell(m_type, m_record[i].getName(), m_date->text());
            m_date->setEdited(FALSE);
            break;
        case PimCombo:
            m_combo = (PEComboBox *)m_children->at((i + 1) * 2);
            m_record[i] = PimRecordCell(m_type, m_record[i].getName(), m_combo->currentText(), m_record[i].getList());
            m_combo->setEdited(FALSE);
            break;
        case PimRec:
            m_rec = (PELineEdit *)m_children->at((i + 1) * 2);
            m_record[i] = PimRecordCell(m_type, m_record[i].getName(), m_recFile);
            m_rec->setEdited(FALSE);
            break;
        case PimText:
            m_text = (PETextEdit *)m_children->at((i + 1) * 2);
            m_record[i] = PimRecordCell(PimText, m_record[i].getName(), m_text->text());
            m_text->setEdited(FALSE);
            break;
        default:
            m_line = (PELineEdit *)m_children->at((i + 1) * 2);
            m_record[i] = PimRecordCell(m_type, m_record[i].getName(), m_line->text());
            m_line->setEdited(FALSE);
            break;
        }
    }
}

QValueList<PimRecordCell> NK2BoKeEditor::initRecordData()
{
    QValueList<PimRecordCell> record;
    record.append(PimRecordCell(BKDirayField[0], tr(BKDirayName[0].latin1()), ""));
    QStringList weather;
    weather << tr("晴天") << tr("阴天") << tr("雨天") << tr("雪天") << tr("大风");
    QString cur = weather.first();
    record.append(PimRecordCell(BKDirayField[1], tr(BKDirayName[1].latin1()), cur, weather));
    record.append(PimRecordCell(BKDirayField[2], tr(BKDirayName[2].latin1()), ""));
    record.append(PimRecordCell(BKDirayField[3], tr(BKDirayName[3].latin1()), ""));
    record.append(PimRecordCell(BKDirayField[4], tr(BKDirayName[4].latin1()), ""));
    return record;
}

// id < 0: a new page.
void NK2BoKeEditor::SaveBoKeRecord(long id, QValueList<PimRecordCell> &record)
{
    if (!PimDiskIsFull()) {
        char *sql;
        if (id >= 0)
            sql = sqlite3_mprintf("UPDATE %q SET %q='%q',%q='%q',%q='%q',%q='%q',%q='%q' WHERE OID=%u;", BOKE_TABLE,
                                  "RFD1", record[0].getValue().utf8().data(),
                                  "RFD2", record[1].getValue().utf8().data(),
                                  "RFD3", record[2].getValue().utf8().data(),
                                  "RFD4", record[3].getValue().utf8().data(),
                                  "RFD5", record[4].getValue().utf8().data(), (unsigned int)id);
        else
            sql = sqlite3_mprintf("INSERT INTO %q VALUES('%q','%q','%q','%q','%q');", BOKE_TABLE,
                                  record[0].getValue().utf8().data(), record[1].getValue().utf8().data(),
                                  record[2].getValue().utf8().data(), record[3].getValue().utf8().data(),
                                  record[4].getValue().utf8().data());
        int r = sqlite3_exec(ptDBHandle, sql, 0, 0, 0);
        sqlite3_free(sql);
        if (r != SQLITE_OK)
            showDBErrorMessage(r);
#ifndef NOAH_NO_SYNC
        else
            sync();
#endif
    } else {
        showDBErrorMessage(SQLITE_FULL);
    }
}

void NK2BoKeEditor::dealwithKeyPress(INT32 key)
{
    m_children = (QObjectList *)m_widget->children();
    switch (key) {
    case Key_Return:
    case Key_Right:
    case Key_Down:
        if ((QWidget *)m_children->at(m_count * 2) != m_widget->focusWidget())
            m_widget->focusNextPrevChild(TRUE);
        break;
    case Key_Left:
    case Key_Up:
        if ((QWidget *)m_children->at(2) != m_widget->focusWidget())
            m_widget->focusNextPrevChild(FALSE);
        break;
    case Key_Escape:
        close();
        break;
    }
}

void NK2BoKeEditor::to_SelEmotion()
{
    m_children = (QObjectList *)m_widget->children();
    QWidget *text = (QWidget *)m_children->at(8);
    if (m_widget->focusWidget() == text) {
        m_emotion = "";
        NK2BKSelEmotion dlg(this, 0, TRUE);
        dlg.showMaximized();
        connect(&dlg, SIGNAL(selected(const QString &)), this, SLOT(to_SaveEmotion( const QString &)));
        dlg.exec(FALSE);
    }
}

bool NK2BoKeEditor::nameExist()
{
    m_children = (QObjectList *)m_widget->children();
    m_line = (PELineEdit *)m_children->at(6);
    bool empty = m_line->text().isEmpty();
    return !empty;
}

void NK2BoKeEditor::renameOK(QString &file)
{
    if (!m_recFile.isEmpty() && m_recFile != m_oldRecFile && file != m_recFile && QFile::exists(m_recFile))
        QFile::remove(m_recFile);
    m_recFile = file;
    showRecEdit();
}

void NK2BoKeEditor::showNoName()
{
    QMessageBox box(tr("提示"), tr("标题不能为空！"), QMessageBox::Information,
                    QMessageBox::Yes | QMessageBox::Default, 0, 0, this);
    box.setButtonText(QMessageBox::Yes, tr("确定"));
    QTimer::singleShot(1000, &box, SLOT(close()));
    box.exec();
}

void NK2BoKeEditor::to_PlayRec()
{
    if (m_recFile.isEmpty())
        return;
    NK2PimRecPlay dlg(m_recFile, this, 0, TRUE, 0, TRUE);
    dlg.setGeometry(70, 70, 180, 100);
    int state = dlg.getState();
    if (state == 0)
        dlg.exec(FALSE);
    else {
        QString text("");
        switch (state) {
        case 1:
            text = tr("初始化设备出现异常,\n可能设备正在被占用!");
            break;
        case 2:
            text = tr("不能播放!");
            break;
        default:
            text = tr("不能播放!");
            break;
        }
        QMessageBox box(tr("提示"), text, QMessageBox::Information, QMessageBox::Default, 0, 0, this);
        box.move(60, 60);
        QTimer::singleShot(3000, &box, SLOT(close()));
        box.exec();
    }
}

void NK2BoKeEditor::to_Record()
{
    int rate = 20;
    NK2RecoderDialog *dlg = new NK2RecoderDialog(rate, this, "record Dialog", TRUE, 0, TRUE);
    int state = dlg->getState();
    if (state == 0) {
        dlg->exec(FALSE);
        QString file = dlg->getFileName();
        delete dlg;
        if (!file.isEmpty()) {
            NK2RecRename rename(file, this, 0, TRUE, 0, TRUE);
            rename.showMaximized();
            rename.setCaption(tr("个人心语"));
            connect(&rename, SIGNAL(renameOK(QString &)), this, SLOT(renameOK(QString &)));
            rename.exec(FALSE);
            if (rename.result() != QDialog::Accepted)
                QFile::remove(file);
        }
    } else {
        delete dlg;
        QString text("");
        switch (state) {
        case 1:
            text = tr("初始化设备出现异常,\n可能设备正在被占用!");
            break;
        case 2:
            text = tr("存储空间不足!");
            break;
        default:
            text = tr("不能录音!");
            break;
        }
        QMessageBox box(tr("提示"), text, QMessageBox::Information, QMessageBox::Default, 0, 0, this);
        box.move(60, 60);
        QTimer::singleShot(3000, &box, SLOT(close()));
        box.exec();
    }
}

void NK2BoKeEditor::showRecEdit()
{
    QFileInfo info(m_recFile);
    m_rec->setText(info.fileName());
    m_rec->setEdited(TRUE);
}

void NK2BoKeEditor::keyPressEvent(QKeyEvent *e)
{
    if (!e || e->key() == Key_Escape)
        return;
    QDialog::keyPressEvent(e);
}

void NK2BoKeEditor::showDBErrorMessage(long error)
{
    QString text = NK2BoKe::getDBErrorMessage(error);
    if (!text.isEmpty()) {
        QMessageBox box(tr("提示"), text, QMessageBox::Information, QMessageBox::Default, 0, 0, this);
        box.move(60, 60);
        QTimer::singleShot(3000, &box, SLOT(close()));
        box.exec();
    }
}

QString NK2BoKeEditor::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("保存");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("播放");
        break;
    case WindowDecorationInterface::ExtraC:
        tip = tr("录音");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

void NK2BoKeEditor::to_SaveEmotion(const QString &file)
{
    m_emotion = file;
}

QValueList<PimRecordCell> NK2BoKeEditor::get_PimRecord() const
{
    return m_record;
}
