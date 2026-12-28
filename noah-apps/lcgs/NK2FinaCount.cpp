#include <stdlib.h>
#include "NK2FinaListView.h"
#include <qfont.h>
#include <qimage.h>
#include <qlabel.h>
#include <qmessagebox.h>
#include <qpixmap.h>
#include <qtimer.h>
#include <qpe/qpeapplication.h>
#include "NK2Fina.h"
#include "NK2FinaCount.h"
#include "pelineeditdate.h"

#define PICTURE(name) (QString(getenv("OPIEDIR")) + "/pics/np1000/pimimages/" + name)

NK2FinaCount::NK2FinaCount(QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    qt_vendor_reserved = TRUE;
    clearWFlags(WStyle_Minimize);
    setName("NK2FinaCount");
    SetCustomButtons(1);
    setBackgroundPixmap(QPixmap(PICTURE("countpic.png")));
    creatChildWidget();
}

NK2FinaCount::~NK2FinaCount()
{
}

void NK2FinaCount::creatChildWidget()
{
    m_fromLabel = new QLabel(tr("开始日期"), this);
    m_fromLabel->setGeometry(50, 23, 70, 19);
    m_from = new PELineEditDate(this);
    m_from->setGeometry(136, 23, 127, 23);
    m_from->setAlignment(AlignCenter);
    m_toLabel = new QLabel(tr("结束日期"), this);
    m_toLabel->setGeometry(50, 59, 70, 19);
    m_to = new PELineEditDate(this);
    m_to->setGeometry(136, 59, 127, 23);
    m_to->setAlignment(AlignCenter);
    m_inLabel = new QLabel(tr("收入"), this);
    m_inLabel->setGeometry(50, 110, 70, 19);
    m_in = new QLabel("", this);
    m_in->setGeometry(136, 110, 127, 19);
    m_outLabel = new QLabel(tr("支出"), this);
    m_outLabel->setGeometry(50, 140, 70, 19);
    m_out = new QLabel("", this);
    m_out->setGeometry(136, 140, 127, 19);
    m_totalLabel = new QLabel(tr("合计"), this);
    m_totalLabel->setGeometry(50, 170, 70, 19);
    m_total = new QLabel(tr(""), this);
    m_total->setGeometry(136, 170, 127, 19);
    m_totalLabel->setFont(QFont("noah", 16, 87));
    m_fromLabel->setBackgroundOrigin(ParentOrigin);
    m_fromLabel->setBackgroundPixmap(QPixmap(PICTURE("countpic.png")));
    m_toLabel->setBackgroundOrigin(ParentOrigin);
    m_toLabel->setBackgroundPixmap(QPixmap(PICTURE("countpic.png")));
    m_inLabel->setBackgroundOrigin(ParentOrigin);
    m_inLabel->setBackgroundPixmap(QPixmap(PICTURE("countpic.png")));
    m_outLabel->setBackgroundOrigin(ParentOrigin);
    m_outLabel->setBackgroundPixmap(QPixmap(PICTURE("countpic.png")));
    m_in->setBackgroundOrigin(ParentOrigin);
    m_in->setBackgroundPixmap(QPixmap(PICTURE("countpic.png")));
    m_out->setBackgroundOrigin(ParentOrigin);
    m_out->setBackgroundPixmap(QPixmap(PICTURE("countpic.png")));
    m_totalLabel->setBackgroundOrigin(ParentOrigin);
    m_totalLabel->setBackgroundPixmap(QPixmap(PICTURE("countpic.png")));
    m_total->setBackgroundOrigin(ParentOrigin);
    m_total->setBackgroundPixmap(QPixmap(PICTURE("countpic.png")));
}

// Sums up the records from the first to the last day. 1: more income, 0: equal, -1: more expenses.
int NK2FinaCount::get_TotalCount(QString from, QString to)
{
    qDebug("NK2FinaCount::get_TotalCount Date In =" + from + "Out = " + to);
    m_inSum = 0;
    m_outSum = 0;
    char **table;
    int rows, columns;
    char *sql = sqlite3_mprintf("SELECT OID FROM %q;", FINA_TABLE);
    int r = sqlite3_get_table(ptDBHandle, sql, &table, &rows, &columns, 0);
#ifdef NOAH_HOST_PORT
    QValueList<int> ids;        // the records' own numbers: 1..rows misses some after a deletion
    for (int row = 1; r == SQLITE_OK && row <= rows; row++)
        ids.append(QString(table[row]).toInt());
    rows = ids.count();
#endif
    sqlite3_free(sql);
    sqlite3_free_table(table);
    if (r != SQLITE_OK) {
        QString text = NK2Fina::getDBErrorMessage(r);
        if (!text.isEmpty()) {
            QMessageBox box(tr("提示"), text, QMessageBox::Information, QMessageBox::Default, 0, 0, this);
            box.move(60, 60);
            QTimer::singleShot(3000, &box, SLOT(close()));
            box.exec();
        }
    }
    QStringList data;
    QString date;
    QString sum;
    while (rows > 0) {
        data.clear();
#ifdef NOAH_HOST_PORT
        data = NK2FinaListView::getCurRecordData(ids[rows - 1]);
#else
        data = NK2FinaListView::getCurRecordData(rows);
#endif
        date = data[1];
        if (date.compare(from) >= 0 && date.compare(to) <= 0) {
            sum = data[2];
            bool ok = FALSE;
            double value = sum.toDouble(&ok);
            if (ok) {
                if (tr("收入") == data[0])
                    m_inSum += value;
                else
                    m_outSum += value;
            }
        }
        rows--;
    }
    if (m_inSum > m_outSum) {
        m_difference = m_inSum - m_outSum;
        return 1;
    }
    m_difference = m_outSum - m_inSum;
    if (m_inSum < m_outSum)
        return -1;
    return 0;
}

void NK2FinaCount::to_CountRecord()
{
    qDebug("NK2FinaCount::to_CountRecord");
    QString from = m_from->text();
    QString to = m_to->text();
    if (from.compare(to) > 0) {
        QString date;
        date = from;
        from = to;
        to = date;
    }
    int r = get_TotalCount(from, to);
    if (r > 0) {
        m_totalLabel->clear();
        m_totalLabel->setText(tr("盈余"));
    } else if (r < 0) {
        m_totalLabel->clear();
        m_totalLabel->setText(tr("超支"));
    }
#ifdef NOAH_HOST_PORT           // the word of the sum before stayed
    else
        m_totalLabel->setText(tr("合计"));
#endif
    m_in->clear();
    m_out->clear();
    m_total->clear();
    m_in->setText(QString::number(m_inSum, 'f', 2));
    m_out->setText(QString::number(m_outSum, 'f', 2));
    m_total->setText(QString::number(m_difference, 'f', 2));
}

void NK2FinaCount::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        to_CountRecord();
        break;
    }
}

QString NK2FinaCount::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("计算");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

#define ICON(name) (QString(getenv("OPIEDIR")) + "/pics/np1000/pimimages/titleicon/" + name)

QImage NK2FinaCount::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QImage image;
    bool pressed = (state & 1) && (state & 2);
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        image = QImage(pressed ? ICON("cal_clk.png") : ICON("cal.png"));
        break;
    }
    return image;
}
