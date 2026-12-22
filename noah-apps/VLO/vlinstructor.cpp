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
#include <qapplication.h>
#include <qpainter.h>
#include <qregexp.h>
#include <qfileinfo.h>
#include <qdatetime.h>
#include <stdlib.h>
#include <string.h>
#include <qpe/noahrootfs.h>

extern QString VLO_TEMP_DIR;   /* vlfree.cpp: "/tmp/vlo/" */

/* The vendor binary reads QApplication's PRIVATE static active_window
 * directly: the slot [0x6475c4] resolves at load to libqte's
 * _ZN12QApplication13active_windowE (0x543f8c — probe + symbol
 * verified), dereferenced at 0x4df670/0x4df710 (the inlined
 * activeWindow() pattern). Reference the same exported symbol by its
 * mangled name — variable symbols are not re-mangled. */
extern QWidget* _ZN12QApplication13active_windowE;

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
int parseRubric(QString& xmlPath, tagRubric& rubric);
QString converRichText(QString& rich);
QString string2img(QString src, QString dir, int flag);

VLInstructor::VLInstructor(QString& path, bool b, VLPackage* pkg,
                           QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 1, true, 0)
{
    m_path = path;
    m_pkg = pkg;
    m_b = b;
    QString xml = m_path + ".xml";
    if (!parseRubric(xml, m_rubric)) {
        tagRubric& r = m_rubric;
        r.str1 = "";
        r.str2 = "";
        r.str3 = "";
        r.str4 = "";
        r.str5 = "";
        r.items.setAutoDelete(TRUE);
        r.items.clear();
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
/* initUI @0x4ddb54 (2280 B), identical to the vendor (2026-12-19).
 * Caption: str4 + tr(" -- guide") or tr(guide) when str4 is empty.
 * Tab bar (320 x 30) with Left/Right accelerators (0x1012/0x1014); a
 * rich-text CTextEdit at (10, 35), white paper, with the lab file's
 * directory added to its mime source path. Only when m_b (ctor arg 2)
 * is set is there an Enter button (70 x 24, centred below the text,
 * accelerator 0x1005 -> procEnterLab); the text is then height() - 80
 * high, else height() - 40. VLEMainWindow opens the guide with
 * m_b = false, VLFileBrowser with true. */
void VLInstructor::initUI()
{
    setFixedSize(320, 214);
    move(0, 0);
    if (m_rubric.str4 != "")
        setCaption(m_rubric.str4 + tr(GBK_GUIDE_SUFFIX));
    else
        setCaption(tr(GBK_GUIDE_PLAIN));
    QAccel* accel = new QAccel(this, (const char*)0);
    m_tabBar = new NK2TabBar(TRUE, TRUE, this, 0);
    m_tabBar->setFixedSize(320, 30);
    m_tabBar->move(0, 0);
    connect(m_tabBar, SIGNAL(selected(int)),
            this, SLOT(procSelectTab(int)));
    int id = accel->insertItem(4114, -1);          /* 0x1012 */
    accel->connectItem(id, m_tabBar, SLOT(leftbtnClicked()));
    id = accel->insertItem(4116, -1);              /* 0x1014 */
    accel->connectItem(id, m_tabBar, SLOT(rightbtnClicked()));
    m_textEdit = new CTextEdit(this, 0);
    m_textEdit->move(10, 35);
    m_textEdit->setTextFormat(Qt::RichText);
    if (m_b) {
        m_textEdit->setFixedSize(300, height() - 80);
        QPushButton* enter = new QPushButton(tr(GBK_ENTER_LAB), this, 0);
        enter->setFixedSize(70, 24);
        enter->move((width() - enter->width()) / 2,
                    m_textEdit->y() + m_textEdit->height() - 1 + 11);
        connect(enter, SIGNAL(clicked()), this, SLOT(procEnterLab()));
        id = accel->insertItem(4101, -1);          /* 0x1005 */
        accel->connectItem(id, this, SLOT(procEnterLab()));
    } else {
        /* no Enter button: the text area takes its space */
        m_textEdit->setFixedSize(300, height() - 40);
    }
    m_textEdit->setPaper(QBrush(Qt::white, Qt::SolidPattern));
    QMimeSourceFactory* fac = m_textEdit->mimeSourceFactory();
    QString dir = m_path.left(m_path.findRev('/', -1, TRUE) + 1);
    fac->addFilePath(dir);
    m_textEdit->setMimeSourceFactory(fac);
    m_textEdit->setFocus();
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
 * @0x4dd538); the registry item = nodeTag {code@0, name@4, f8@8,
 * f12@12} (loadDefaultTag round 4g). */
void VLInstructor::initTabBar()
{
    /* neither lookup is checked for 0 (vendor) */
    for (int i = 0; i < m_rubric.items.count(); i++) {
        nodeTag* it = g_nodeTagList.at(m_rubric.items.at(i)->idx);
        QString name = it->name;
        m_tabBar->appendItem(name);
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
    QFile f(m_path + FILE_EXTENDED_NAME);
    if (!f.exists()) {
        int r = NK2MessageBox::information(this, QString(""),
            tr(GBK_LAB_NOT_EXIST), tr(GBK_YES), tr(GBK_NO),
            QString::null, 0, -1);           /* tr() on all three (Ghidra) */
        if (r == 0)
            showMainWindow(0);
    } else {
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

/* parseRubric @0x4dcd18 (3644 B) — FULL DECODE round 8ai,
 * CALL-FLOW-LEVEL. Decoded structure (addresses in-line):
 *
 *  1. QDomDocument doc("rubric") (0x4dcd5c/0x4dcd80 — the vendor's
 *     name-ctor extension, qdom.cpp:5089 — the name rides into
 *     QDOM_DocumentPrivate; behaviourless).
 *  2. codec = QTextCodec::codecForName("GBK", FALSE) (0x4dcde0 — the
 *     caseSensitive arg is EXPLICITLY 0 — vendor quirk). The PATH is
 *     GBK-encoded: QByteArray b = codec->fromUnicode(xmlPath)
 *     (0x4dce00 — the sret @80(sp) + the QGArrayD2 after the data
 *     pointer extraction @0x4dce14-0x4dce28: fopen(b.data(), "rb") —
 *     the vendor's Chinese-path support).
 *  3. fopen fail → return 0 (0x4dd6e8 → 0x4dd2e0 with s0 = 0).
 *  4. Whole-file read: fseek END (0x4dce60) / ftell → size (0x4dce78)
 *     / rewind (0x4dce90) / buf = new char[size+1] (0x4dceac — the +1
 *     for the NUL) / fread(buf, 1, size, f) (0x4dcec8) / buf[size] = 0
 *     (0x4dcee4) / fclose (0x4dcee8).
 *  5. xml = QString::fromUtf8(buf, size) (0x4dcefc — **UTF-8 content
 *     despite the GBK path** — the vendor asymmetry, literal);
 *     setContent fail → delete buf + return 0 (0x4dd2c0-0x4dd2e0);
 *     success → delete buf (0x4dcf80 — before documentElement).
 *  6. doc.setContent(xml) (0x4dcf1c); root = doc.documentElement()
 *     (0x4dcfa0 — the QDomElement @96(sp), &elem cached at 120(sp));
 *     root.tagName() != "root" (0x4dcfb8/0x4dcfd4 @0x5cfad0) →
 *     return 0 (0x4dd02c → 0x4dd6a0 with s0 = the eq = 0).
 *  7. rubric.str1 = root.attribute("ver", QString::null) (0x4dd034-
 *     0x4dd084 — the vendor passes the null default EXPLICITLY via
 *     the [0x6451bc] slot = QString::null; 'ver' @0x5cfad8).
 *  8. The sibling walk: node = root.firstChild() (0x4dd120); while
 *     (!node.isNull()) (0x4dd138): elem = node.toElement() (0x4dd154);
 *     tag = elem.tagName() (0x4dd16c); dispatch —
 *       "row_id" (0x4dd188 @0x5cfdb8) → str2 = elem.text() (0x4dd1c8)
 *       "dms_id" (0x4dd328 @0x5cfa10) → str3 = elem.text() (0x4dd370)
 *       "title"  (0x4dd3b0 @0x5cfdc0) → str4 = elem.text() (0x4dd3f8)
 *       "kp"     (0x4dd428→0x4dd638 @0x5cfdc8) → str5 = elem.text()
 *       else     → the REGISTRY SCAN (below)
 *     then node = node.nextSibling() (0x4dd21c/0x4dd230 — the temp +
 *     operator= + D1 shape; the tagName/elem temps die @0x4dd24c-
 *     0x4dd2b8) and loop.
 *  9. The registry scan (the else branch, 0x4dd444): if
 *     g_nodeTagList.count() == 0 ([list+24] = numNodes, 0x4dd450) →
 *     loadDefaultTag() (0x4dd608 — the direct [0x644dac] call) →
 *     re-check (0x4dd618): still 0 → SKIP this node (0x4dd624 → the
 *     nextSibling chain); else (re)scan from i = 0 (0x4dd460 — a1 = 0
 *     via the 0x4dd468 delay slot). Per i: it = locate(i)->data
 *     (0x4dd480-0x4dd49c — the QLNode.data = the nodeTag*); if
 *     (tag == it->code) (0x4dd4a0 — the operator==(QString,QString)
 *     vs the code field @nodeTag+0) → text = elem.text() (0x4dd4bc);
 *     if (text != "" — the operator!=(QString,char*) @0x645... vs
 *     0x5cf380, 0x4dd4d8) → ri = new rubricItem (0x4dd538 — the
 *     new(8): idx @0 = i (0x4dd578), str @4 = the shared_null init
 *     (0x4dd56c — the [0x6467f4] cell, lazy makeSharedNull @0x4dd6c0)
 *     then the operator= (0x4dd59c)) → rubric.items.append(ri)
 *     (0x4dd5f0 — ownership passes to the list) → the nextSibling
 *     chain (0x4dd600 — ONE append per element: the first non-empty
 *     match wins). text == "" → the scan CONTINUES (0x4dd530 — a
 *     later matching entry may still carry text).
 * 10. Loop end (node.isNull(), 0x4dd14c) → QDomNode D1 + **return 1**
 *     (0x4dd688-0x4dd69c). The 0x4dd710+ region = the exception
 *     cleanup pads (the _Unwind resume @0x4dd7dc) — not reproduced.
 * The vendor's locate walk = the inline QList<nodeTag>::at(). There
 * is no null guard on the entry (locate(i < count) never returns 0),
 * count() is re-read each pass, and the stored text is a second
 * elem.text() call (0x4dd580). Matched 2026-12-18.
 */
int parseRubric(QString& xmlPath, tagRubric& rubric)
{
    QDomDocument doc("rubric");
    QTextCodec* codec = QTextCodec::codecForName("GBK", FALSE);
    FILE* f = fopen(NOAH_PATH_C( codec->fromUnicode(xmlPath).data() ), "rb");
    if (!f)
        return 0;
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    char* buf = new char[size + 1];
    fread(buf, 1, size, f);
    buf[size] = 0;
    fclose(f);
    if (!doc.setContent(QString::fromUtf8(buf, size))) {
        delete[] buf;
        return 0;
    }
    delete[] buf;
    QDomElement root = doc.documentElement();
    if (!(root.tagName() == "root"))
        return 0;
    rubric.str1 = root.attribute("ver", QString::null);
    QDomNode node = root.firstChild();
    while (!node.isNull()) {
        QDomElement elem = node.toElement();
        QString tag = elem.tagName();
        if (tag == "row_id") {
            rubric.str2 = elem.text();
        } else if (tag == "dms_id") {
            rubric.str3 = elem.text();
        } else if (tag == "title") {
            rubric.str4 = elem.text();
        } else if (tag == "kp") {
            rubric.str5 = elem.text();
        } else {
            if (g_nodeTagList.count() == 0)
                loadDefaultTag();
            for (int i = 0; i < g_nodeTagList.count(); i++) {
                if (tag == g_nodeTagList.at(i)->code && elem.text() != "") {
                    tagDetail* ri = new tagDetail;
                    ri->idx = i;
                    ri->str = elem.text();
                    rubric.items.append(ri);
                    break;
                }
            }
        }
        node = node.nextSibling();
    }
    return 1;
}

/* string2img @0x4df210 (7384 B) — FULL DECODE round 8ah,
 * CALL-FLOW-LEVEL. The private sub/sup renderer: strips the markup
 * fragments, renders the text into a PNG under `dir` (date-time +
 * random-suffix filename, retried until unused), and returns the
 * <img> tag. Symtab signature: string2img(QString, QString, int) —
 * the o32 hidden return pointer is saved at 712(sp) (0x4df254);
 * s8 = dir, s4 = flag. EXACTLY TWO callers — converRichText's sub
 * (0x4e1054, flag 0) and sup (0x4e1598, flag 1) paths (the -27652(gp)
 * slot 0x645adc scan). Decoded structure (addresses in-line):
 *
 *  1. s = content (0x4df24c — a copy at 152(sp)); then the three
 *     markup strips, each replace(QRegExp(tag, TRUE, FALSE), X) with
 *     X = [0x6451bc] = QString::null (libqte 0x5432d4 — the runtime
 *     probe 0x2bcb52d4 matches the low bits; the QStringData there =
 *     {unicode=0, len=0} — the null pattern):
 *       "<br/>" @0x4df274-0x4df2ac, "&nbsp" @0x4df320-0x4df364,
 *       ";" @0x4df3dc-0x4df41c. (The ';' strip removes EVERY
 *       semicolon — vendor quirk, literal.)
 *  2. t = s.stripWhiteSpace() (0x4df48c); if (t == QString::null)
 *     (0x4df4b0 — the Qt2 operator== compares length AND isNull AND
 *     memcmp — qstring.cpp:14731) → return QString::null (0x4df51c).
 *     The out-of-line continuation (0x4e02ac — the t != null path)
 *     strips s AGAIN (0x4df48c's twin at 0x4e02b0) and compares with
 *     "" via operator==(QString, char const*) @0x644980 vs 0x5cf380
 *     → also returns null; since strip returns either null or
 *     non-empty, the pair of checks together = "empty → null" (the
 *     second is unreachable-false for the first's complement — the
 *     vendor redundancy, behaviourally total, reproduced as the
 *     single check).
 *  3. Metrics (0x4df5ac): the vendor's QApplication::fontMetrics()
 *     returns QFontMetrics BY VALUE (qapplication.h:114 — vendor
 *     Qt): first temp @320 → h = height() + 4 (0x4df5c8, D1
 *     @0x4df5e0); second temp @308 → w = width(s, -1) (0x4df614,
 *     D1 @0x4df62c).
 *  4. QPixmap pm(w, h, -1) (0x4df650 — the ctor is
 *     QPixmap(int,int,int depth=-1,Optimization=DefaultOptim): a3 =
 *     depth = -1, the Optimization arg rides the stack 16(sp) = 0).
 *  5. Fill (0x4df668): s0 = [0x6475c4] = &QApplication::
 *     active_window (libqte 0x543f8c — probe+symbol verified; the
 *     private static read DIRECTLY — the vendor's inlined
 *     activeWindow() pattern; the reconstruction externs the mangled
 *     symbol); P = [s0]. If P: pm.fill(P->colorGroup().background()) — the
 *     [cg+0] = br array, [br+40] = br[Background=10].data, +8 =
 *     QBrushData::color (QShared ref@0, style@4, color@8) — the
 *     inline accessor colorGroup.background() (qpalette.h:87). If
 *     !P: an unconstructed QColor temp @204 + setRgb(240, 243, 248)
 *     (0x4e0350 — a1 = 240 from the 0x4df67c delay slot) → fill.
 *  6. QPainter p(&pm) (0x4df6b4 — s7 = 400(sp)); the font: the
 *     vendor copies the painter's INTERNAL cfont — QPainter+28 =
 *     428(sp) (the layout: uint flags@0, pdev@4, QColor bg_col@8
 *     (8 B), bg_mode/rop/pu@16-18, QPoint bro@20 (8 B), QFont
 *     cfont@28) — i.e. QFont f = p.font() (0x4df6d0, temp @156);
 *     f.setPointSize(12) (0x4df6e8); p.setFont(f) (0x4df700).
 *  7. Pen (0x4df710): if P: p.setPen(P->colorGroup().foreground())
 *     — [br+0] = br[Foreground=0].data, +8 = its color. If !P:
 *     QColor temp @196 + setRgb(0, 0, 0) (0x4e03cc — a1 = 0 from
 *     the 0x4df71c delay slot) → black.
 *  8. drawText (0x4df788 — the 9-arg overload qpainter.h:231):
 *     (0, 0, pm.width(), pm.height(), flags, s, -1, 0, 0) — the
 *     w/h are the INLINE pm.width()/pm.height() = [data+4]/[data+8]
 *     read via [392(sp)] = pm.data (the QWS QPaintDevice carries
 *     HANDLE hd → QPixmap = {vptr@0, hd@4, devFlags@8, painters@10,
 *     data@12} — qpaintdevice.h:200-210; QPixmapData : QShared
 *     {QCOORD w@4, h@8} — qpixmap.h:181-183). The flags: sub
 *     (flag==0, fall-through) = 20 = AlignBottom|AlignHCenter;
 *     sup (flag!=0, 0x4e0334) = 12 = AlignTop|AlignHCenter
 *     (qnamespace.h:96-102) — the sub/sup text rides the bottom/top
 *     of the image; the +4 height is the offset.
 *  9. The default-constructed `QString path;` is hoisted here
 *     (0x4df7a4 — the shared_null ([0x6467f4] cell, lazily
 *     makeSharedNull @0x4e03b0) ref++ + store at 160(sp) — the
 *     Qt2 default ctor).
 * 10. The datetime name (0x4df7d0): template QString("%1%1%1%1%1%1")
 *     @0x5cfe58 (C1(char const*) @0x4df7d8); then SEVEN chained
 *     arg(value, 0, 10) calls — the Qt 2.3.10 arg is
 *     (long a, int fieldwidth=0, int base=10) (qstring.h:387) — the
 *     vendor stub is argElii = arg(long,int,int), so the values are
 *     cast to long and the base 10 passed explicitly; EACH call has
 *     its OWN fresh QDateTime::currentDateTime() (six for
 *     year/month/day/hour/minute/second — a tick between calls can
 *     skew the name; the vendor timing quirk, literal), plus a
 *     SEVENTH dead msec arg (0x4dfa18 — no %1 left, QString::arg is
 *     a no-op). The QDate
 *     copies at 0x4df804-0x4df814 etc. = {vptr = _ZTV5QDate+8,
 *     jd} — the vendor QDate is POLYMORPHIC (virtual monthName/
 *     dayName — qdatetime.h:67-68; QDate = {vptr@0, jd@4}, QTime =
 *     {ds@0}, QDateTime = {QDate@0, QTime@8} = 12 B) — behaviourally
 *     .date().year() etc. The arg chain: @108→@112→@116→@120→@124→
 *     @128→@164 (s5 = the name; all seven temps cleaned @0x4dfaa8-
 *     0x4dfc28).
 * 11. The path + collision loop (0x4dff08/0x4dfc40): path = dir +
 *     name + QString::fromLatin1("-") + QString::number((unsigned
 *     long)(rand() * 1000000000), 10) + fromLatin1(".png") — the
 *     rand*1000000000 is a SIGNED mult, mflo = the low 32 bits
 *     (0x3b9acaa0 @0x4dfc58), passed as unsigned long (o32: the
 *     int→ulong conversion is bit-preserving) — so negative products
 *     render as huge unsigned digits (vendor quirk, literal). Then:
 *     if (QFile::exists(path) && QFileInfo(path).isFile()) → REGEN
 *     (back to 0x4dff08 — the SAME name, a fresh rand); else save.
 *     (The '-'/'.png' temps: fromLatin1(x, -1) @0x4dfcd8/0x4dfe00-
 *     region; the path assignment = QString::operator= @0x4dfd4c.)
 * 12. pm.save(path, "PNG") (0x4dffd4 — the format string @0x5cdaf4
 *     via base-9484; the RETURN VALUE IS IGNORED — a failed save
 *     still yields the img tag; vendor quirk, literal).
 * 13. Return (0x4dffec): "<img src = \" (@0x5cfe6c, C1 @0x4dfff4)
 *     + path + "\" /> (@0x5cfe7c, fromLatin1 @0x4e005c) — assembled
 *     through the copy/+= chain @0x4dff08-0x4e0084 (the s4@168
 *     operator= reuse @0x4e00c8), then the hidden return slot
 *     712(sp) = QString(s4) @0x4e0160; cleanups @168/@164/@160,
 *     QFont D1 @0x4e0230 (temp @156), QPainter D1 @0x4e024c,
 *     QPixmap D1 @0x4e0264, then the shared content@152 cleanup +
 *     epilogue @0x4df530-0x4df5a8.
 * 14. '%1%1%1%1' @0x5cfe5c = a DEAD .rodata string (no -420 load
 *     anywhere — like 'l'/'ll'/'all').
 */
QString string2img(QString src, QString dir, int flag)
{
    QString s = src;             /* the vendor works on a local copy */
    s.replace(QRegExp("<br/>", TRUE, FALSE), QString::null);
    s.replace(QRegExp("&nbsp", TRUE, FALSE), QString::null);
    s.replace(QRegExp(";", TRUE, FALSE), QString::null);
    if (s.stripWhiteSpace() == QString::null || s.stripWhiteSpace() == "")
        return QString::null;

    int h = QApplication::fontMetrics().height() + 4;
    int w = QApplication::fontMetrics().width(s, -1);

    QPixmap pm(w, h, -1);

    if (qApp->activeWindow())
        pm.fill(qApp->activeWindow()->colorGroup().background());
    else {
        pm.fill(QColor(240, 243, 248));
    }
    QPainter p(&pm);
    QFont f = p.font();
    f.setPointSize(12);
    p.setFont(f);
    if (qApp->activeWindow())
        p.setPen(qApp->activeWindow()->colorGroup().foreground());
    else {
        p.setPen(QColor(0, 0, 0));
    }
    if (flag == 0)
        p.drawText(0, 0, pm.width(), pm.height(), Qt::AlignBottom | Qt::AlignHCenter, s);
    else
        p.drawText(0, 0, pm.width(), pm.height(), Qt::AlignTop | Qt::AlignHCenter, s);

    QString path;
    QString name = QString("%1%1%1%1%1%1")
        .arg((long)QDateTime::currentDateTime().date().year(), 0, 10)
        .arg((long)QDateTime::currentDateTime().date().month(), 0, 10)
        .arg((long)QDateTime::currentDateTime().date().day(), 0, 10)
        .arg((long)QDateTime::currentDateTime().time().hour(), 0, 10)
        .arg((long)QDateTime::currentDateTime().time().minute(), 0, 10)
        .arg((long)QDateTime::currentDateTime().time().second(), 0, 10)
        .arg((long)QDateTime::currentDateTime().time().msec(), 0, 10);
    do {
        path = dir + name + "-"
             + QString::number((unsigned long)(rand() * 1000000000), 10)
             + ".png";
    } while (QFile::exists(path) && QFileInfo(path).isFile());

    pm.save(path, "PNG");
    QString r("<img src = \"");
    r = r + path + "\" />";
    return r;
}

/* converRichText @0x4e0ee8 (4420 B) — FULL DECODE round 8ag,
 * CALL-FLOW-LEVEL. Decoded structure (addresses in-line):
 *
 *  - Prologue 0x4e0ee8: gp = 0x64c6e0 (the lui 0x17 / addiu -18440 /
 *    addu t9 idiom — re-verified by raw decode); the RETURN QString is
 *    constructed IN PLACE from `rich` (0x4e0f24 — the o32 hidden
 *    return pointer lands in a0 = s5). The body works on that copy;
 *    `rich` itself is never written.
 *  - String base: s6/s8 = [0x644700] = 0x5d0000 (runtime-probe-
 *    verified); the tags are base-relative: '<sub>' = base-368
 *    (0x5cfe90), '</sub>' = -360, '<sup>' = -352, '</sup>' = -344.
 *  - SUB block: a temporary QRegExp("<sub>", TRUE, FALSE) per find (0x4e0f58 —
 *    the Qt2 ctor is (pattern, caseSensitive=TRUE, wildcard=FALSE);
 *    the vendor passes the defaults explicitly); open = s.find(re,
 *    0) (0x4e0f78). Loop body: close = s.find(fromLatin1("</sub>",
 *    -1), open+1, TRUE) (0x4e12c4/0x4e12ec — the 3-arg find with
 *    cs=TRUE); close == -1 → the SUP block (0x4e1348 → 0x4e1478 —
 *    an unterminated <sub> skips ALL remaining sub work, it is NOT a
 *    per-iteration abort of anything earlier); content = s.mid(open +
 *    len("<sub>"), (close-open) - len("<sub>")) (0x4e13a4 — the
 *    vendor builds QString("<sub>") TWICE, 0x4e1350/0x4e137c —
 *    behaviourless); img = string2img(content, VLO_TEMP_DIR, 0)
 *    (0x4e1054 — s1/s0 = copies of content/dir, a3 = 0); then
 *    s.replace(open, (close-open) + len("</sub>"), img) (0x4e1124 —
 *    the span covers the WHOLE pair: open .. close+6); then
 *    open = s.find(QRegExp(QString("<sub>")), open + img.length())
 *    (0x4e11c0 — a fresh temporary every iteration, 0x4e1190). The re-search
 *    index reads the img length BEFORE the temp cleanup (0x4e11a8).
 *  - SUP block (0x4e1478): the exact mirror — '<sup>'/'</sup>',
 *    string2img(..., 1) (0x4e1598/0x4e15a4), close == -1 → the
 *    epilogue (0x4e188c → 0x4e19bc).
 *  - Epilogue 0x4e19bc: move v0,s5; the standard restores; jr ra.
 *    0x4e1a00-0x4e202c = the exception landing pads (the .gcc_except_
 *    table FDEs — cleanup of the temporaries; not reproduced under
 *    our build, behaviourless outside OOM).
 *  - Every temp dies through the QStringData refcount → deleteSelf →
 *    shared_null ([0x6467f4]) idiom — standard, not noted per-site.
 */
QString converRichText(QString& rich)
{
    QString s = rich;

    int open = s.find(QRegExp(QString("<sub>"), TRUE, FALSE), 0);
    while (open != -1) {
        int close = s.find("</sub>", open + 1);
        if (close == -1)
            break;
        QString content = s.mid(open + QString("<sub>").length(),
                                close - open - QString("<sub>").length());
        QString img = string2img(content, VLO_TEMP_DIR, 0);
        s.replace(open, (close - open) + QString("</sub>").length(), img);
        open = s.find(QRegExp(QString("<sub>"), TRUE, FALSE), open + img.length());
    }

    int open2 = s.find(QRegExp(QString("<sup>"), TRUE, FALSE), 0);
    while (open2 != -1) {
        int close = s.find("</sup>", open2 + 1);
        if (close == -1)
            break;
        QString content = s.mid(open2 + QString("<sup>").length(),
                                close - open2 - QString("<sup>").length());
        QString img = string2img(content, VLO_TEMP_DIR, 1);
        s.replace(open2, (close - open2) + QString("</sup>").length(), img);
        open2 = s.find(QRegExp(QString("<sup>"), TRUE, FALSE), open2 + img.length());
    }

    return s;
}
