// The versions of the software and of the data: the first word of two files.
#include "editiondlg.h"
#include <qlabel.h>
#include <qlayout.h>
#include <qfile.h>
#include <qtextstream.h>
#include "deletepointer.h"

static const QString s_softwareFile("/opt/.version");
static const QString s_dataFile("/opt/QtPalmtop/data/.version");

EditionDlg::EditionDlg(QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    setCaption(tr("版本测试"));
    setBackgroundMode(PaletteBase);
    clearWFlags(WStyle_ContextHelp | WStyle_Minimize);

    m_softwareName = new QLabel(tr("软件版本："), this);
    m_softwareText = new QLabel("", this);
    m_dataName = new QLabel(tr("数据版本："), this);
    m_dataText = new QLabel("", this);
    readTestItems();

    m_grid = new QGridLayout(2, 2);
    m_grid->addWidget(m_softwareName, 0, 0);
    m_grid->addWidget(m_softwareText, 0, 1);
    m_grid->addWidget(m_dataName, 1, 0);
    m_grid->addWidget(m_dataText, 1, 1);
    m_grid->setAlignment(AlignLeft);

    m_layout = new QHBoxLayout(this, 4, 10);
    m_layout->addLayout(m_grid);
    m_layout->setAlignment(AlignTop);
    showMaximized();
}

EditionDlg::~EditionDlg()
{
    DELETE(m_grid);
    DELETE(m_layout);
    DELETE(m_dataName);
    DELETE(m_dataText);
    DELETE(m_softwareName);
    DELETE(m_softwareText);
}

void EditionDlg::readTestItems()
{
    QFile software(s_softwareFile);
    if (!software.exists())
        m_software = "no found";
    else if (software.open(IO_ReadOnly)) {
        QTextStream stream(&software);
        stream >> m_software;
        software.close();
    } else {
        m_software = "no found";
        qDebug("open file fail");
    }

    QFile data(s_dataFile);
    if (!data.exists())
        m_data = "no found";
    else if (data.open(IO_ReadOnly)) {
        QTextStream stream(&data);
        stream >> m_data;
        data.close();
    } else {
        m_data = "no found";
        qDebug("open file fail");
    }

    m_softwareText->setText(m_software);
    m_dataText->setText(m_data);
}
