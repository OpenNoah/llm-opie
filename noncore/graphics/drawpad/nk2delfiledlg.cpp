#include "nk2delfiledlg.h"

#include "qembed.h"

#include <iostream>

#include <qlabel.h>
#include <qpushbutton.h>

NK2DelFileDlg::NK2DelFileDlg(QWidget* parent, const char* name)
    : NMQDialog(parent, name, true, 0, true)
{
    setCaption(tr("删除"));
    setFont(QFont("times", 16, 50));
    clearWFlags(WStyle_Minimize);
    SetCustomButtons(0);
    initUI();
}

NK2DelFileDlg::~NK2DelFileDlg()
{
    if (m_pYesBtn)
        delete m_pYesBtn;
    m_pYesBtn = 0;
    if (m_pNoBtn)
        delete m_pNoBtn;
    m_pNoBtn = 0;
}

void NK2DelFileDlg::initUI()
{
    QPixmap back;
    back.convertFromImage(qembed_findImage_utility("deldlg"));
    setBackgroundPixmap(back);

    m_pYesBtn = new QPushButton(tr("是(Y)"), this);
    m_pYesBtn->setFont(QFont("times", 14, 50));
    m_pYesBtn->setGeometry(32, 65, 45, 19);
    connect(m_pYesBtn, SIGNAL(clicked()), this, SLOT(accept()));

    m_pNoBtn = new QPushButton(tr("否(N)"), this);
    m_pNoBtn->setFont(QFont("times", 14, 50));
    m_pNoBtn->setGeometry(124, 65, 45, 19);
    connect(m_pNoBtn, SIGNAL(clicked()), this, SLOT(reject()));

    m_pNameLabel = 0;
}

// one or two lines of 16 columns
void NK2DelFileDlg::setFileName(QString& fileName)
{
    int length = fileName.length();
    if (length > 32)
        return;

    bool twoLines = false;
    if (length > 16) {
        uint i = 0;
        while (i < 16) {
            QChar c = fileName.at(i);
            if (c.row() == 0 && c.cell() < 128)
                i++;
            else
                i += 2;
        }
        fileName.insert(i, '\n');
        twoLines = true;
    }

    erase(50, 23, 139, 36);
    m_pNameLabel = new QLabel(tr(fileName.ascii()), this);
    m_pNameLabel->setBackgroundColor(Qt::white);
    if (twoLines) {
        m_pNameLabel->setGeometry(50, 23, 139, 36);
        return;
    }
    m_pNameLabel->setGeometry(50, 15, 139, 20);
}

QString NK2DelFileDlg::GetButtonImageSrc(WindowDecorationInterface::Button, int) const
{
    return QString("");
}

void NK2DelFileDlg::ButtonClicked(WindowDecorationInterface::Button)
{
}

void NK2DelFileDlg::setTitle(const QString& title)
{
    setCaption(title);
}
