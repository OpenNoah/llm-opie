/*
 * ctmainwindow.h: CTMainWindow, the days of the week and the lessons of one day.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's; member names are ours.
 */
#ifndef CTMAINWINDOW_H
#define CTMAINWINDOW_H

#include <qpixmap.h>
#include <qstring.h>
#include <nmqdialog.h>
#include "ctpublic.h"

class ctEditor;
class ctSelCName;

class CTMainWindow : public NMQDialog
{
    Q_OBJECT
public:
    CTMainWindow(QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0);
    ~CTMainWindow();

    virtual QString GetButtonImageSrc(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);

public slots:
    void setupLabelGetFocus(UINT32 lesson);
    void setupLabelKeyPressed(UINT32 lesson, QKeyEvent *e);
    void editCourse();
    void hideCourseList(const QString &course);
    void procLineEditReturn(const QString &course);

protected:
    void paintEvent(QPaintEvent *e);
    void mousePressEvent(QMouseEvent *e);
    void keyPressEvent(QKeyEvent *e);
    void closeEvent(QCloseEvent *e);

private:
    void initLessons();
    void initUI();
    void readLessons();
    void saveLessons();
    void weekDayChangeTo(E_WeekDay day);    /* WD_NONE: only shows the day again */
    void procKeyPressed(INT32 key);
    void hideLineEdit();

    QString m_today[CT_LESSONS];            /* +212 the lessons of m_weekDay */
    ctSelCName *m_pSelCName;                /* +244 */
    ctEditor *m_pEditor;                    /* +248 */
    QString m_table[CT_DAYS][CT_LESSONS];   /* +252 */
    int m_weekDay;                          /* +476 */
    UINT32 m_lesson;                        /* +480 */
    QString m_copy;                         /* +484 */
    int m_changed;                          /* +488 */
    QPixmap m_background;                   /* +492 */
    QPixmap m_course;                       /* +508 */
    QPixmap m_courseOn;                     /* +524 */
    QPixmap m_week;                         /* +540 */
    QPixmap m_weekOn;                       /* +556 */
};

#endif
