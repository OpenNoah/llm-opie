/* NK2SearchFileDialog — skeleton bodies (round 8h). The vendor map
 * (C1 @0x450170 1548 B / start @0x44f96c 504 / run @0x44f6bc 688 /
 * getShortPathInfo @0x44e368 1988 / stop @0x44db90 132 / timerEvent
 * @0x44dd30 192 / D1 @0x451078 1432 / D0 @0x451dbc 244) is in the
 * header; the bodies land with the class round. */

#include "nk2searchfiledialog.h"
#include "nk2searchfiledialog.moc"
#include <qtimer.h>       /* QTimer::singleShot — showEvent (round 8aq) */
#include <qapplication.h> /* QApplication::processEvents — updateInfo */
#include <qlabel.h>       /* QLabel — the +172 info label */
#include <qevent.h>       /* QShowEvent/QCloseEvent/QKeyEvent/QTimerEvent */
#include <stdio.h>        /* puts — the vendor debug print in stop() */
#include <qvaluelist.h>   /* QValueList<QString> — the +188 dir queue */

NK2SearchFileDialog::NK2SearchFileDialog(QWidget* parent, const char* name)
    : QDialog(parent, name, TRUE, 0x10)
{
    /* vendor C1 @0x450170: the QDialog(parent, name, TRUE, 0x10) base
     * via the [0x644EC0] stub (verified) + the 1548-B UI build
     * PENDING. */
}

NK2SearchFileDialog::~NK2SearchFileDialog()
{
}

void NK2SearchFileDialog::start(const QStringList& paths, const QString& ext)
{
    /* vendor @0x44f96c (504 B) — round 8ar: the QValueList<QString>
     * copy-assign to +188 (the ref++/old-release churn
     * @0x44f9a0-0x44fad4 — the delay-slot store @0x44faf0 = the
     * [paths] priv pointer → [this+188]); the QString::operator=
     * ext → +192 (@0x44fad8-0x44faec); then startTimer(60) → +196
     * (@0x44faf4-0x44fb08 — the li a1,60 delay slot) and
     * startTimer(100) → +200 (@0x44fb0c-0x44fb20 — the li a1,100).
     * The state is NOT set here — run() sets it (the singleShot
     * chain: showEvent → 10 ms → run). */
    m_list188 = paths;
    m_ext192 = ext;
    m_timer196 = startTimer(60);
    m_timer200 = startTimer(100);
}

void NK2SearchFileDialog::run()
{
    /* vendor @0x44f6bc (688 B) — round 8ar: state(+204) = 1
     * (RUNNING @0x44f700); the count read ONCE ([list+8] @0x44f704
     * — the QValueListPrivate numNodes); per element: searchDir
     * (&list[i]) — the DIRECT call @0x44f860 (the a1 = node+8 = the
     * QString element); the list access carries the vendor's
     * QValueList detach (the ref>=2 churn @0x44f724-0x44f824) and
     * the assert: qWarning("ASSERT: \"i <= nodes\" in
     * /home/1500/source/np1500_sdk/qt-2.3.10/include/qvaluelist.h
     * (284)") @0x44f8cc-0x44f8ec — THE VENDOR BUILD PATH LEAKS
     * (np1500_sdk!) — the assert WARNS and CONTINUES (b 0x44f83c).
     * After each element: if state == 3 (stop() fired during the
     * search) → break (0x44f88c); loop end OR break → state = 2
     * (DONE @0x44f894). The 100-ms timer then sees state 2 →
     * killTimers + accept. */
    m_state204 = 1;
    int count = m_list188.count();
    for (int i = 0; i < count; i++) {
        searchDir(m_list188[i]);
        if (m_state204 == 3)
            break;
    }
    m_state204 = 2;
}

void NK2SearchFileDialog::searchDir(const QString&)
{
    /* vendor @0x44eb2c (2960 B) — PENDING [skeleton stub]: the
     * per-directory search (the QDir churn + the oneFileHaveFound
     * emits + the getShortPathInfo calls — the next round). */
}

void NK2SearchFileDialog::getShortPathInfo(const QString&)
{
    /* vendor @0x44e368 (1988 B) — PENDING [skeleton stub]. */
}

/* ------------------------------------------------------------------ */
/* Round 8aq — the small-method batch (the field decode: +172 the
 * info QLabel, +176 the layout holder, +180/+184 the QString pair,
 * +196/+200 the timer ids, +204 the state — initUI @0x44ddf0 builds
 * the label: the new(228) QLabel @0x44e0a8, setAlignment vslot 21,
 * setFixedWidth(185) @0x44e108, the new(88) QVBoxLayout(this,10,8)
 * @0x44e130 → +176). PENDING: start/run/searchDir/getShortPathInfo/
 * initUI/C1/the dtors. */

void NK2SearchFileDialog::showEvent(QShowEvent* e)
{
    /* vendor @0x44db10 (100 B): QTimer::singleShot(10, this,
     * SLOT(run())) @0x44db30-0x44db4c — the search kicks off 10 ms
     * after the show ('1run()' @0x5ccdb0 — the meta-object resolves
     * it; run() is a slot); then the TAIL QWidget::showEvent via
     * [0x645db8] (probe: 0x2ba5cef8 = QWidget::showEvent). */
    QTimer::singleShot(10, this, SLOT(run()));
    QWidget::showEvent(e);
}

void NK2SearchFileDialog::closeEvent(QCloseEvent* e)
{
    /* vendor @0x44db74 (28 B): the PURE tail QDialog::closeEvent via
     * [0x647794] (probe: 0x2b9ad9f0 = QDialog::closeEvent). */
    QDialog::closeEvent(e);
}

void NK2SearchFileDialog::stop()
{
    /* vendor @0x44db90 (132 B): puts("void NK2SearchFileDialog::
     * stop(void)") @0x44dbb0-0x44dbc0 (the string @0x5ccdb8 — the
     * VENDOR DEBUG PRINT, quirk, literal); the state machine:
     * state(+204) == 1 → state = 3 (0x44dbe4-0x44dbe8) and return;
     * state == 3 (the != 1 fall-through) → return; state == 0 or 2
     * → the TAIL vtable[102] = QDialog::reject (0x44dbfc-0x44dc10 —
     * the QDialog slots: 100=done, 101=accept, 102=reject). */
    puts("void NK2SearchFileDialog::stop(void)");
    if (m_state204 == 1) {
        m_state204 = 3;
    } else if (m_state204 != 0 && m_state204 != 2) {
        return;
    } else {
        reject();
    }
}

void NK2SearchFileDialog::keyPressEvent(QKeyEvent* e)
{
    /* vendor @0x44dc14 (72 B): if (!e) return (the guard @0x44dc20 —
     * defensive, documented); the key field ([e+16] ushort @0x44dc2c);
     * key == 4096 = Key_Escape → the TAIL stop() (the direct
     * [gp-27528] symbol @0x44dc28); else the TAIL QDialog::
     * keyPressEvent (the stub @0x44dc34). */
    if (!e)
        return;
    if (e->key() == Qt::Key_Escape)
        stop();
    else
        QDialog::keyPressEvent(e);
}

void NK2SearchFileDialog::updateInfo()
{
    /* vendor @0x44dc5c (212 B): if ([+180] == [+184]) return (the
     * operator!= @0x44dc80 + the bnez @0x44dca8 — the equal path is
     * the plain epilogue, NO processEvents); [+184] = [+180] (the
     * operator= @0x44dcc8); the label@+172: vtable[113](label,
     * [+180]) — QLabel's vtable (524 B — slot 113 WITHIN range) —
     * **slot 113 = QLabel::setText** (libqte .rel.dyn: _ZTV6QLabel+8+
     * 452 → R_MIPS_REL32 QLabel::setText); then label->update()
     * @0x44dcf4-0x44dd00; then the TAIL QApplication::processEvents
     * @0x44dd10-0x44dd28 (the a0 = [saveRecentToFile-code-bytes] load
     * @0x44dd18 = a harmless artifact — processEvents takes no args;
     * the [0x645700] slot = saveRecentToFile's address). */
    if (m_info180 == m_shown184)
        return;
    m_shown184 = m_info180;
    m_label172->setText(m_info180);
    m_label172->update();
    qApp->processEvents();   /* the vendor tails the MEMBER
                              * processEvents with a junk this (the
                              * a0 = saveRecentToFile-code-bytes load
                              * @0x44dd18 — harmless: the member never
                              * derefs this) — qApp->processEvents()
                              * is the clean equivalent */
}

void NK2SearchFileDialog::timerEvent(QTimerEvent* e)
{
    /* vendor @0x44dd30 (192 B): if (!e) return (the guard @0x44dd4c);
     * the timerId ([e+12] @0x44dd54); timerId == [+196] → the TAIL
     * updateInfo (the direct symbol @0x44dd5c, 0x44ddd0); timerId ==
     * [+200] → 0x44dd94: if (state == 2) { killTimers() (the stub
     * @0x44dd9c — a0 = this rides harmlessly); the TAIL vtable[101]
     * = QDialog::accept (0x44ddb0-0x44ddc8) } else the TAIL
     * QObject::timerEvent; any other id → the TAIL QObject::timerEvent
     * via [0x6455f8] (probe: 0x2ba09a3c = QObject::timerEvent). */
    if (!e)
        return;
    if (e->timerId() == m_timer196) {
        updateInfo();
    } else if (e->timerId() == m_timer200) {
        if (m_state204 == 2) {
            killTimers();
            accept();
        } else {
            QObject::timerEvent(e);
        }
    } else {
        QObject::timerEvent(e);
    }
}