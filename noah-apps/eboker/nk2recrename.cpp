#include <qdir.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include "nk2recrename.h"

NK2RecRename::NK2RecRename(QString &fileName, QWidget *parent, const char *name, bool modal, WFlags f,
                           bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    clearWFlags(WStyle_ContextHelp | WStyle_Minimize);
    qt_vendor_reserved = TRUE;
    oldName = fileName;
    QFileInfo info(oldName);
    QString base = info.baseName();

    label = new QLabel(tr("请输入文件名:"), this);
    edit = new QLineEdit(base, this);
    edit->setMaxLength(16);
    edit->setFixedWidth(160);
    edit->setDefInputMethods(0x381f, 1);
    enterBtn = new QPushButton(tr("确定"), this);
    enterBtn->setFixedWidth(50);
    cancelBtn = new QPushButton(tr("取消"), this);
    cancelBtn->setFixedWidth(50);

    labelLayout = new QHBoxLayout();
    labelLayout->addSpacing(5);
    labelLayout->addWidget(label);
    labelLayout->addStretch();
    editLayout = new QHBoxLayout();
    editLayout->addSpacing(5);
    editLayout->addWidget(edit);
    editLayout->addSpacing(10);
    editLayout->addWidget(enterBtn);
    editLayout->addSpacing(5);
    editLayout->addWidget(cancelBtn);
    editLayout->addStretch();
    layout = new QVBoxLayout(this);
    layout->addSpacing(20);
    layout->addLayout(labelLayout);
    layout->addSpacing(10);
    layout->addLayout(editLayout);
    layout->addStretch();

    connect(enterBtn, SIGNAL(clicked()), this, SLOT(enterBtnClicked()));
    connect(cancelBtn, SIGNAL(clicked()), this, SLOT(CancelBtnClicked()));
}

NK2RecRename::~NK2RecRename()
{
    if (labelLayout) {
        delete labelLayout;
        labelLayout = 0;
    }
    if (editLayout) {
        delete editLayout;
        editLayout = 0;
    }
}

void NK2RecRename::enterBtnClicked()
{
    QString name = edit->text();
    if (isLegalFile(name)) {
        QFileInfo info(oldName);
        QString ext = info.extension(FALSE);
        if (!ext.isEmpty())
            ext = "." + ext;
        newName = info.dirPath() + "/" + name + ext;
        if (newName == oldName) {
            emit renameOK(oldName);
            accept();
        } else {
            QDir dir = info.dir();
            if (!dir.exists(newName)) {
                if (dir.rename(oldName, newName))
                    emit renameOK(newName);
#ifndef __mips__                // vendor: the recording stays on the disk, but not in the page
                else
                    emit renameOK(oldName);
#endif
                accept();
            } else {
                QMessageBox box(tr("提示"), tr("文件重名,请输入另一文件名！"), QMessageBox::Information,
                                QMessageBox::Default, 0, 0, this);
                box.exec();
            }
        }
    } else {
        QMessageBox box(tr("提示"), tr("文件名不能为空\n且不能包含以下字符:\n\\ / : * ? \" < >"),
                        QMessageBox::Information, QMessageBox::Default, 0, 0, this);
        box.exec();
    }
}

void NK2RecRename::CancelBtnClicked()
{
    QFile::remove(oldName);
    reject();
}

bool NK2RecRename::isLegalFile(QString &name)
{
    if (name.isEmpty())
        return FALSE;
    char *const invalid = "\\/:*?\"<>";
    for (unsigned int i = 0; invalid[i]; i++) {
        if (name.find(invalid[i]) >= 0)
            return FALSE;
    }
    return TRUE;
}
