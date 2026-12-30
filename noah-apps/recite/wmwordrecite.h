/*
 * wmwordrecite.h: WMWordRecite, the settings before the study: grade (or the word book), group, method and speed.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's; member names are ours.
 */
#ifndef WMWORDRECITE_H
#define WMWORDRECITE_H

#include <nmqdialog.h>

class QLabel;
class QComboBox;
class QPushButton;
class WMWordDisplay;

class WMWordRecite : public NMQDialog
{
    Q_OBJECT
public:
    WMWordRecite(QWidget *parent = 0, const char *name = 0);
    ~WMWordRecite();
    void lessonInit();
    void groupInit(unsigned char grade);
    void speedInit();
    void changeFocus();

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);
    void paintEvent(QPaintEvent *e);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *e);
#endif

public slots:
    void procLesson(int index);
    void procScan(int index);
    void procConfirm();
    void procrCancel();

private:
    WMWordDisplay *m_display;       /* +0xd4 */
    int m_unused;                   /* +0xd8 */
    QLabel *m_lessonLabel;          /* +0xdc */
    QComboBox *m_lesson;            /* +0xe0 */
    QLabel *m_groupLabel;           /* +0xe4 */
    QComboBox *m_group;             /* +0xe8 */
    QLabel *m_methodLabel;          /* +0xec */
    QComboBox *m_method;            /* +0xf0 */
    QLabel *m_speedLabel;           /* +0xf4 */
    QComboBox *m_speed;             /* +0xf8 */
    QPushButton *m_confirm;         /* +0xfc */
    QPushButton *m_return;          /* +0x100 */
    unsigned int m_groupNum;        /* +0x104 groups of the grade */
    unsigned short m_lastGroupWordNum;  /* +0x108 words of the last group */
    unsigned short m_focus;         /* +0x10a the control that has the focus, 0 to 5 */
};

#endif
