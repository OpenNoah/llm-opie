/* VLInstructor — reconstruction (round 7a, 2026-12-16).
 *
 * Class skeleton + ctor CALL-FLOW-LEVEL; the bodies land in rounds
 * 7b+ (full vendor map + C1 fragments in vlinstructor.h).
 */

#include "vlinstructor.h"

/* GBK literals (vendor .rodata): －－实验指导 @0x5cfdcc, 进入实验 @0x5cfe00 */
#define GBK_GUIDE_SUFFIX \
    "\xa3\xad\xa3\xad\xca\xb5\xd1\xe9\xd6\xb8\xb5\xbc"
#define GBK_ENTER_LAB "�\xf8\xc8\xeb\xca\xb5\xd1\xe9"
#include <qaccel.h>        /* QAccel — initUI's key accelerators */
#include <qpushbutton.h>   /* the 进入实验 button */

/* C1 @0x4e2468 (1960 B) — CALL-FLOW-LEVEL (round 7a; fragments in the
 * header):
 *   NK2Dialog(parent, name, 1, true, 0)   (@0x4e249c — the [0x647648]
 *                                         slot = NK2Dialog::C1 0x43b1ec)
 *   vtable stores (primary + secondary — the nk2 MI pattern; the
 *   conforming single inheritance stands in)
 *   m_path = path                        (@0x4e2528 operator=)
 *   m_xmlPath = path + ".xml"            (@0x4e2548-0x4e2580)
 *   the six "" members (@0x4e25f4-0x4e2654), the s2 structure's
 *   byte flag + [0x644d9c]-quirk QList clear (@0x4e2660-678), the
 *   bool/pkg storage sites: PENDING (7b trace)
 *   initUI()                             (@0x4e2690 — the [0x6462B8]
 *                                         slot = 0x4ddb54)
 *   QGList dtors ×2 + QString cleanup    (@0x4e27d4/0x4e2bdc) */
/* C1 @0x4e2468 (1960 B) — INSTRUCTION-LEVEL (round 8k; the 7a
 * fragments completed):
 *   NK2Dialog(parent, name, 1, true, 0)   (@0x4e24c8 — the [0x647648]
 *                                          slot; parent/name from the
 *                                          caller's [16]/[20] stack
 *                                          words — the vendor's 6-slot
 *                                          call layout vs the 5-param
 *                                          mangled form = the ODR/
 *                                          declaration drift documented
 *                                          in the header note; both
 *                                          call sites @0x4db888/
 *                                          @0x51fd68 and the callee
 *                                          agree on [16]/[20], a4
 *                                          ignored — self-consistent
 *                                          within one TU like ours)
 *   vtable stores ([this]/[this+36]/[this+168] = _ZTV+8/+452/+496 —
 *                   the nk2 MI pattern, compiler machinery)
 *   m_path = path                        (@0x4e2508 manual d-store +
 *                                          refcount++; the null guard
 *                                          @0x4e24f4 → makeSharedNull
 *                                          @0x4e2700 = the null-safe
 *                                          copy; the redundant
 *                                          operator= @0x4e2530)
 *   [tagRubric member ctor]              (@0x4e2510-0x4e2518 — the
 *                                          [0x644A28] slot = 0x4e4dcc)
 *   m_pkg = pkg; m_b = b;                (@0x4e253c/0x4e2540)
 *   xml = m_path + fromLatin1(".xml")    (@0x4e2548-0x4e2588 — the
 *                                          TEMPORARY, not a member)
 *   if (!parseRubric(xml, m_rubric)) {   (@0x4e25dc — the [0x6459B0]
 *                                          slot; v0 == 0 → the reset)
 *       str1..str5 = "";                 (@0x4e25f4-0x4e265c — the
 *                                          7a "six '' members" = FIVE,
 *                                          all tagRubric QStrings)
 *       items.del_item = 1;              (@0x4e266c sb — the QGList's
 *                                          QCollection byte @list+4)
 *       items.clear();                   (@0x4e2678 — QGList::clear —
 *                                          the a0 = list set by the
 *                                          0x4e25e0 delay slot)
 *   }
 *   initUI();                            (@0x4e2690 — the [0x6462B8]
 *                                          slot; BOTH paths reach it)
 *   cleanup: the xml temp release        (@0x4e2698) + the 7a
 *   "[0x644d9c] again + QGList dtors ×2" tail @0x4e27b4-0x4e27dc —
 *   the QGList vptr-reset/clear/dtor sequence on the rubric list
 *   (tagRubric internals — pending the tagRubric round; RAII covers
 *   our form). The exception pads @0x4e2738 (~NK2Dialog + 
 *   _Unwind_Resume) are compiler machinery. */
VLInstructor::VLInstructor(QString& path, bool b, VLPackage* pkg,
                           QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 1, true, 0)
{
    m_path = path;
    m_pkg = pkg;
    m_b = b;
    QString xml = m_path + QString::fromLatin1(".xml", -1);
    if (!parseRubric(xml, m_rubric)) {
        m_rubric.str1 = "";
        m_rubric.str2 = "";
        m_rubric.str3 = "";
        m_rubric.str4 = "";
        m_rubric.str5 = "";
        /* the vendor pokes the QGList's del_item byte (QGList+4 =
         * the QCollection protected member) directly @0x4e266c. */
        *(unsigned char*)((char*)&m_rubric.items + 4) = 1;
        m_rubric.items.clear();
    }
    initUI();
}

/* D1 @0x4e33b8 (2068 B) / D0 @0x4e3bcc (2048 B) — PENDING [skeleton]:
 * the member cleanup lists (the six QStrings, the s2 structure, the
 * tab widgets) come with 7b. */
VLInstructor::~VLInstructor()
{
}

/* PENDING [skeletons] — vendor addresses/sizes:
 *   initUI       @0x4ddb54 (2280 B)
 *   initTabBar   @0x4dcb80  (408 B)
 *   procEnterLab @0x4de43c (3540 B)
 *   procSelectTab @0x4e202c (328 B) */
/* initUI @0x4ddb54 (2280 B) — CALL-FLOW-LEVEL (round 8l; the
 * content-load tail PENDING the detail trace):
 *   setFixedSize(320, 214);                 (@0x4ddb8c)
 *   move(0, 0);                             (@0x4ddba4 — vtable[47]
 *                                            = QDialog::move via the
 *                                            _ZTV12VLInstructor reloc)
 *   if (m_rubric.str4 != QString(""))       (@0x4ddbc0 — operator!=
 *                                            (QString const&, char
 *                                            const*) — str4 = the
 *                                            +260 member = tagRubric
 *                                            +12, parseRubric-filled)
 *       setCaption(str4 + "－－实验指导");   (@0x4ddbe4-0x4ddc30 —
 *                                            the suffix @0x5cfdcc
 *                                            "－－实验指导"; the
 *                                            [vtable+120] = slot 30 =
 *                                            setCaption — the NK2MessageBox
 *                                            vtable note; the vendor
 *                                            calls it virtually)
 *   accel = new QAccel(this, (const char*)0);            (@0x4ddc9c — new(40) =
 *                                            sizeof(QAccel))
 *   m_tabBar = new NK2TabBar(TRUE, TRUE, this, 0);
 *                                           (@0x4ddcd4 — new(244) =
 *                                            sizeof(NK2TabBar); the
 *                                            [0x64550C] slot =
 *                                            0x459020 = NK2TabBar::C1
 *                                            — the (bool, bool,
 *                                            QWidget*, char const*)
 *                                            form verified)
 *   m_tabBar->setFixedSize(320, 30);        (@0x4ddd10)
 *   m_tabBar->move(0, 0);                   (@0x4ddd3c)
 *   connect(m_tabBar, SIGNAL(selected(int)),
 *           this, SLOT(procSelectTab(int)));
 *                                           (@0x4ddd60 — "2selected
 *                                            (int)" @0x5cfddc + "1
 *                                            procSelectTab(int)"
 *                                            @0x5cfdec)
 *   accel->insertItem(4114, -1) + connectItem(id, m_tabBar,
 *           SLOT(leftbtnClicked()));        (@0x4ddd70-0x4ddd98 —
 *                                            key 4114 = 0x1012; the
 *                                            [0x645A9C]/[0x645A64]
 *                                            stubs = insertItem/
 *                                            connectItem; the slot
 *                                            string @0x5ccfe0)
 *   accel->insertItem(4116, -1) + connectItem(id, m_tabBar,
 *           SLOT(rightbtnClicked()));       (@0x4ddda4-0x4dddd4 —
 *                                            key 4116 = 0x1014; slot
 *                                            @0x5cd020)
 *   m_textEdit = new CTextEdit(this, 0);    (@0x4ddde0 — new(196) =
 *                                            sizeof(CTextEdit); the
 *                                            [0x644EC8] slot = 0x4e6564)
 *   m_textEdit->move(10, 35);               (@0x4dde24)
 *   [this+244] = m_textEdit;                (@0x4dde28)
 *   m_textEdit->setTextFormat(1);           (@0x4dde3c — [0x645B1C] =
 *                                            0x4e5374 = CTextEdit::
 *                                            setTextFormat; 1 =
 *                                            RichText)
 *   m_textEdit->setFixedSize(300, [this+88]-79);
 *                                           (@0x4dde70 — APPROXIMATE:
 *                                            the [this+88] = the
 *                                            vendor QWidget's inline
 *                                            geometry field (the
 *                                            +72..+88 cluster — the
 *                                            layout round resolves
 *                                            it; the 214-window
 *                                            hypothesis → 135)
 *   enter = new QPushButton(QString("进入实验"), this, 0);
 *                                           (@0x4dde9c — new(176) =
 *                                            sizeof(QPushButton); the
 *                                            caption @0x5cfe00)
 *   enter->setFixedSize(70, 24);            (@0x4ddef8)
 *   enter->move((( [this+84]-[this+76] ) - ([enter+84]-[enter+76]) )/2,
 *               [textEdit+72] + ([textEdit+88]-[textEdit+80]) + 11);
 *                                           (@0x4ddf50 — APPROXIMATE:
 *                                            the same inline-geometry
 *                                            cluster; the vertical-
 *                                            centering shape —
 *                                            (windowH-btnH)/2 — with
 *                                            the y from the text-edit
 *                                            fields; pending)
 *   connect(enter, SIGNAL(clicked()),
 *           this, SLOT(procEnterLab()));    (@0x4ddf74 — "2clicked()"
 *                                            @0x5cb764 + "1procEnterLab
 *                                            ()" @0x5cfe0c)
 *   accel->insertItem(4101, -1) + connectItem(id, this,
 *           SLOT(procEnterLab()));          (@0x4ddf84-0x4ddfac —
 *                                            key 4101 = 0x1005)
 *   --- the content-load tail @0x4ddfbC-0x4de43C PENDING detail:
 *   the m_path findRev("/", -1, TRUE)/left directory extraction
 *   (@0x4de004-0x4de054 — s1 = this+236 = &m_path; the [0x6469AC]/
 *   [0x646184] stubs = findRev/left — the NK2Config::write pattern)
 *   + the CTextEdit content fill (the s2 = v0 chain @0x4de018-0x4de024
 *   + the byte-pair @0x4de040 = the "/"-ish scratch). */
void VLInstructor::initUI()
{
    setFixedSize(320, 214);
    move(0, 0);
    if (m_rubric.str4 != QString(""))
        setCaption(m_rubric.str4 + QString(GBK_GUIDE_SUFFIX));
    QAccel* accel = new QAccel(this, (const char*)0);
    m_tabBar = new NK2TabBar(TRUE, TRUE, this, 0);
    m_tabBar->setFixedSize(320, 30);
    m_tabBar->move(0, 0);
    connect(m_tabBar, SIGNAL(selected(int)),
            this, SLOT(procSelectTab(int)));
    int id = accel->insertItem(4114, -1);          /* 0x1012 — Left-ish */
    accel->connectItem(id, m_tabBar, SLOT(leftbtnClicked()));
    id = accel->insertItem(4116, -1);              /* 0x1014 — Right-ish */
    accel->connectItem(id, m_tabBar, SLOT(rightbtnClicked()));
    m_textEdit = new CTextEdit(this, 0);
    m_textEdit->move(10, 35);
    m_textEdit->setTextFormat(1);                  /* RichText */
    /* APPROXIMATE — the vendor: setFixedSize(300, [this+88]-79) with
     * the vendor-QWidget inline-geometry field; 214-window hypothesis */
    m_textEdit->setFixedSize(300, 135);
    QPushButton* enter = new QPushButton(QString(GBK_ENTER_LAB), this, 0);
    enter->setFixedSize(70, 24);
    /* APPROXIMATE — the vendor: move((( [this+84]-[this+76] ) -
     * ([enter+84]-[enter+76]) )/2, [textEdit+72] +
     * ([textEdit+88]-[textEdit+80]) + 11) — the inline-geometry
     * cluster; vertical-centering shape */
    enter->move((height() - enter->height()) / 2,
                m_textEdit->y() + m_textEdit->height() + 11);
    connect(enter, SIGNAL(clicked()), this, SLOT(procEnterLab()));
    id = accel->insertItem(4101, -1);              /* 0x1005 — Enter-ish */
    accel->connectItem(id, this, SLOT(procEnterLab()));
    /* the content-load tail @0x4ddfbC PENDING (the m_path directory
     * extraction + the CTextEdit fill). */
}

void VLInstructor::initTabBar()
{
}

void VLInstructor::procEnterLab()
{
}

void VLInstructor::procSelectTab(int)
{
}

#include "vlinstructor.moc"