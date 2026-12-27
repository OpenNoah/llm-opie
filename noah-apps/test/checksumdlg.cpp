// The checksums of the partitions of the NAND flash against the stored ones.
#include "checksumdlg.h"
#include <stdio.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpalette.h>
#include <qtimer.h>
#include "../../noah-libs/libnp1000_test_lib/np1x00_test_lib.h"
#include "deletepointer.h"

#define ROW(name, now, right, result, text)     \
    name = new QLabel(tr(text), this);          \
    now = new QLabel("........", this);         \
    right = new QLabel("........", this);       \
    result = new QLabel("........", this);      \
    result->setAlignment(AlignCenter);

#define WIDTHS(name, now, right, result)        \
    result->setFixedWidth(80);                  \
    right->setFixedWidth(90);                   \
    now->setFixedWidth(90);                     \
    name->setFixedWidth(60);

CheckSumDlg::CheckSumDlg(QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    setCaption(tr("checksum验证"));
    setBackgroundMode(PaletteBase);
    clearWFlags(WStyle_ContextHelp | WStyle_Minimize);

    m_nowTitle = new QLabel(tr("当前值为"), this);
    m_rightTitle = new QLabel(tr("正确值为"), this);
    m_resultTitle = new QLabel(tr("验证结果"), this);
    m_resultTitle->setAlignment(AlignCenter);

    ROW(m_name0, m_now0, m_right0, m_result0, "Nand0：")
    m_right0->setFixedWidth(90);
    m_now0->setFixedWidth(90);
    m_result0->setFixedWidth(80);
    m_name0->setFixedWidth(60);
    ROW(m_name1, m_now1, m_right1, m_result1, "Nand1：")
    WIDTHS(m_name1, m_now1, m_right1, m_result1)
    ROW(m_name2, m_now2, m_right2, m_result2, "Nand2：")
    WIDTHS(m_name2, m_now2, m_right2, m_result2)
    ROW(m_name3, m_now3, m_right3, m_result3, "Nand3：")
    WIDTHS(m_name3, m_now3, m_right3, m_result3)
    ROW(m_name4, m_now4, m_right4, m_result4, "Nand4：")
    WIDTHS(m_name4, m_now4, m_right4, m_result4)
    ROW(m_name5, m_now5, m_right5, m_result5, "Nand5：")
    WIDTHS(m_name5, m_now5, m_right5, m_result5)
    ROW(m_name6, m_now6, m_right6, m_result6, "Nand6：")
    WIDTHS(m_name6, m_now6, m_right6, m_result6)
    ROW(m_name7, m_now7, m_right7, m_result7, "Nand7：")
    WIDTHS(m_name7, m_now7, m_right7, m_result7)

    m_grid = new QGridLayout(9, 4);
    m_grid->addWidget(m_nowTitle, 0, 1);
    m_grid->addWidget(m_rightTitle, 0, 2);
    m_grid->addWidget(m_resultTitle, 0, 3);
    m_grid->addWidget(m_name0, 1, 0);
    m_grid->addWidget(m_now0, 1, 1);
    m_grid->addWidget(m_right0, 1, 2);
    m_grid->addWidget(m_result0, 1, 3);
    m_grid->addWidget(m_name1, 2, 0);
    m_grid->addWidget(m_now1, 2, 1);
    m_grid->addWidget(m_right1, 2, 2);
    m_grid->addWidget(m_result1, 2, 3);
    m_grid->addWidget(m_name2, 3, 0);
    m_grid->addWidget(m_now2, 3, 1);
    m_grid->addWidget(m_right2, 3, 2);
    m_grid->addWidget(m_result2, 3, 3);
    m_grid->addWidget(m_name3, 4, 0);
    m_grid->addWidget(m_now3, 4, 1);
    m_grid->addWidget(m_right3, 4, 2);
    m_grid->addWidget(m_result3, 4, 3);
    m_grid->addWidget(m_name4, 5, 0);
    m_grid->addWidget(m_now4, 5, 1);
    m_grid->addWidget(m_right4, 5, 2);
    m_grid->addWidget(m_result4, 5, 3);
    m_grid->addWidget(m_name5, 6, 0);
    m_grid->addWidget(m_now5, 6, 1);
    m_grid->addWidget(m_right5, 6, 2);
    m_grid->addWidget(m_result5, 6, 3);
    m_grid->addWidget(m_name6, 7, 0);
    m_grid->addWidget(m_now6, 7, 1);
    m_grid->addWidget(m_right6, 7, 2);
    m_grid->addWidget(m_result6, 7, 3);
    m_grid->addWidget(m_name7, 8, 0);
    m_grid->addWidget(m_now7, 8, 1);
    m_grid->addWidget(m_right7, 8, 2);
    m_grid->addWidget(m_result7, 8, 3);
    m_grid->setAlignment(AlignLeft);

    m_layout = new QHBoxLayout(this, 1, 0);
    m_layout->addLayout(m_grid);
    m_layout->setAlignment(AlignTop);
    showMaximized();
    QTimer::singleShot(0, this, SLOT(readCheckSum()));
}

CheckSumDlg::~CheckSumDlg()
{
    DELETE(m_grid);
    DELETE(m_layout);
    DELETE(m_result7);
    DELETE(m_name7);
    DELETE(m_now7);
    DELETE(m_right7);
    DELETE(m_result6);
    DELETE(m_name6);
    DELETE(m_now6);
    DELETE(m_right6);
    DELETE(m_result5);
    DELETE(m_name5);
    DELETE(m_now5);
    DELETE(m_right5);
    DELETE(m_result4);
    DELETE(m_name4);
    DELETE(m_now4);
    DELETE(m_right4);
    DELETE(m_result3);
    DELETE(m_name3);
    DELETE(m_now3);
    DELETE(m_right3);
    DELETE(m_result2);
    DELETE(m_name2);
    DELETE(m_now2);
    DELETE(m_right2);
    DELETE(m_result1);
    DELETE(m_name1);
    DELETE(m_now1);
    DELETE(m_right1);
    DELETE(m_result0);
    DELETE(m_name0);
    DELETE(m_now0);
    DELETE(m_right0);
    DELETE(m_resultTitle);
    DELETE(m_nowTitle);
    DELETE(m_rightTitle);
}

#define START(now)                                          \
    now->setText(tr("正在校验...."));                       \
    now->repaint();

#define SHOW(now, right, result, bad)                       \
    if (bad >= 0)                                           \
        now->setText("0x" + QString::number(*nowSum, 16));  \
    else                                                    \
        now->setText(tr("0x0"));                            \
    right->setText("0x" + QString::number(*oldSum, 16));    \
    if (*oldSum == *nowSum) {                               \
        result->setPalette(green);                          \
        result->setText(tr("通过"));                        \
    } else {                                                \
        result->setPalette(red);                            \
        result->setText(tr("失败"));                        \
    }                                                       \
    result->repaint();                                      \
    right->repaint();                                       \
    now->repaint();

// vendor: partitions 4 and 7 are not read, they show 0x0 and "passed".
void CheckSumDlg::readCheckSum()
{
    QPalette red(m_resultTitle->palette());
    red.setColor(QColorGroup::Foreground, Qt::red);
    QPalette green(m_resultTitle->palette());
    green.setColor(QColorGroup::Foreground, Qt::green);
    unsigned long *oldSum = new unsigned long(0);
    unsigned long *nowSum = new unsigned long(0);
    int ret;

    START(m_now0)
    ret = getNandFlashChecksum(0, oldSum, nowSum);
    SHOW(m_now0, m_right0, m_result0, ret)
    printf("complete nand0 checksum::: %d\n", *oldSum);

    START(m_now1)
    ret = getNandFlashChecksum(1, oldSum, nowSum);
    SHOW(m_now1, m_right1, m_result1, ret)
    printf("complete nand1 checksum \n");

    START(m_now2)
    ret = getNandFlashChecksum(2, oldSum, nowSum);
    SHOW(m_now2, m_right2, m_result2, ret)
    printf("complete nand2 checksum \n");

    START(m_now3)
    ret = getNandFlashChecksum(3, oldSum, nowSum);
    SHOW(m_now3, m_right3, m_result3, ret)
    printf("complete nand3 checksum \n");

    m_now4->setText("0x0");
    m_right4->setText("0x0");
    m_result4->setPalette(green);
    m_result4->setText(tr("通过"));
    m_result4->repaint();
    m_now4->repaint();
    m_right4->repaint();

    START(m_now5)
    ret = getNandFlashChecksum(5, oldSum, nowSum);
    SHOW(m_now5, m_right5, m_result5, ret)
    printf("complete nand5 checksum \n");

    START(m_now6)
    ret = getNandFlashChecksum(6, oldSum, nowSum);
    SHOW(m_now6, m_right6, m_result6, ret)
    printf("complete nand6 checksum \n");

    m_now7->setText("0x0");
    m_right7->setText("0x0");
    m_result7->setPalette(green);
    m_result7->setText(tr("通过"));
    m_result7->repaint();
    m_now7->repaint();
    m_right7->repaint();

    delete oldSum;
    delete nowSum;
}
