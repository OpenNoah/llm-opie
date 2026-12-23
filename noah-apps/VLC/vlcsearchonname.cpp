/* vlcsearchonname.cpp: vlcSearchOnName. See vlcsearchonname.h. */

#include "vlcsearchonname.h"
#include <qlabel.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include <stdlib.h>

/* The unit's static initialiser: the NK2 picture directory every unit gets, unused here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

QString vlcSearchOnName::getName()
{
    return m_name;
}

void vlcSearchOnName::saveData()
{
    QMessageBox box(0);
    box.setCaption(tr("\xb4\xed\xce\xf3\xcc\xe1\xca\xbe"));   /* 错误提示 */
    box.setIcon(QMessageBox::Warning);
    box.setTextFormat(RichText);
    m_name = m_edit->text();
    if (m_name.isNull() || m_name.isEmpty()) {
        box.setText(tr("\xc3\xfb\xb3\xc6\xb2\xbb\xc4\xdc\xce\xaa\xbf\xd5!"));   /* 名称不能为空! */
        box.exec();
        setFocusProxy(m_edit);
        return;
    }
    accept();
}

vlcSearchOnName::~vlcSearchOnName()
{
}

vlcSearchOnName::vlcSearchOnName(QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true, 0)
{
    setGeometry(80, 60, 160, 120);
    setCaption(tr("\xb2\xe9\xd5\xd2"));   /* 查找 */
    QLabel* l = new QLabel(tr("\xd2\xa9\xc6\xb7\xc3\xfb\xb3\xc6:"), this);   /* 药品名称: */
    l->setAlignment(AlignRight);
    l->setGeometry(15, 25, 60, 21);
    m_edit = new QLineEdit(this);
    m_edit->setGeometry(80, 25, width() - 95, 21);
    m_edit->setDefInputMethods(31, 1);
    m_edit->setMaxLength(32);
    m_ok = new QPushButton(tr("\xc8\xb7\xb6\xa8"), this);   /* 确定 */
    m_ok->setGeometry(width() / 4, 86, 30, 20);
    connect(m_ok, SIGNAL(clicked ()), this, SLOT(saveData()));
    m_cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), this);   /* 取消 */
    m_cancel->setGeometry(width() / 3 * 2, 86, 30, 20);
    connect(m_cancel, SIGNAL(clicked ()), this, SLOT(reject ()));
}
