#include <qlabel.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qtimer.h>
#include "global.h"
#include "nk2renfiledlg.h"

char invalidChar[9] = { '/', '\\', ':', '*', '?', '"', '<', '>', '|' };

NK2RenFileDlg::NK2RenFileDlg(QString &file, QWidget *parent, const char *name)
    : NMQDialog(parent, name, true, 0, true), fileName(file)
{
    setCaption(tr("重命名"));
    setFont(QFont("times", 16));
    clearWFlags(WStyle_ContextHelp | WStyle_Minimize);
    initUI();
    showMaximized();
}

void NK2RenFileDlg::initUI()
{
    QPixmap back(g_Opie_Pic_Path + "renamedlg_bk.png");
    setBackgroundPixmap(back);

    label = new QLabel(tr("请输入文件名:"), this);
    label->setFont(QFont("noah", 16));
    label->setGeometry(8, 16, 150, 24);
    label->setBackgroundOrigin(ParentOrigin);
    label->setBackgroundPixmap(*backgroundPixmap());

    edit = new QLineEdit(fileName, this);
    edit->setFrame(false);
    edit->setSelection(0, fileName.length());
    edit->setGeometry(18, 43, 218, 24);
    edit->setDefInputMethods(27, 1);

    enterBtn = new QPushButton(tr("确定"), this, "EnterBtn");
    enterBtn->setFont(QFont("times", 12));
    enterBtn->setGeometry(246, 43, 50, 24);
    connect(enterBtn, SIGNAL(clicked()), this, SLOT(enterBtnClicked()));
}

#define DELETE(p) if (p) { delete p; p = 0; }

NK2RenFileDlg::~NK2RenFileDlg()
{
    DELETE(label)
    DELETE(edit)
    DELETE(enterBtn)
}

void NK2RenFileDlg::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Return:
    case Key_Enter:
        enterBtnClicked();
        break;
    case Key_Escape:
        reject();
        break;
    }
    QDialog::keyPressEvent(e);
}

void NK2RenFileDlg::enterBtnClicked()
{
    if (edit->text() == "") {
        QString text = tr("文件名不能为空,\n请输入文件名");
        QMessageBox box(tr("提示"), text, QMessageBox::Information, QMessageBox::Yes, 0, 0, this);
        box.setButtonText(QMessageBox::Yes, tr("确定"));
        QTimer::singleShot(2000, &box, SLOT(reject()));
        box.exec();
    } else {
        QString name = edit->text();
        bool invalid = false;
        for (int i = 0; i < 9; i++) {
            if (name.contains(invalidChar[i]) > 0) {
                invalid = true;
                break;
            }
        }
        if (invalid) {
            QString text = tr("文件名不包含\"\\/:*?\"<>|\"\n字符请重新输入文件名");
            edit->clear();
            QMessageBox box(tr("提示"), text, QMessageBox::Information, QMessageBox::Yes, 0, 0, this);
            box.setButtonText(QMessageBox::Yes, tr("确定"));
            QTimer::singleShot(2000, &box, SLOT(reject()));
            box.exec();
        } else {
            fileName = name;
            accept();
        }
    }
}
