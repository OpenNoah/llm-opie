/* VLInstructor — reconstruction (round 7a, 2026-12-16).
 *
 * Class skeleton + ctor CALL-FLOW-LEVEL; the bodies land in rounds
 * 7b+ (full vendor map + C1 fragments in vlinstructor.h).
 */

#include "vlinstructor.h"
#include <qfile.h>        /* QFile — procEnterLab */
#include <qtextcodec.h>   /* QTextCodec — procEnterLab's GBK leg */
#include <qbrush.h>       /* QBrush — setPaper */
#include <qmime.h>         /* QMimeSourceFactory — the image dir */

extern QString FILE_EXTENDED_NAME; /* vlfile.cpp @0x6484a8 = ".vle" */
void showMainWindow(const char* path); /* vlfree.cpp @0x55c3d0 */

/* GBK literals (vendor .rodata): －－实验指导 @0x5cfdcc, 进入实验 @0x5cfe00,
 * 实例试验文件不存在，是否创建新的试验? @0x5cfe1c, 是 @0x5cecb8, 否 @0x5cecbc */
#define GBK_LAB_NOT_EXIST \
    "\xca\xb5\xc0\xfd\xca\xd4\xd1\xe9\xce\xc4\xbc\xfe\xb2\xbb\xb4\xe6\xd4\xda\xa3\xac\xca\xc7\xb7\xf1\xb4\xb4\xbd\xa8\xd0\xc2\xb5\xc4\xca\xd4\xd1\xe9\x3f"
#define GBK_YES \
    "\xca\xc7"
#define GBK_NO \
    "\xb7\xf1"

#define GBK_GUIDE_SUFFIX \
    "\xa3\xad\xa3\xad\xca\xb5\xd1\xe9\xd6\xb8\xb5\xbc"
#define GBK_ENTER_LAB "\xbd\xf8\xc8\xeb\xca\xb5\xd1\xe9"
#define GBK_GUIDE_PLAIN "\xca\xb5\xd1\xe9\xd6\xb8\xb5\xbc"   /* 实验指导 @0x5cfdd0 */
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
    QString xml = m_path + ".xml";
    if (!parseRubric(xml, m_rubric)) {
        m_rubric.str1 = "";
        m_rubric.str2 = "";
        m_rubric.str3 = "";
        m_rubric.str4 = "";
        m_rubric.str5 = "";
        /* @0x4e266c: the inline QCollection::setAutoDelete (the
         * del_item byte at list+4) */
        m_rubric.items.setAutoDelete(TRUE);
        m_rubric.items.clear();
    }
    initUI();
}

/* D1 @0x4e33b8 (2068 B) / D0 @0x4e3bcc (2048 B) — PENDING [skeleton]:
 * the member cleanup lists (the six QStrings, the s2 structure, the
 * tab widgets) come with 7b. */
/* D1 @0x4e33b8 (2068 B) / D0 @0x4e3bcc (2048 B) — scanned (round
 * 8p): the MI vtable-reset stores ([this]/[this+36]/[this+168] =
 * _ZTV+8/+452/+496 + the [this+268] = _ZTV+460 QGList-vptr surgery
 * @0x4e3428 — compiler machinery) + **m_rubric.items QGList::clear
 * ×2** (@0x4e3404/0x4e3420 — the [0x644D9C] slot, the same list
 * twice) + ~QGList ×4 (@0x4e343c/0x4e3714/0x4e3a08/0x4e3a2c — the
 * rubric list + the QString-member teardown chain) + the QString
 * release sequences + operator delete @0x4e3618. D0 mirrors with the
 * extra landing-pad sets (0x4e4418-0x4e4a2c). NO non-RAII action —
 * no losetuploop (contrast VLPkgBrowser's dtor), no widget deletes
 * (Qt parent-child) — the C++ member destruction covers it all.
 * DEVIATION (documented): the vendor's del_item = 1 (the C1 reset
 * path) makes ~QGList free the item structs; ours leaves the default
 * del_item = 0 — no observable difference while parseRubric is a
 * stub (the list stays empty). */
VLInstructor::~VLInstructor()
{
    /* D1 @0x4e3bcc (2026-12-18; was empty): the rubric list is cleared
     * first (0x4e3c18), then the members destruct (QList<tagDetail>,
     * autoDelete → the items are freed) */
    m_rubric.items.clear();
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
    else
        setCaption(QString(GBK_GUIDE_PLAIN));   /* the vendor's 0x4de158
                                                   else-branch */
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
    m_textEdit->setTextFormat(Qt::RichText);       /* the 8dL fix �� == RichText */
    /* ROUND 8ae: the layout RESOLVED — the vendor-QWidget inline
     * geometry: fpos@68 (x@68, y@72) + crect@76 = {x1@76, y1@80,
     * x2@84, y2@88} (QRect = {x1,y1,x2,y2}, QCOORD = Q_INT32 —
     * qwindowdefs.h:150; the member order qrect.h:130-133; fpos/crect
     * qwidget.h:579-580; geometry() = crect — qwidget.h:676; QColor =
     * 8 B {pix, rgbVal} — qcolor.h). So [this+88] = crect.y2 =
     * geometry().y() + height() - 1 = 213 → the height = 213-79 =
     * 134 (the 8l "135" hypothesis was 1 px off — y2 is inclusive). */
    m_textEdit->setFixedSize(300, geometry().y() + geometry().height()
                                 - 1 - 79);
    QPushButton* enter = new QPushButton(QString(GBK_ENTER_LAB), this, 0);
    enter->setFixedSize(70, 24);
    /* ROUND 8ae: the exact vendor formulas — x = ((crect.x2 -
     * crect.x1) - (enter.crect.x2 - enter.crect.x1))/2 =
     * (width()-1 - (70-1))/2 = (320-70)/2 = 125 (the horizontal
     * centering); y = textEdit.fpos.y + (textEdit.crect.y2 -
     * textEdit.crect.y1) + 11 = 35 + (134-1) + 11 = 179 (11 px below
     * the text-edit bottom — [textEdit+72] = fpos.y, the
     * y2-y1 = height()-1). The 8l approximation ((height-btnH)/2,
     * y+h+11 → (125, 181)) was 2 px off. */
    enter->move((geometry().width() - enter->width()) / 2,
                m_textEdit->y() + m_textEdit->height() - 1 + 11);
    connect(enter, SIGNAL(clicked()), this, SLOT(procEnterLab()));
    id = accel->insertItem(4101, -1);              /* 0x1005 — Enter-ish */
    accel->connectItem(id, this, SLOT(procEnterLab()));
    /* ---- the tail (decoded round 8o) ----
     * [the caption else-branch: the vendor laid the str4 == "" path at
     *  0x4de158 — setCaption("实验指导" @0x5cfdd0) then b back into the
     *  accel section; our if/else covers it — see the code above]
     * QBrush brush(color, PatternBrush = 1);
     *     [0x644F10] — runtime-probed: 0x2bc982e8 (libqte) → the
     *     pointee = the pointer run 0x2bcb600c/14/1c/24 — a libqte
     *     internal global (the QColor-ish paper color; the exact
     *     identification pending the QColor-layout round). APPROX-
     *     IMATE: the default brush.
     * m_textEdit->setPaper(brush);       (@0x4ddfe8 — [0x6463F8] =
     *                                     0x4e5854 = CTextEdit::setPaper)
     * f = m_textEdit->mimeSourceFactory();(@0x4de018 — [0x6476B0] =
     *                                     0x4e5920)
     * dir = m_path.left(m_path.findRev('/', -1, TRUE) + 1);
     *                                    (@0x4de028-0x4de060 — the
     *                                     findRev QChar('/') via the
     *                                     stack byte-pair; left(idx+1)
     *                                     keeps the trailing separator)
     * f->addFilePath(dir);               (@0x4de074 — QMimeSourceFactory::
     *                                     addFilePath — the lab's image
     *                                     directory for the rich text)
     * m_textEdit->setMimeSourceFactory(f);(@0x4de08c — [0x646EB4] =
     *                                     0x4e540c)
     * m_textEdit->setFocus();            (@0x4de0ac — [vptr+136] =
     *                                     vtable slot 34 — ROUND 8ap
     *                                     RESOLVED via .rel.dyn:
     *                                     [0x643a08] = R_MIPS_REL32 →
     *                                     QWidget::setFocus() — the
     *                                     a1 = f rides harmlessly)
     * ROUND 8ap CORRECTION — the §35a "CTextEdit vtable corruption"
     * was a PHANTOM: the raw word at 0x4e659c = lw v0,-28064(gp) →
     * slot 0x64C6E0-0x6DA0 = **0x645940** (not 0x645960 — the old
     * session's slot arithmetic slipped by 0x20) and [0x645940] =
     * 0x643978 = **_ZTV9CTextEdit** — C1 sets the CORRECT vptr
     * (0x643980 = _ZTV+8), verified against the full vtable dump:
     * [0]/[1] = ~CTextEdit D1/D0, [4]/[5]/[9] = metaObject/className/
     * initMetaObject (Q_OBJECT!), [55] heightForWidth, [67]
     * keyPressEvent, [69]/[70] focusIn/Out, [75] resizeEvent, [77]
     * showEvent, [88] paletteChange, [124]-[128] the viewport*
     * overrides, [130] drawContentsOffset, **[135] the VIRTUAL
     * setText(QString const&, QString const&) @0x4ed5dc (1164 B)**,
     * [136] text(), [137] context(), [140]/[141] the _ZThn36_ thunks
     * (the +36 secondary base — the nk2 MI family). The vtables DO
     * carry standard R_MIPS_REL32 relocations (.rel.dyn — 6040
     * entries; the "no relocations" note applies to the .got call
     * slots only). The setFocus call above is now made.]
     * initTabBar();                      (@0x4de0bc — [0x6456A0] =
     *                                     0x4dcb80)
     * if (m_tabBar->count() != 0)        (@0x4de0d4 — [0x646E30] =
     *  m_tabBar->setCurrentItem(0);       0x4588b8; @0x4de240 —
     *                                     [0x6457E0] = 0x4588fc) */
    m_textEdit->setPaper(QBrush());       /* APPROXIMATE — the vendor
                                            color global pending */
    QMimeSourceFactory* fac = m_textEdit->mimeSourceFactory();
    QString dir = m_path.left(m_path.findRev('/', -1, TRUE) + 1);
    fac->addFilePath(dir);
    m_textEdit->setMimeSourceFactory(fac);
    m_textEdit->setFocus();               /* @0x4de0ac — [vptr+136] =
                                           * slot 34 = QWidget::setFocus
                                           * (round 8ap relocation-
                                           * resolved — the §35a skip
                                           * is lifted) */
    initTabBar();
    if (m_tabBar->count() != 0)
        m_tabBar->setCurrentItem(0);
}

/* initTabBar @0x4dcb80 (408 B) — INSTRUCTION-LEVEL (round 8m): the
 * tab-bar populate:
 *   for (uint i = 0; i < m_rubric.items.count(); i++)
 *                                                (@0x4dcbaC/0x4dcbe0
 *                                                 — the count re-read
 *                                                 [list+24] = numNodes
 *                                                 each iteration)
 *       data = m_rubric.items.locate(i)->data;  (@0x4dcbfc)
 *       data2 = g_nodeTagList.locate((uint)data[0])->data;
 *                                            (@0x4dcc20 — a0 =
 *                                             [0x6468BC] = 0x647e70 =
 *                                             the global registry; the
 *                                             index = data[0] = the
 *                                             item id)
 *       [the vendor reads data2+4 UNGUARDED when locate returns 0
 *        (a1 = 0+4 → crash @0x4dcc38) — the id is always in range
 *        in the vendor's flow; reproduced unguarded (2026-12-18)]
 *       name = *(QString*)(data2 + 4);        (@0x4dcc38-0x4dcc40 —
 *                                              the QString copy-ctor)
 *       m_tabBar->appendItem(name);           (@0x4dcc58 — [0x645D48]
 *                                              = 0x45c1b0 = NK2TabBar::
 *                                              appendItem; a0 =
 *                                              [this+304])
 *       ~name;                                (@0x4dcc60-0x4dcc84)
 * The item/registry struct layouts RESOLVED round 8ai: the rubric
 * item = rubricItem {int idx@0, QString str@4} (the vendor new(8)
 * @0x4dd538); the registry item = VLTagItem {code@0, name@4, f8@8,
 * f12@12} (loadDefaultTag round 4g). */
void VLInstructor::initTabBar()
{
    /* @0x4dcb80 (corrected 2026-12-18): count() is re-read each pass
     * (0x4dcbe0) and neither lookup is null-checked — the inline at()
     * yields 0 for a missing node and the name is copied from 0+4. */
    for (uint i = 0; i < m_rubric.items.count(); i++) {
        tagDetail* ri = m_rubric.items.at(i);              /* 0x4dcbfc */
        VLTagItem* it = g_nodeTagList.at((uint)ri->idx);   /* 0x4dcc20 */
        QString name = it->name;                           /* 0x4dcc40 */
        m_tabBar->appendItem(name);                        /* 0x4dcc58 */
    }
}

/* procEnterLab @0x4de43c (3540 B) — CALL-FLOW-LEVEL (round 8n; the
 * middle temp churn @0x4de90c-0x4dea30 partially traced, the
 * information-return convention pending):
 *   p = m_path + FILE_EXTENDED_NAME       (@0x4de478-0x4de4a8 — the
 *                                          [0x6457CC] slot = 0x6484a8 =
 *                                          &FILE_EXTENDED_NAME ".vle" —
 *                                          runtime-probed: the global
 *                                          @0x6484a8 = ".vle" (len 4))
 *   QFile f(p);                           (@0x4de4b8)
 *   if (!f.exists()) {                    (@0x4de514/0x4de528)
 *       NK2MessageBox::information(this, QString(""),
 *           GBK_LAB_NOT_EXIST, GBK_YES, GBK_NO, &QString::null, 0, -1);
 *                                           (@0x4de5d0 — [0x646E60] =
 *                                            0x441270 = information —
 *                                            the 是/否 strings as the
 *                                            button/detail1 params;
 *                                            the query function
 *                                            (0x4412dc) is NOT used
 *                                            here)
 *       [VENDOR QUIRK CORNER @0x4de5dc/0x4de6f8/0x4dec24: the vendor
 *        captures the information v0 residual (move s0,v0 before the
 *        release clobbers it) and branches: s0 == 0 → showMainWindow(0)
 *        @0x4dec24 (the bare main window). The vendor's information
 *        returns the dialog result; ours is void — the return-value
 *        convention lands with the NK2MessageBox return round.
 *        Documented, not reproduced.]
 *       return;                            (@0x4de73c — QFile D1 + epilogue)
 *   }
 *   [the exists path:]
 *   p = m_path + FILE_EXTENDED_NAME;      (@0x4de744-0x4de768 — the s4
 *                                          rebuild; s4 = sp+88 via the
 *                                          0x4de528 b's DELAY SLOT)
 *   if (m_pkg) {                          (@0x4de7a0/0x4de7a8 —
 *                                          [this+300]; null → 0x4de90c)
 *       p.replace(0, m_pkg->m_strMountDir.length() + 1, QString(""));
 *                                           (@0x4de820-0x4de874 — the
 *                                            mountDir copy @0x4de82c;
 *                                            v1 = [mountDir.d+12] = len
 *                                            @0x4de83c; X = len+1 (the
 *                                            separator); replace(uint,
 *                                            uint, QString&) strips the
 *                                            "mountDir/" prefix)
 *   }
 *   addRecentItemToList(p, QString(""), m_rubric.str4);
 *                                           (@0x4de970 — [0x645578] =
 *                                            0x4c4258 = vlfree.cpp's
 *                                            round-4 function — the lab
 *                                            joins the recent list with
 *                                            the STRIPPED path + the
 *                                            rubric title)
 *   bytes = QTextCodec::codecForName("GBK")->fromUnicode(
 *               m_path + FILE_EXTENDED_NAME);
 *                                           (@0x4dea54-0x4deab8 — the
 *                                            UNSTRIPPED path, GBK-
 *                                            encoded; codecForName
 *                                            ("GBK"@0x5ccdf0, 0))
 *   showMainWindow(bytes.data());          (@0x4dead0 — [0x6470AC] =
 *                                            0x55c3d0 = showMainWindow
 *                                            (char const*) — vlfree.cpp
 *                                            round 3b: VLEMainWindow
 *                                            (path, parent, 0) + exec —
 *                                            the lab opens in the main
 *                                            window)
 *   [~QGArray + the temp releases + QFile D1 → return] */
void VLInstructor::procEnterLab()
{
    QString p = m_path + FILE_EXTENDED_NAME;
    QFile f(p);
    if (!f.exists()) {
        /* round 8aa: the 8n quirk corner RESOLVED — the vendor's
         * information returns exec_result - 1 (the common impl
         * @0x441060) and the caller captures it (move s0,v0
         * @0x4de5dc) BEFORE the releases; beqz s0 @0x4de6f8 →
         * showMainWindow(0) @0x4dec24. So: ACCEPTED (exec == 1 →
         * r == 0) → the bare main window opens; otherwise the
         * QFile D1 + return. */
        int r = NK2MessageBox::information(this, QString(""),
            tr(GBK_LAB_NOT_EXIST), tr(GBK_YES), tr(GBK_NO),
            QString::null, 0, -1);           /* tr() on all three (Ghidra) */
        if (r == 0)
            showMainWindow(0);
        return;
    }
    /* Ghidra + objdump (2026-12-18): the recent entry records the
     * package path (m_pkg+0, copied as by a by-value getter) when the
     * lab lives in a package. Ours always passed "", so package labs
     * reopened from the recent list lost their package. */
    QString file = m_path + FILE_EXTENDED_NAME;
    QString pkgPath("");
    QString title = m_rubric.str4;
    if (m_pkg) {
        pkgPath = QString(m_pkg->m_strPath);
        file.replace(0, QString(m_pkg->m_strMountDir).length() + 1,
                     QString(""));
    }
    addRecentItemToList(file, pkgPath, title);
    showMainWindow(QTextCodec::codecForName("GBK")
                       ->fromUnicode(m_path + FILE_EXTENDED_NAME));
}

/* procSelectTab @0x4e202c (328 B) — INSTRUCTION-LEVEL (round 8m):
 * the tab-selection slot (initUI's connect(m_tabBar, selected(int),
 * this, procSelectTab(int))):
 *   node = m_rubric.items.locate(index)       (@0x4e2054 — the
 *                                              [0x645724] stub =
 *                                              QGList::locate (the
 *                                              walk inside the inline
 *                                              QList<tagDetail>::at);
 *                                              a0 = this+268 = the
 *                                              rubric list)
 *   data = items.at(index)                    (@0x4e2060-68 — the inline
 *                                              QGList::at: node ? node->
 *                                              data : 0. NO bounds check
 *                                              and NO null guard — an
 *                                              out-of-range index passes
 *                                              (QString*)4; corrected
 *                                              2026-12-18)
 *   text = converRichText(data->str);         (@0x4e2078 — sret sp+24;
 *                                              the arg aliases the stored
 *                                              rich text at data+4)
 *   text = text;                              (@0x4e2090 — operator=(s0,
 *                                              s0): a source-level self-
 *                                              assignment, reproduced)
 *   m_textEdit->setText(text);                (@0x4e20a8 — CTextEdit::
 *                                              setText; a0 = [this+244]) */
void VLInstructor::procSelectTab(int index)
{
    QString text = converRichText(m_rubric.items.at(index)->str);
    text = text;
    m_textEdit->setText(text);
}

#include "vlinstructor.moc"