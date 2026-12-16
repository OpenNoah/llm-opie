/* NK2SearchFileDialog — dependency-class skeleton (round 8h).
 *
 * The vendor compiles a FULL class into VLE (Q_OBJECT — metaObj
 * @0x7653d0, vtable @0x63da98 (468 B), tr @0x5b0820, initMetaObject
 * @0x5b087c, className, metaObject). sizeof = 208 — toProcSearchPkg's
 * new(208) @0x4ce514. Vendor method map (bodies PENDING — the full
 * class is its own round):
 *
 *   C1(QWidget*, char const*) @0x450170 (1548 B): QDialog(parent,
 *       name, TRUE, 0x10) via the [0x644EC0] stub
 *       (_ZN7QDialogC2EP7QWidgetPKcbj — a3 = 1 modal, [sp+16] = 16
 *       WFlags) + the full search UI construction.
 *   start(QStringList const&, QString const&) @0x44f96c (504 B):
 *       kicks off the search — toProcSearchPkg passes the path list
 *       {"/mnt/mmc", "/mnt/UsrDisk"} + gs_PackageExt (".dtb").
 *   run() @0x44f6bc (688 B) — the search loop.
 *   getShortPathInfo(QString const&) @0x44e368 (1988 B).
 *   stop() @0x44db90 (132 B).
 *   timerEvent(QTimerEvent*) @0x44dd30 (192 B) — protected.
 *   oneFileHaveFound(QString const&) @0x5b0584 (36 B) — the SIGNAL
 *       body (meta-emit); toProcSearchPkg connects it to
 *       VLPkgBrowser::addOnePackage — every found ".dtb" file becomes
 *       a package (the search-mode populate path).
 *   D1 @0x451078 (1432 B) / D0 @0x451dbc (244 B) + non-virtual thunk
 *       @0x451bb0 (36 B) — the MI pattern seen on NK2MessageBox
 *       (conforming single inheritance here, documented not
 *       reproduced).
 */

#ifndef NK2SEARCHFILEDIALOG_H
#define NK2SEARCHFILEDIALOG_H

#include <qdialog.h>
#include <qstringlist.h>

class NK2SearchFileDialog : public QDialog
{
    Q_OBJECT
public:
    NK2SearchFileDialog(QWidget* parent, const char* name = 0);
        /* vendor @0x450170 — QDialog base verified; UI build pending */
    ~NK2SearchFileDialog();
        /* vendor D1 @0x451078 (1432 B) / D0 @0x451dbc (244 B) — pending */

    void start(const QStringList& paths, const QString& ext);
        /* vendor @0x44f96c (504 B) — [skeleton stub] */

public slots:
    void run();
        /* vendor @0x44f6bc (688 B) — [skeleton stub] — A SLOT: the
         * showEvent's singleShot(10, this, SLOT(run())) resolves it
         * through the meta-object ('1run()' @0x5ccdb0) */
    void stop();
        /* vendor @0x44db90 (132 B) — round 8aq IMPLEMENTED */
    void updateInfo();
        /* vendor @0x44dc5c (212 B) — round 8aq IMPLEMENTED */

protected:
    void timerEvent(QTimerEvent*);
        /* vendor @0x44dd30 (192 B) — round 8aq IMPLEMENTED */
    void showEvent(QShowEvent*);
        /* vendor @0x44db10 (100 B) — round 8aq IMPLEMENTED */
    void closeEvent(QCloseEvent*);
        /* vendor @0x44db74 (28 B) — the pure QDialog::closeEvent
         * tail (probe: [0x647794] = QDialog::closeEvent) */
    void keyPressEvent(QKeyEvent*);
        /* vendor @0x44dc14 (72 B) — round 8aq IMPLEMENTED */

signals:
    void oneFileHaveFound(const QString&);
        /* vendor signal @0x5b0584 — the found-file emitter */

private:
    /* the vendor fields (round 8aq decode): */
    class QLabel*   m_label172;   /* +172 — the info QLabel (initUI's
                                   * new(228) @0x44e0a8; the setAlignment
                                   * vslot 21 + setFixedWidth(185)) */
    class QVBoxLayout* m_layout176; /* +176 — the QVBoxLayout(this,10,8)
                                   * holder (new(88) @0x44e114) */
    QString         m_info180;    /* +180 — the info text (updateInfo's
                                   * source) */
    QString         m_shown184;   /* +184 — the last-shown text (the
                                   * sync target) */
    int             m_timer196;   /* +196 — timer id #1 (→ updateInfo) */
    int             m_timer200;   /* +200 — timer id #2 (→ the state/
                                   * killTimers/accept path) */
    int             m_state204;   /* +204 — the search state (0/1/2/3 —
                                   * the stop()/timerEvent machine) */
};

#endif /* NK2SEARCHFILEDIALOG_H */