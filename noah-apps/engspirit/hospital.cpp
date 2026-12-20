/*
 * hospital.cpp: the hospital windows (vendor TU 0x4a1db0..0x4a7430). The
 * TU includes <iostream> through hospital.h (static initialiser at 0x4a1f78,
 * after the dialog_scroll_end() / dialog_text_end() slots).
 *
 * Vendor quirks kept:
 * - T_hospital_dialog's pay / cancel menu measures the GBK labels with
 *   QFontMetrics::width(QString(const char *)) (Latin-1 decoded), so the
 *   touch rectangles do not match the drawn (codec-decoded) text width.
 * - paintEvent() calls QPixmap::isNull() on the medicine picture and ignores
 *   the result.
 * - T_hospital_dialog's destructor stops the music T_hospital started; the
 *   ok / fail windows opened from it then run without music.
 * - T_hospital_ok's text has the typo "清多注意卫生" (for 请).
 */
#include <qapplication.h>
#include <qtextcodec.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qimage.h>
#include <qfont.h>
#include <qcolor.h>
#include <stdio.h>

#include "hospital.h"
#include "petrole.h"
#include "randtrigger.h"
#include "room.h"
#include "qpetsoundplayer.h"

const char *medicine_data[5][4] = {
    { "", "您好，现在您的身体一切正常。记得要经常锻炼，这样才能保持身体健康哦！", "0", "" },
    { "绿雪草药",
      "真不幸，您已身体不舒服，不过别担心，我马上给您开药。您需要(绿雪草药)一瓶，价格100金币，您现在就服用吗？",
      "100", "1.png" },
    { "魔幻药水",
      "真不幸，您已身患小病，不过别担心，我马上给您开药。您需要(魔幻药水)一瓶，价格300金币，您现在就服用吗？",
      "300", "2.png" },
    { "九幽灵芝",
      "真不幸，您已身患重病，不过别担心，我马上给您开药。您需要(九幽灵芝)一瓶，价格500金币，您现在就服用吗？",
      "500", "3.png" },
    { "冰封人参",
      "真不幸，您已身患绝症，不过别担心，我马上给您开药。您需要(冰封人参)一瓶，价格700金币，您现在就服用吗？",
      "700", "4.png" },
};

T_hospital::~T_hospital()
{
}

T_hospital::T_hospital()
    : QWidget(0, 0, 0)
{
    setGeometry(0, 0, 320, 240);

    QPixmap back(QString("/mnt/Data/pe/icons/hospital_back.png"));
    setBackgroundPixmap(back);
    QPetSoundPlayer::RepeatPlaySound("药店背景音乐.mp3", -1, true);
}

/* The nurse's text has been read: healthy -> close; otherwise hide the text
 * and show the medicine (paintEvent) until "next" brings up the menu. */
void T_hospital_dialog::dialog_scroll_end()
{
    if (medicine == 0) {
        delete this;
    } else {
        text_view->hide();
        show_medicine = true;
    }
}

T_hospital_dialog::T_hospital_dialog()
    : QWidget(0, 0, 0)
{
    show_medicine = false;
    menu_shown = false;
    setGeometry(0, 0, 320, 240);

    QPixmap back(QString("/mnt/Data/pe/icons/hospital_back.png"));
    QPixmap dialog(QString("/mnt/Data/pe/icons/public/Dialog.png"));
    QPainter p(&back);
    p.drawPixmap(0, 0, dialog);
    p.setFont(QFont("noah", 12, 50));
    p.setPen(QColor(255, 255, 255));
    p.drawText(22, 151, qApp->defaultCodec()->toUnicode("艾迪娅"));
    setBackgroundPixmap(back);

    int percent = pet->health * 100 / pet->health_max;
    bool single_page;
    if (percent > 50) {
        medicine = 0;
        single_page = true;
    } else if (percent > 30) {
        medicine = 1;
        single_page = false;
    } else if (percent > 20) {
        medicine = 2;
        single_page = false;
    } else if (percent > 10) {
        medicine = 3;
        single_page = false;
    } else {
        medicine = 4;
        single_page = false;
    }

    text_view = new myTextView(this, QPixmap(), true,
                               qApp->defaultCodec()->toUnicode(medicine_data[medicine][1]),
                               10, 157, 280, 76, single_page, QFont("noah", 12, 75),
                               QColor(255, 255, 255));
    connect(text_view, SIGNAL(scroll_end()), this, SLOT(dialog_scroll_end()));
    connect(text_view, SIGNAL(text_end()), this, SLOT(dialog_text_end()));
    next_tip = new next_page_tip(this, 290, 210, "/mnt/Data/pe/icons/btn_origin_dialog_next.png",
                                 "/mnt/Data/pe/icons/btn_press_dialog_next.png");
}

void T_hospital_dialog::dialog_text_end()
{
}

void T_hospital_ok::dialog_scroll_end()
{
    delete this;
}

void T_hospital_fail::dialog_scroll_end()
{
    delete this;
}

T_hospital_ok::T_hospital_ok()
    : QWidget(0, 0, 0)
{
    setGeometry(0, 0, 320, 240);

    QPixmap back(QString("/mnt/Data/pe/icons/hospital_back.png"));
    QPixmap dialog(QString("/mnt/Data/pe/icons/public/Dialog.png"));
    QPainter p(&back);
    p.drawPixmap(0, 0, dialog);
    p.setFont(QFont("noah", 12, 50));
    p.setPen(QColor(255, 255, 255));
    p.drawText(22, 151, qApp->defaultCodec()->toUnicode("艾迪娅"));
    setBackgroundPixmap(back);

    /* Vendor quirk: 清 for 请 in the text. */
    text_view = new myTextView(this, QPixmap(), true,
                               qApp->defaultCodec()->toUnicode("您的病已经好了，以后清多注意卫生，多锻炼身体哦！"),
                               10, 157, 280, 76, true, QFont("noah", 12, 75),
                               QColor(255, 255, 255));
    connect(text_view, SIGNAL(scroll_end()), this, SLOT(dialog_scroll_end()));
    next_tip = new next_page_tip(this, 290, 210, "/mnt/Data/pe/icons/btn_origin_dialog_next.png",
                                 "/mnt/Data/pe/icons/btn_press_dialog_next.png");
}

T_hospital_ok::~T_hospital_ok()
{
}

/* Tapping the nurse (a non-transparent pixel of nurse.png, or anywhere if the
 * picture is missing) opens the diagnosis dialog. */
void T_hospital::mouseReleaseEvent(QMouseEvent *e)
{
    int x = e->x();
    int y = e->y();

    printf("\n**PET**  x = %d\n", x);
    printf("\n**PET**  y = %d\n", y);

    switch (e->button()) {
    case LeftButton: {
        QImage img(QString("/mnt/Data/pe/icons/nurse.png"));
        if (img.isNull()) {
            T_hospital_dialog *dlg = new T_hospital_dialog;
            dlg->show();
            delete this;
        } else {
            QRgb rgb = img.pixel(x, y);
            if (rgb > 0x80000000) {
                T_hospital_dialog *dlg = new T_hospital_dialog;
                dlg->show();
                delete this;
            }
        }
        break;
    }
    }
}

T_hospital_dialog::~T_hospital_dialog()
{
    QPetSoundPlayer::StopPlay();
}

void T_hospital_dialog::paintEvent(QPaintEvent *)
{
    if (show_medicine) {
        QPainter p(this);
        p.setFont(QFont("noah", 12, 50));
        p.setPen(QColor(255, 255, 255));

        QString file("/mnt/Data/pe/icons/drug/");
        file.append(medicine_data[medicine][3]);
        QPixmap pix(file);
        pix.isNull();       /* Vendor quirk: result unused. */
        p.drawPixmap(26, 184, pix);

        p.drawText(85, 195, qApp->defaultCodec()->toUnicode("名称: "));
        p.drawText(85, 210, qApp->defaultCodec()->toUnicode("数量: "));
        p.drawText(85, 225, qApp->defaultCodec()->toUnicode("价格: "));
        p.setPen(QColor(255, 0, 0));
        p.drawText(130, 195, qApp->defaultCodec()->toUnicode(medicine_data[medicine][0]));
        p.drawText(130, 210, qApp->defaultCodec()->toUnicode("1"));
        p.drawText(130, 225, qApp->defaultCodec()->toUnicode(medicine_data[medicine][2]));
        p.end();
    }
}

/* Replaces the medicine view with the pay / cancel menu. */
void T_hospital_dialog::btn_next_click()
{
    show_medicine = false;

    QPixmap pix(320, 70);
    pix.fill(this, 0, 170);
    QPainter p(this);
    p.setFont(QFont("noah", 12, 75));
    p.setPen(QColor(255, 255, 255));
    p.drawPixmap(0, 170, pix);
    QFontMetrics fm = p.fontMetrics();

    /* Vendor quirk: the GBK label is measured Latin-1 decoded. */
    pay_rect = QRect(85, 195 - fm.height(), fm.width("1、  付款"), fm.height());
    p.drawText(85, 195, qApp->defaultCodec()->toUnicode("1、  付款"));
    p.drawLine(85, 196, pay_rect.width() + 85, 196);

    cancel_rect = QRect(85, 220 - fm.height(), fm.width("2、  取消"), fm.height());
    p.drawText(85, 220, qApp->defaultCodec()->toUnicode("2、  取消"));
    p.drawLine(85, 221, cancel_rect.width() + 85, 221);

    menu_shown = true;
}

T_hospital_fail::T_hospital_fail()
    : QWidget(0, 0, 0)
{
    setGeometry(0, 0, 320, 240);

    QPixmap back(QString("/mnt/Data/pe/icons/hospital_back.png"));
    QPixmap dialog(QString("/mnt/Data/pe/icons/public/Dialog.png"));
    QPainter p(&back);
    p.drawPixmap(0, 0, dialog);
    p.setFont(QFont("noah", 12, 50));
    p.setPen(QColor(255, 255, 255));
    p.drawText(22, 148, qApp->defaultCodec()->toUnicode("艾迪娅"));
    setBackgroundPixmap(back);

    text_view = new myTextView(this, QPixmap(), true,
                               qApp->defaultCodec()->toUnicode("对不起，您的余额不足，现在无法支付药费，请确认余额。"),
                               10, 157, 280, 76, true, QFont("noah", 12, 75),
                               QColor(255, 255, 255));
    connect(text_view, SIGNAL(scroll_end()), this, SLOT(dialog_scroll_end()));
    next_tip = new next_page_tip(this, 290, 210, "/mnt/Data/pe/icons/btn_origin_dialog_next.png",
                                 "/mnt/Data/pe/icons/btn_press_dialog_next.png");
}
T_hospital_fail::~T_hospital_fail()
{
}

void T_hospital_dialog::mouseReleaseEvent(QMouseEvent *e)
{
    int x = e->x();
    int y = e->y();

    switch (e->button()) {
    case LeftButton:
        if (menu_shown) {
            printf("\n**pet**  x = %d\n", x);
            printf("\n**pet**  y = %d\n", y);
            if (pay_rect.contains(x, y)) {
                QString price(medicine_data[medicine][2]);
                bool ok;
                if (pet->money >= price.toInt(&ok)) {
                    pet->money_add(-price.toInt(&ok));
                    pet->health_add(pet->health_max);
                    T_hospital_ok *w = new T_hospital_ok;
                    w->show();
                    delete this;
                } else {
                    T_hospital_fail *w = new T_hospital_fail;
                    w->show();
                    delete this;
                }
            } else if (cancel_rect.contains(x, y)) {
                delete this;
            }
        } else if (show_medicine) {
            QRect next_rect(16, 179, 270, 46);
            if (next_rect.contains(x, y))
                btn_next_click();
        }
        break;
    }
}
