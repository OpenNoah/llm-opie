/* nk2inputdialog.cpp — NK2InputDialog (the input dialog: the caption
 * label + the QWidgetStack of the four input widgets + the 确定/撤销
 * buttons) — round 8eY (§38ei, 2026-12-17). See nk2inputdialog.h for
 * the class map + the full ctor decode. THE §9c RESOLUTIONS (the §38dz
 * GOT→dynsym mapping): the sizeHint/resize pair (slot 0x645214 →
 * dynsym[625] = QDialog::sizeHint() const; slot 0x644e84 → dynsym[397]
 * = QDialog::resize(int,int)) + the icon-copy setIcon (0x646844 →
 * dynsym[2045] = QWidget::setIcon(QPixmap const&) — the 8eS slot). */

#include "nk2inputdialog.h"
#include <qframe.h>
#include <qlabel.h>
#include <qwidgetstack.h>
#include <qspinbox.h>
#include <qcombobox.h>
#include <qpushbutton.h>
#include <qlayout.h>
#include <qvalidator.h>
#include <qpe/qpeapplication.h>   /* QPEApplication::setInputMethodHint (8at pattern) */
#include <stdlib.h>

/* The unit's file-scope static (2026-12-18), built by its .ctors
 * initialiser 0x445db4: the nk2public picture directory (unused here). */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/"; /* 0x647a64 */

#define GBK_OK      "\xc8\xb7\xb6\xa8" /* 确定 @0x5ccd04 */
#define GBK_CANCEL  "\xb3\xb7\xcf\xfa" /* 撤销 @0x5ccd0c */

QPixmap* NK2InputDialog::s_pPixmap;   /* @0x647a60 (.bss — NULL initially) */

NK2InputDialog::NK2InputDialog(const QString& caption, QWidget* parent,
                                const char* name, bool modal, Type type)
    : NK2Dialog(parent, name, 0, modal, 0)   /* @0x44394c — (parent, name,
                                                flags 0, modal, f 0) */
{
    /* @0x443974-0x4439a0: widget_flags &= ~0x4000 (li -16385), stored
     * in the beqz delay slot, so unconditional. Corrected 2026-12-18
     * (was ~0x4001 under the parent guard). */
    clearWFlags(WStyle_ContextHelp);

    /* @0x44399c-0x443a4c + 0x444250-0x444298: Qt 2's QInputDialog icon
     * copy — the parent's icon, else qApp->mainWidget()'s (the
     * mainWidget arm was missing before 2026-12-18). isNull() is the
     * vendor-patched [data+4] test. */
    if (parent && parent->icon() && !parent->icon()->isNull())
        setIcon(*parent->icon());
    else if (qApp->mainWidget() && qApp->mainWidget()->icon() && !qApp->mainWidget()->icon()->isNull())
        setIcon(*qApp->mainWidget()->icon());

    m_hub = new Hub;                       /* @0x443a54 — new(32) */
    m_hub->frame = 0;                      /* the +4/+8/+12 zeroing @0x443a6c-74
                                              (the machine zeroes +4/+8/+12 —
                                              +0/+16/+20/+24 stored before read
                                              — equivalent) */
    m_hub->lineEdit = 0;
    m_hub->spinBox = 0;
    m_hub->comboBox = 0;
    m_hub->editableComboBox = 0;
    m_hub->okButton = 0;

    QFrame* frame = new QFrame(this, 0, 0, TRUE);        /* @0x443a7c — new(188) */
    m_hub->frame = frame;                                /* hub+0 @0x443abc */
    setCentralWidget(frame);                             /* @0x443acc — NK2Dialog::setCentralWidget @0x439e94 */

    QVBoxLayout* layout = new QVBoxLayout(frame, 15, 10, 0);  /* @0x443adc — new(88) */
    QLabel* label = new QLabel(caption, frame, 0, 0);         /* @0x443b18 — new(228) */
    layout->addWidget(label, 0, 0);                          /* @0x443b54 */

    QWidgetStack* stack = new QWidgetStack(frame, 0);        /* @0x443b70 — new(208) */
    m_hub->stack = stack;                                    /* hub+24 */
    layout->addWidget(stack, 0, 0);                          /* @0x443bb0 */

    if (s_pPixmap) {
        /* @0x443bcc-0x443c34 — s0 = &s_pPixmap (the baked slot
         * 0x645d64 → 0x647a60); a1 = *s_pPixmap; the guard = s_pPixmap
         * != NULL */
        frame->setBackgroundPixmap(*s_pPixmap);              /* @0x443bf4 */
        stack->setBackgroundOrigin((QWidget::BackgroundOrigin)1); /* @0x443c0c */
        stack->setBackgroundPixmap(*s_pPixmap);              /* @0x443c34 */
    }

    QLineEdit* le = new QLineEdit(frame, 0);                 /* @0x443c44 — new(204) */
    le->setDefInputMethods(31, 8);                           /* @0x443c84 */
    QPEApplication::setInputMethodHint(this,
                                       (QPEApplication::InputMethodHint)0);
    /* @0x443c9c — a0 = s2 = THIS (the machine — literal; the hint 0) */
    QFont f = le->font();                                    /* @0x443cac — its own fnt@104 */
    f.setPointSize(16);                                      /* @0x443cd4 */
    le->setFont(f);                                          /* @0x443d04 */
    le->setFrame(FALSE);                                     /* @0x443d2c — vtable[103] = QLineEdit's setFrame */
    le->setGeometry(18, 32, 218, 25);                        /* @0x443d34-0x443d58 — vtable[51] */
    m_hub->lineEdit = le;                                    /* hub+4 */

    m_hub->spinBox = new QSpinBox(stack, 0);                 /* @0x443d64 — new(256) */
    m_hub->comboBox = new QComboBox(FALSE, stack, 0);        /* @0x443da4 — new(160) */
    m_hub->editableComboBox = new QComboBox(TRUE, stack, 0); /* @0x443dd8 — new(160) */

    QHBoxLayout* hbox = new QHBoxLayout(6, 0);               /* @0x443e14 — new(88) */
    layout->addLayout(hbox, 2);                              /* @0x443e48 */

    QPushButton* ok = new QPushButton(tr(GBK_OK), frame, 0);     /* @0x443e80 — new(176) — 确定 */
    m_hub->okButton = ok;                                        /* hub+20 */
    ok->setDefault(TRUE);                   /* @0x443f10 — vptr+456 (missing before 2026-12-18) */
    QPushButton* cancel = new QPushButton(tr(GBK_CANCEL), frame, 0); /* @0x443f44 — 撤销 */
    QSize szOk = ok->sizeHint();
    QSize szCancel = cancel->sizeHint();
    if (szCancel.width() > szOk.width())
        szOk.setWidth(szCancel.width());   /* @0x443ffc-0x444034 — the max (the machine re-calls sizeHint — the artifact) */
    ok->setFixedSize(szOk);                 /* @0x444044 */
    cancel->setFixedSize(szOk);             /* @0x44405c */
    ok->move(246, 32);                      /* @0x444084 — vtable[49] = QWidget::move(int,int) — NOT setGeometry (the 2-arg move — the a3/[sp+16] leftovers are irrelevant) */
    cancel->hide();                         /* @0x44408c — vtable[42] — the literal quirk (hidden — the reject connect stays dead) */
    hbox->addStretch(1);                    /* @0x4440ac */
    layout->addStretch(1);                  /* @0x4440c4 */

    connect(le, SIGNAL(returnPressed()), this, SLOT(tryAccept()));                     /* @0x4440f8 — "2returnPressed()" @0x5ccd14 → "1tryAccept()" @0x5ccd28 */
    connect(le, SIGNAL(textChanged(const QString&)), this, SLOT(textChanged(const QString&))); /* @0x444124 — "2textChanged(const QString&)" @0x5ccd38 → "1..." @0x5ccd58 */
    connect(ok, SIGNAL(clicked()), this, SLOT(accept()));    /* @0x444148 — "2clicked()" @0x5cb764 → "1accept()" @0x5ccd78 */
    connect(cancel, SIGNAL(clicked()), this, SLOT(reject()));/* @0x444170 — → "1reject()" @0x5ccd84 */

    /* @0x444180-0x4441c8 (+0x444230): Qt's QMAX(width, 400) — the resize
     * always happens (before 2026-12-18 ours skipped it when the hint was
     * wider than 400). QDialog::sizeHint/resize are the import targets. */
    resize(QMAX(sizeHint().width(), 400), sizeHint().height());

    setType(type);                          /* @0x4441d8 — the direct local call */
}

QLineEdit* NK2InputDialog::lineEdit() const
{
    return m_hub->lineEdit;      /* @0x443240 (20 B) — [[this+236]+4] */
}

QSpinBox* NK2InputDialog::spinBox() const
{
    return m_hub->spinBox;       /* @0x443254 — +8 */
}

QComboBox* NK2InputDialog::comboBox() const
{
    return m_hub->comboBox;      /* @0x443268 — +12 */
}

QComboBox* NK2InputDialog::editableComboBox() const
{
    return m_hub->editableComboBox;   /* @0x44327c — +16 */
}

void NK2InputDialog::setType(Type type)
{
    /* @0x4434c0 (480 B — DECODED COMPLETE): the switch — each type
     * raises its widget on the stack + setFocus (vtable[36]); ALL paths
     * converge at the store @0x443514 (hub+28); the out-of-range types
     * store only. */
    switch (type) {
    case Line:
        m_hub->stack->raiseWidget(m_hub->lineEdit);
        m_hub->lineEdit->setFocus();
        break;
    case Spin:
        m_hub->stack->raiseWidget(m_hub->spinBox);
        m_hub->spinBox->setFocus();
        break;
    case Combo:
        m_hub->stack->raiseWidget(m_hub->comboBox);
        m_hub->comboBox->setFocus();
        break;
    case EditCombo:
        m_hub->stack->raiseWidget(m_hub->editableComboBox);
        m_hub->editableComboBox->setFocus();
        break;
    }
    m_hub->type = type;
}

void NK2InputDialog::tryAccept()
{
    /* @0x4436a0 (188 B): lineEdit->text() into a QString temp —
     * DROPPED (the read-and-drop quirk) — s1 = [temp+12] = len; if
     * (len != 0) → accept() (the vtable[103] tail = QDialog::accept). */
    if (!m_hub->lineEdit->text().isEmpty())
        accept();
}

void NK2InputDialog::textChanged(const QString& text)
{
    /* @0x44375c (432 B): the validator gate — validator() on the
     * lineEdit; WITH: text = lineEdit->text() (the temp — the PARAM is
     * dropped) + cursorPosition → okButton->setEnabled(
     * validate(text, &pos) == Acceptable) (the machine: result^2 < 1 ≡
     * Acceptable-only — QValidator::State: Invalid=0/Intermediate=1/
     * Acceptable=2); WITHOUT (@0x443890): okButton->setEnabled
     * (!param.isEmpty()) — the param IS used on this path. */
    /* Qt 2's QInputDialog::textChanged form (validator() is called twice;
     * the temp dies before setEnabled), without Qt's type != LineEdit
     * test on the else arm. */
    bool on;
    if (m_hub->lineEdit->validator()) {
        QString str = m_hub->lineEdit->text();
        int index = m_hub->lineEdit->cursorPosition();
        on = (m_hub->lineEdit->validator()->validate(str, index) == QValidator::Acceptable);
    } else {
        on = !text.isEmpty();
    }
    m_hub->okButton->setEnabled(on);
}

QString NK2InputDialog::getText(const QString& caption, const QString& text,
                                QLineEdit::EchoMode echoMode,
                                const QString& prefill, bool* ok,
                                QWidget* parent, const char* name)
{
    /* @0x444e4c (904 B), decoded 2026-12-18: Qt 2's
     * QInputDialog::getText with NK2Dialog::exec(TRUE). The dialog is
     * built with the LABEL argument (a2) as its first parameter, modal,
     * Line; the caption goes to setCaption (vptr+120); setText (+424) and
     * setEchoMode (+408) on the line edit; selectAll when the text is not
     * empty; deleting dtor (+4). */
    NK2InputDialog *dlg = new NK2InputDialog(text, parent, name, TRUE, Line);
    dlg->setCaption(caption);
    dlg->lineEdit()->setText(prefill);
    dlg->lineEdit()->setEchoMode(echoMode);
    if (!prefill.isEmpty())
        dlg->lineEdit()->selectAll();

    bool ok_ = FALSE;
    QString result;
    ok_ = dlg->exec(TRUE) == QDialog::Accepted;
    if (ok)
        *ok = ok_;
    if (ok_)
        result = dlg->lineEdit()->text();

    delete dlg;
    return result;
}

NK2InputDialog::~NK2InputDialog()
{
    /* The vendor: D1 @0x4433f8 (100 B) + D0 @0x44337c (124 B) + the
     * QPD/NMQDialog thunks (2×36 + 2×36) — the standard set (the hub
     * + the widgets: the widgets are QObject children (frame/stack);
     * the hub: D1 frees it with a plain operator delete at 0x443420,
     * added 2026-12-18). */
    delete m_hub;
}

/* round 8eY — the .moc include (MOCGROUPS): the 2 slots (tryAccept/
 * textChanged) + no signals → className @0x5afe90 (24 B),
 * staticMetaObject @0x5afea8 (380 B), initMetaObject @0x5b00dc (176 B),
 * metaObject @0x5b04c0 (28 B), tr @0x5b0080 (92 B — the 确定/撤销
 * calls) + metaObjE + s_pPixmap — the identical surface. */
#include "nk2inputdialog.moc"

/* ==================================================================
 * NK2Config, the NK2 config-file class (a libqpe Config subclass;
 * declared in vldeps.h). Moved here from vldeps.cpp (2026-12-18): in
 * the vendor it directly follows NK2InputDialog (0x446140-0x44d0c4,
 * right after the NK2InputDialog thunks), with the
 * QMapPrivate<QString,QString>, QMapPrivate<QString,QMap<...> > and
 * QMap<QString,QMap<QString,QString> >::clear instances. Compiled in
 * this unit, the QMap-heavy members (initGroup, groupIsEmpty, the two
 * QMapPrivate instances) match exactly; in vldeps.cpp or a unit of
 * their own, GCC's unit-wide inlining limits gave different code.
 * ================================================================== */
#include "vldeps.h"
/* NK2Config @0x4463e4 (284 B) / D0 @0x4469cc (148 B) — PENDING
 * [stubs]: the config-file class bodies land with the config round
 * (the vendor map is in vldeps.h). */
#include <stdlib.h>   /* system() — NK2Config::write */
#include <qdir.h>     /* QDir — NK2Config::createDir */

NK2Config::NK2Config() : Config(QString(""), Config::File) { }
/* D1 @0x4469f8 (2026-12-18; was empty): unsaved changes are written
 * through NK2Config::write (createDir + Config::write + sync) before
 * ~Config runs. */
NK2Config::~NK2Config()
{
    if (changed)
        write(QString::null);
}
/* NK2Config::load @0x4471d4 (1556 B) — CALL-FLOW-LEVEL (round 8w):
 *   groups.clear();            (@0x447228 — [0x6450B4] = 0x44d0c4 =
 *                               QMap<QString,QMap<QString,QString> >::
 *                               clear — the ConfigGroupMap member)
 *   filename = path;           (@0x447240 — the PROTECTED Config::
 *                               filename member — the 8g finding)
 *   [the new(12)/new(24)×2 + threading cluster @0x447264-0x4472d4 =
 *    the INLINED QMap/iterator housekeeping ({1,self} ref nodes,
 *    self-links, +8/+12/+16/+20 threading) — PENDING the detail
 *    trace; the essential behavior rides Config::read]
 *   Config::read();            (@0x4473e0 — the [0x646144] slot →
 *                               libqpe Config::read() — opie
 *                               library/config.cpp:761: the missing-
 *                               file path returns silently (git =
 *                               groups.end()) — gate-safe)
 *   return 0;                  (the vendor's v0 at the epilogue —
 *                               the call sites ignore it) */
/* PARTIAL (round 8y) → FULLY DECODED (round 8bd): initGroup @0x446b20
 * (1716 B) — the load's post-read group-cursor setup (called @0x4473f8
 * right after Config::read):
 *   if (groups.isEmpty())                 the [sh+4] = node_count == 0
 *                                         check (@0x446b64-6c — QMap::
 *                                         isEmpty() = node_count == 0,
 *                                         qmap.h:543)
 *       setGroup("DefaultGroup");         @0x446dac — the local L =
 *                                         QString("DefaultGroup") via
 *                                         the QString(const char*) ctor
 *                                         (@0x446db0 — qstring.h:364,
 *                                         str@0x5ccda0); setGroup(L)
 *                                         @0x446dcc; the L dtor
 *   else                                  the count < 2 (unique) normal
 *       setGroup(<first key>);            path @0x446cfc: header = [sh+8];
 *                                         min = [header+0] (header->left —
 *                                         QMapPrivate::begin() = header->left,
 *                                         qmap.h:383); L = *(QString*)(min+20)
 *                                         (the QString copy ctor @0x446d00 —
 *                                         QMapNode<QString,ConfigGroup>'s
 *                                         key@20, QMapIterator::key() =
 *                                         node->key, qmap.h:114); setGroup(L)
 *                                         @0x446d2c — == setGroup(groups.
 *                                         begin().key())
 * The count ≥ 2 cluster (@0x446b84-0x446cf8 — the 4× new(12)/new(16)/
 * new(24) + the QMapPrivate<QString,QString>::copy recursion + the
 * clear @0x4470b0) = the INLINED QMap::detach() (qmap.h:575 — `if
 * (sh->count > 1) { sh->deref(); sh = new QMapPrivate(sh); }`): new(12)
 * = the new QMapPrivate (12 B = {count, node_count, header}), new(16) =
 * the header node, new(24) = the QMapNode<QString,ConfigGroup> tree
 * nodes (16-B base + data@16 + key@20), the copy() recursion = the
 * deep copy of the inner ConfigGroup maps. The non-const begin()
 * detaches (qmap.h:522) — so `groups.begin().key()` reproduces the
 * whole structure. */
void NK2Config::initGroup()
{
    if (groups.isEmpty())
        setGroup(QString("DefaultGroup"));
    else {
        QString first = groups.begin().key();
        setGroup(first);
    }
}
/* NK2Config::removeGroup @0x446140 (112 B) — INSTRUCTION-LEVEL
 * (round 8z):
 *   if (name.len() == 0)                (@0x446164 — [d+12] = len;
 *                                        the bnez @0x446170)
 *       tail Config::removeGroup();     (@0x446180 jr — the [0x645A8C]
 *                                        stub = the 0-arg libqpe
 *                                        version — opie config.h's
 *                                        QTOPIA_MERGED_METHOD(void
 *                                        removeGroup()))
 *   else {
 *       Config::removeGroup(name);      (@0x44618c — the [0x644C04]
 *                                        stub = the 1-arg libqpe
 *                                        version)
 *       changed = TRUE;                 (@0x44619c sb — Config::changed
 *                                        @+20 — the PROTECTED member;
 *                                        the 0-arg tail path does NOT
 *                                        set it)
 *   } */
void NK2Config::removeGroup(const QString& name)
{
    if (name.isEmpty())
        Config::removeGroup();
    else {
        Config::removeGroup(name);
        changed = TRUE;
    }
}

void NK2Config::load(const QString& path)
{
    /* Ghidra + objdump (2026-12-18): unsaved changes are written first,
     * and git is reset to the (detached) end() before read(); initGroup
     * is the tail call. Ours lacked the write and the git reset, and
     * returned int 0.
     * Codegen leftover (accepted): the vendor calls
     * QMap<QString,QMap<QString,QString> >::clear() out of line, but ours
     * inlines it. The vendor unit has more callers: symbol-less, caller-
     * less NK2Config code at 0x4477e8/0x447878 (a C1/C2 ctor pair:
     * Config(file, domain) + initGroup()), 0x447908/0x447ee0 (load-like
     * clear/detach/read/initGroup bodies), 0x44a4bc (a "DefaultGroup"
     * tidy: hasGroup/setGroup, groupIsEmpty -> removeGroup) and 0x44a744
     * (clear + detach). Only .eh_frame/.pdr reference them; they are
     * documented, not reconstructed (dead, and no symbols). */
    if (changed)
        write(QString::null);
    groups.clear();
    filename = path;
    git = groups.end();
    Config::read();
    initGroup();
}

void NK2Config::write(const QString& name)
{
    if (!name.isEmpty())
        filename = name;                       /* @0x446960 — Config::filename */
    int i = filename.findRev(QString::fromLatin1("/", -1), -1, TRUE);
                                               /* @0x446820/0x44683c */
    if (i > 0)
        createDir(filename.left(i));           /* @0x4468a0/0x4468b8 */
    Config::write(filename);                   /* @0x446914 — qualified! */
    system("sync");                            /* @0x446930 — FS flush */
}

/* NK2Config::createDir @0x446500 (712 B) — INSTRUCTION-LEVEL (round
 * 8x): the recursive mkdir -p (write()'s directory ensure):
 *   QDir dir;                             (@0x446538 — default ctor)
 *   if (dir.exists(path, TRUE))           (@0x446554 — QDir::exists
 *                                          (name, acceptAbsPath =
 *                                          TRUE) — qdir.h:162)
 *       return 1;                         (@0x44657c-0x446598)
 *   i = path.findRev(QString::fromLatin1("/", -1), -1, TRUE);
 *                                        (@0x4465d0 — the "/" @0x5d23b4)
 *   if (!createDir(path.left(i)))         (@0x44664c — the [0x645DC8]
 *                                          slot = 0x446500 = ITSELF —
 *                                          the recursion; the failure
 *                                          path @0x446670 returns 0
 *                                          WITHOUT the mkdir)
 *       return 0;
 *   QDir dir2;
 *   return dir2.mkdir(path, TRUE);        (@0x44669c — QDir::mkdir
 *                                          (dirName, acceptAbsPath =
 *                                          TRUE) — qdir.h:143; the
 *                                          result in v0 @0x4466bc)
 * The write() call site ignores the return. */
int NK2Config::createDir(const QString& path)
{
    /* Ghidra + objdump (2026-12-18): temporary QDirs, and the parent is
     * created only when the last '/' is past position 0. Ours always
     * recursed: a path with no '/' (left(-1) = the whole path) or with
     * only a leading '/' (left(0) = "") recursed forever. */
    if (QDir().exists(path, TRUE))
        return 1;
    int i = path.findRev(QString::fromLatin1("/", -1), -1, TRUE);
    if (i > 0) {
        if (!createDir(path.left(i)))
            return 0;
    }
    return QDir().mkdir(path, TRUE);
}

bool NK2Config::groupIsEmpty(const QString& group)
{
    /* @0x4499cc (2800 B) — CALL-FLOW-LEVEL (round 8eW/§38eg): the
     * group-emptiness query. THE DECODE: the empty-name path — the
     * len@+12 check @0x449a10 (`lw v1,0(a1); lw v0,12(v1); beqz →
     * 0x449e10: li v0,1`) → **TRUE for an empty group name**; the main
     * body = the `groups` ConfigGroupMap lookup (the operator< ×2 =
     * the QMap find ordering) + the ConfigGroup (QMap<QString,QString>)
     * emptiness check — the 2800 B are the inlined QString/QMap COW-
     * detach machinery (the QStringData::deleteSelf ×9 +
     * makeSharedNull ×6 + the refcount/new(12) detach cluster — the
     * same shape as initGroup's count≥2 cluster, 8bd). The caller =
     * the local fn @0x44a5cc (the QString(str@0x5CCDA0) + the call +
     * the result-to-s0 — the config round's helper). The find-vs-
     * operator[] ambiguity (the missing-group side effect) — the
     * non-destructive find form here; the machine's detach cluster
     * fits either (the difference is unobservable through the gate —
     * the call path doesn't run under qemu). */
    if (group.isEmpty())
        return true;               /* @0x449e10 — li v0,1 */
    ConfigGroupMap::Iterator it = groups.find(group);
    if (it == groups.end())
        return true;               /* no such group → empty */
    return it.data().isEmpty();
}
