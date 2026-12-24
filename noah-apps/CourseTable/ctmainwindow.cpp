/*
 * ctmainwindow.cpp: CTMainWindow (see ctmainwindow.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include <qpe/noahrootfs.h>      // NOAH_PATH_C: host builds
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <qdir.h>
#include <qapplication.h>   /* not needed; the vendor's list of includes is not known, but this one
                                gives the same code */
#include <qpainter.h>
#include <qregexp.h>
#include <qdatetime.h>
#include "ctpublic.h"
#include "cteditor.h"
#include "ctselcname.h"
#include "nk2messagebox.h"
#include "ctmainwindow.h"

/* The file with the lessons, for each language its own. */
#define LESSON_FILE "kcb_#local#.bin"

CTMainWindow::CTMainWindow(QWidget *parent, const char *name, bool modal, WFlags f)
    : NMQDialog(parent, name, modal, f, TRUE)
{
    NOAH_VIEW_SCALED(this)
    clearWFlags(WStyle_Minimize);
    initLessons();
    initUI();
    m_changed = 0;
}

CTMainWindow::~CTMainWindow()
{
    if (m_pSelCName) {
        delete m_pSelCName;
        m_pSelCName = 0;
    }
    if (m_pEditor) {
        delete m_pEditor;
        m_pEditor = 0;
    }
}

void CTMainWindow::initUI()
{
    setCaption(tr("Curriculum Schedule Setup"));
    SetCustomButtons(3);
    m_background = ctLoadPixmap("background.png");
    setBackgroundPixmap(m_background);
    m_course = ctLoadPixmap("course01.png");
    m_courseOn = ctLoadPixmap("course02.png");
    m_week = ctLoadPixmap("week01.png");
    m_weekOn = ctLoadPixmap("week02.png");
    for (int i = 0; i < CT_LESSONS; i++)
        m_today[i] = m_table[m_weekDay][i];

    m_pSelCName = new ctSelCName(this);
    m_pSelCName->hide();
    connect(m_pSelCName, SIGNAL(ctSelCNameRet(const QString &)), this, SLOT(hideCourseList(const QString &)));
    m_pEditor = new ctEditor("", this);
    m_pEditor->setFixedSize(202, 115);
    m_pEditor->move(60, 10);
    hideLineEdit();
    connect(m_pEditor, SIGNAL(editOK(const QString &)), this, SLOT(procLineEditReturn(const QString &)));
    weekDayChangeTo(WD_NONE);
}

void CTMainWindow::initLessons()
{
    for (int day = 0; day < CT_DAYS; day++)
        for (int i = 0; i < CT_LESSONS; i++)
            m_table[day][i] = tr(s_noCourse.latin1());
    readLessons();
    m_weekDay = QDate::currentDate().dayOfWeek() - 1;
    m_lesson = 0;
}

/* The first line is a comment, then a line for each day, the names separated by tabs. */
void CTMainWindow::readLessons()
{
    QString name(LESSON_FILE);
    name.replace(QRegExp("#local#"), QTextCodec::locale());
    char path[256];
    strcpy(path, s_settingsPath.latin1());
    strcat(path, name.ascii());
    FILE *fp = fopen(NOAH_PATH_C(path), "rb");
    if (!fp)
        return;
    fseek(fp, 0, SEEK_END);
    int len = ftell(fp);
    QString all = "";
    if (len > 0) {
        char *buf = new char[len + 1];
        if (buf) {
            fseek(fp, 0, SEEK_SET);
            fread(buf, len, 1, fp);
            buf[len] = 0;
            all = QString::fromUtf8(buf);
            delete[] buf;
        }
    }
    fclose(fp);
    if (all != "") {
        int pos = all.find("\n");
        QString line = "";
        QString course = "";
        for (int day = 0; day < CT_DAYS; day++) {
            int next = all.find("\n", pos + 1);
            line = all.mid(pos, next - pos) + "\t";
            int start = 0;
            for (int i = 0; i < CT_LESSONS; i++) {
                int end = line.find("\t", start + 1);
                if (end < 0)
                    break;
                course = line.mid(start, end - start).stripWhiteSpace();
                if (course != "")
                    m_table[day][i] = course;
                start = end;
            }
            pos = next;
        }
    }
}

void CTMainWindow::saveLessons()
{
    for (int i = 0; i < CT_LESSONS; i++)
        m_table[m_weekDay][i] = m_today[i];
    QDir dir(s_settingsPath);
    if (!dir.exists())
        dir.mkdir(s_settingsPath);
    QString name(LESSON_FILE);
    name.replace(QRegExp("#local#"), QTextCodec::locale());
    char path[256];
    strcpy(path, s_settingsPath.latin1());
    strcat(path, name.ascii());
    FILE *fp = fopen(NOAH_PATH_C(path), "wb");
    if (!fp)
        return;
    QString all = s_fileHead.arg((UINT32)CT_DAYS).arg((UINT32)CT_LESSONS);
    for (int day = 0; day < CT_DAYS; day++) {
        for (UINT32 i = 0; i < CT_LESSONS; i++) {
            if (i > 0)
                all += QString("\t");
            all += m_table[day][i];
        }
        all += QString("\n");
    }
    int len = strlen(all.utf8());
    char *buf = new char[len + 1];
    if (buf) {
        strcpy(buf, all.utf8());
        buf[len] = 0;
        fwrite(buf, strlen(buf), 1, fp);
        delete[] buf;
    }
    fclose(fp);
    sync();
}

void CTMainWindow::closeEvent(QCloseEvent *e)
{
    if (!e)
        return;
    QDialog::closeEvent(e);
    if (m_changed)
        saveLessons();
    e->accept();
}

void CTMainWindow::hideLineEdit()
{
    m_pEditor->hide();
}

void CTMainWindow::setupLabelGetFocus(UINT32 lesson)
{
    if (lesson < CT_LESSONS && lesson != m_lesson) {
        m_lesson = lesson;
        repaint(202, 0, 120, 214, FALSE);
    }
}

void CTMainWindow::weekDayChangeTo(E_WeekDay day)
{
    int i;
    if (day != WD_NONE) {
        if (day == m_weekDay)
            return;
        for (i = 0; i < CT_LESSONS; i++)
            m_table[m_weekDay][i] = m_today[i];
        m_weekDay = day;
        repaint(0, 0, 100, 214, FALSE);
    }
    for (i = 0; i < CT_LESSONS; i++)
        m_today[i] = m_table[m_weekDay][i];
    setupLabelGetFocus(0);
    repaint(202, 0, 120, 214, FALSE);
}

void CTMainWindow::editCourse()
{
    m_pSelCName->setSelected(m_today[m_lesson]);
    m_pSelCName->show();
    m_pSelCName->setFocus();
}

void CTMainWindow::procKeyPressed(INT32 key)
{
    switch (key) {
    case Key_Escape:
        close();
        break;
    case Key_Enter:
        editCourse();
        break;
    case Key_Up:
        setupLabelGetFocus(m_lesson == 0 ? CT_LESSONS - 1 : m_lesson - 1);
        break;
    case Key_Down:
        setupLabelGetFocus(m_lesson + 1 >= CT_LESSONS ? 0 : m_lesson + 1);
        break;
    case Key_Prior:
        if (m_weekDay == WD_MONDAY)
            weekDayChangeTo(WD_SUNDAY);
        else
            weekDayChangeTo((E_WeekDay)(m_weekDay - 1));
        break;
    case Key_Next:
        if (m_weekDay == WD_SUNDAY)
            weekDayChangeTo(WD_MONDAY);
        else
            weekDayChangeTo((E_WeekDay)(m_weekDay + 1));
        break;
    }
}

void CTMainWindow::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    if (e->key() != Key_Escape)
        QDialog::keyPressEvent(e);
    procKeyPressed(e->key());
}

void CTMainWindow::setupLabelKeyPressed(UINT32 lesson, QKeyEvent *e)
{
    if (lesson >= CT_LESSONS || !e)
        return;
    procKeyPressed(e->key());
}

void CTMainWindow::mousePressEvent(QMouseEvent *e)
{
    int i;
    if (!e)
        return;
    QDialog::mousePressEvent(e);
    for (i = 0; i < CT_DAYS; i++) {
        if (QRect(10, i * 30 + 5, 55, 24).contains(e->pos())) {
            weekDayChangeTo((E_WeekDay)i);
            break;
        }
    }
    for (i = 0; i < CT_LESSONS; i++) {
        if (QRect(202, i * 26 + 4, 96, 24).contains(e->pos())) {
            setupLabelGetFocus(i);
            editCourse();
            break;
        }
    }
}

void CTMainWindow::procLineEditReturn(const QString &course)
{
    if (course.length() != 0) {
        m_today[m_lesson] = course;
        m_changed = 1;
    }
    setupLabelGetFocus(m_lesson);
    repaint(202, 0, 120, 214, FALSE);
}

void CTMainWindow::hideCourseList(const QString &course)
{
    if (course.length() != 0) {
        if (course == tr(s_courses[CT_COURSES - 1].latin1())) {
            m_pEditor->setText(m_today[m_lesson]);
            m_pEditor->show();
            m_pEditor->setFocus();
            m_pEditor->selectAll();
        } else {
            m_today[m_lesson] = course;
            m_changed = 1;
        }
    }
    setupLabelGetFocus(m_lesson);
}

/* Unsigned in the vendor's code, too. */
#define DAY_Y(i)    ((UINT32)(i) * 30 + 5)
#define LESSON_Y(i) ((UINT32)(i) * 26 + 4)

void CTMainWindow::paintEvent(QPaintEvent *e)
{
    int i;
    if (!e)
        return;
    QWidget::paintEvent(e);
    QRect rect = e->rect();
    QPixmap pixmap(rect.size());
    pixmap.fill(this, rect.topLeft());
    QPainter p(&pixmap, this);
    p.translate(-rect.x(), -rect.y());
    p.setPen(white);
    for (i = 0; i < (UINT32)CT_DAYS; i++) {
        if (i == m_weekDay)
            p.drawPixmap(10, DAY_Y(i), m_weekOn);
        else
            p.drawPixmap(10, DAY_Y(i), m_week);
        p.drawText(10, DAY_Y(i), 55, 24, AlignCenter, QTextCodec::codecForName("gbk")->toUnicode(s_weekDays[i].latin1()));
    }
    p.setPen(black);
    p.drawText(90, 35, tr("上"));
    p.drawText(90, 85, tr("午"));
    p.drawText(90, 145, tr("下"));
    p.drawText(90, 195, tr("午"));
    for (i = 0; i < (UINT32)CT_LESSONS; i++) {
        if (i == m_lesson)
            p.drawPixmap(202, LESSON_Y(i), m_courseOn);
        else
            p.drawPixmap(202, LESSON_Y(i), m_course);
        p.drawText(122, LESSON_Y(i), 76, 24, AlignCenter, QTextCodec::codecForName("gbk")->toUnicode(s_lessons[i].latin1()));
        p.drawText(202, LESSON_Y(i), 96, 24, AlignCenter, m_today[i]);
    }
    p.end();
    bitBlt(this, rect.x(), rect.y(), &pixmap);
}

QString CTMainWindow::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString s = "";
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        s = tr("清空");
        break;
    case WindowDecorationInterface::ExtraB:
        s = tr("粘贴");
        break;
    case WindowDecorationInterface::ExtraC:
        s = tr("复制");
        break;
    default:
        s = NMQDialog::GetButtonTip(b);
        break;
    }
    return s;
}
void CTMainWindow::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA: {
        m_today[m_lesson] = tr(s_noCourse.latin1());
        repaint(202, 0, 120, 214, FALSE);
        m_changed = 1;
        break;
    }
    case WindowDecorationInterface::ExtraB: {
        if ("" != m_copy) {
            m_today[m_lesson] = m_copy;
            repaint(202, 0, 120, 214, FALSE);
        }
        m_changed = 1;
        break;
    }
    case WindowDecorationInterface::ExtraC: {
        m_copy = m_today[m_lesson];
        QString text = tr("Course Name: %1\nBe Copied!").arg(m_copy);
        NK2MessageBox::setCloseTime(2000);
        NK2MessageBox::information(this, QString::null, text);
        break;
    }
    default:
        break;
    }
}
QString CTMainWindow::GetButtonImageSrc(WindowDecorationInterface::Button b, int state) const
{
    QString path = s_picPath;
    bool pressed = (state & 1) && (state & 2);
    QString name = "";
    if (b == WindowDecorationInterface::ExtraB)
        name = pressed ? "paste_over.png" : "paste_normal.png";
    else if (b == WindowDecorationInterface::ExtraC)
        name = pressed ? "copy_over.png" : "copy_normal.png";
    else if (b == WindowDecorationInterface::ExtraA)
        name = pressed ? "clear_over.png" : "clear_normal.png";
    else
        name = pressed ? "copy_over.png" : "copy_normal.png";
    path += name;
    return path;
}
