/* VLPkgBrowser — reconstruction (round 8a, 2026-12-16).
 *
 * Class skeleton + C1 INSTRUCTION-LEVEL + showFileBrowser
 * CALL-FLOW-LEVEL; the bodies land in rounds 8b+ (full vendor map +
 * C1/showFileBrowser/procTitleButtonClicked decodings in
 * vlpkgbrowser.h).
 */

#include "vlpkgbrowser.h"

#include <qnamespace.h>   /* qDebug */
#include <qiconview.h>    /* QIconView */
#include <qtimer.h>       /* QTimer::singleShot */

void losetuploop();   /* vlfile.cpp @0x4c26b8 — detach loop devices 0..7 */
extern QString CONFIG_PATH;      /* vlfile.cpp @0x648490 = "/mnt/Settings/VLE/" */
extern QString PACK_CONFIG_NAME; /* vlfile.cpp @0x647e14 = "package.cfg" */

/* C1 @0x4cd738 (248 B) — INSTRUCTION-LEVEL (header documents the
 * vendor sequence):
 *   NK2Dialog(parent, name, 1, true, 0)   (@0x4cd75c — the NK2Dialog
 *                                          C1 slot; the same 5-arg
 *                                          form as VLFileBrowser's)
 *   vtable stores ([this] = _ZTV+8, [this+36] = _ZTV+452,
 *   [this+168] = _ZTV+496) — compiler-generated for the conforming
 *   single-inheritance form (the nk2 MI pattern documented, not
 *   reproduced)
 *   m_config — the NK2Config member (vendor: NK2Config::C1 @0x4463e4
 *   constructed at this+244, @0x4cd784/0x4cd7a0 — the C++ member
 *   default-init is the equivalent)
 *   initUI()                             (@0x4cd7b0) */
VLPkgBrowser::VLPkgBrowser(QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 1, true, 0)
{
    m_ownButton = 0;       /* vendor +236 — initTitleWidgets (8b) */
    m_iconView = 0;        /* vendor +240 — initUI */
    m_nested = 0;          /* vendor +272 — initUI */
    m_flag276 = 0;         /* vendor +276 */
    initUI();
}

/* D0 @0x4cbb44 (240 B) / D1 @0x4cbc34 (216 B) — PENDING [skeleton]:
 * the member cleanup lists (the nested dialog, the icon-view items,
 * the title widgets) come with 8b. m_config/m_nested are
 * compiler-managed here. */
VLPkgBrowser::~VLPkgBrowser()
{
}

/* showFileBrowser @0x4cb9d8 (192 B) — CALL-FLOW-LEVEL (round 8a;
 * header documents the vendor sequence):
 *   v0 = ((NK2Dialog*)m_nested)->exec(true)   (@0x4cb9f8 —
 *                                              NK2Dialog::exec(bool)
 *                                              @0x43a778)
 *   if (v0 == 1) → the 0x4cba74 accept path (PENDING)
 *   else: focusNextPrevChild (vtable[101], @0x4cba20 — the same slot
 *         as VLFileBrowser::procUp's tail); then if (m_nested)
 *         m_nested->vtable[1] = D0 (@0x4cba40 — delete the nested
 *         dialog); m_nested = 0 (@0x4cba5c)
 *   tail: losetuploop()   (@0x4cb960... — the round-2 vlfile.cpp
 *         function: detach loop devices 0..7)
 * DEVIATION: the vendor's exec-on-[this+272] + D0-on-fail sequence
 * with the raw vtable calls; ours uses the C++ equivalents (exec /
 * delete). The accept path (@0x4cba74) is PENDING. */
void VLPkgBrowser::showFileBrowser()
{
    if (m_nested) {
        if (m_nested->exec(true) != 1) {
            delete m_nested;
            m_nested = 0;
        }
        /* the accept path @0x4cba74 — PENDING */
    }
    losetuploop();
}

/* procTitleButtonClicked @0x4cba98 (172 B) — fragments (header):
 *   qDebug("%s", "procTitleButtonClicked");
 *   if ([this+32] == [this+236]) → the {func,X} pair dispatcher
 *   @0x63CBB8 (the VLFileBrowser pattern — X = 0 → direct tail; the
 *   pair's func pending initTitleWidgets, 8b).
 * PENDING body. */
void VLPkgBrowser::procTitleButtonClicked()
{
    qDebug("%s", "procTitleButtonClicked");
    /* the m_titleClicked == m_ownButton dispatcher — PENDING (8b) */
}

/* initUI @0x4cd480 (696 B) — CALL-FLOW-LEVEL (round 8b), decoded:
 *   [this+272] = 0; [this+276] = 0 (byte)   (@0x4cd4bc/0x4cd4c0 —
 *                                            the nested-dialog pointer
 *                                            + the flag byte)
 *   setCaption(tr("实验范例浏览"))            (@0x5cf8bc — the SAME
 *                                            caption as VLFileBrowser;
 *                                            via vtable[30])
 *   setFixedSize(320, 240)                   (@0x4cd52c — the same box
 *                                            size as VLFileBrowser)
 *   initTitleWidgets()                       (@0x4cd548 — the [0x64514C]
 *                                            slot = 0x4cccfc)
 *   m_config.load(CONFIG_PATH + PACK_CONFIG_NAME)
 *                                           (@0x4cd560-0x4cd59c — the
 *                                            two .bss QString globals
 *                                            probed at runtime:
 *                                            0x648490 = "/mnt/Settings/
 *                                            VLE/" (= CONFIG_PATH,
 *                                            vlfile.cpp) + 0x647e14 =
 *                                            "package.cfg" (=
 *                                            PACK_CONFIG_NAME,
 *                                            vlfile.cpp); the load slot
 *                                            [0x6472D8] = 0x4471d4 =
 *                                            NK2Config::load — body
 *                                            pending the config round)
 *   m_iconView = new QIconView(this, 0, 0)   (@0x4cd5ec — new(196) =
 *                                            sizeof(QIconView) +
 *                                            QIconView(parent, name, uint))
 *   m_iconView->move(0, 0)                   (@0x4cd61c — vtable[47] =
 *                                            QWidget::move(int,int) —
 *                                            the same placement as
 *                                            VLFileBrowser's view)
 *   [this+240] = m_iconView                  (@0x4cd628)
 *   m_iconView->setFixedSize(320, 214)       (@0x4cd63c — the same view
 *                                            size as VLFileBrowser's)
 *   initIconView()                           (@0x4cd660 — the [0x645D14]
 *                                            slot = 0x4cc34c) */
void VLPkgBrowser::initUI()
{
    m_nested = 0;
    m_flag276 = 0;
    setCaption(tr("实验范例浏览"));
    setFixedSize(320, 240);
    initTitleWidgets();
    m_config.load(CONFIG_PATH + PACK_CONFIG_NAME);
    m_iconView = new QIconView(this, 0, 0);
    m_iconView->move(0, 0);
    m_iconView->setFixedSize(320, 214);
    initIconView();
}

/* PENDING [skeletons] — vendor addresses/sizes:
 *   showEvent             @0x4cbde4  (260 B)
 *   addPackageToView      @0x4cbee8  (368 B)
 *   initIconView          @0x4cc34c  (916 B)
 *   procSearchPkg         @0x4cc6e0 (1564 B)
 *   initTitleWidgets      @0x4cccfc (1924 B)
 *   loadPkgFromConfig     @0x4cd928 (1520 B)
 *   addOnePackage         @0x4ce008 (1220 B)
 *   toProcSearchPkg       @0x4ce4cc (3584 B)
 *   procIconViewItemClicked @0x4cf2cc (3216 B) */

/* initIconView @0x4cc34c (916 B) — PENDING [skeleton]: the QIconView
 * setup (initUI's tail call). */
void VLPkgBrowser::initIconView()
{
}

void VLPkgBrowser::initTitleWidgets()
{
}

/* addPackageToView @0x4cbee8 (368 B) — INSTRUCTION-LEVEL (round 8e):
 *   pkg = new VLPackage(path)              (@0x4cbf0c — new(76) =
 *                                          sizeof(VLPackage) ✓ +
 *                                          VLPackage::C1)
 *   if (pkg->isValidPkg() != 0) {          (@0x4cbf44 — the error-code
 *       delete pkg; return 0;              semantics: 0 = OK)
 *                                          }
 *   item = new PKGIconViewItem(pkg, m_iconView)
 *                                          (@0x4cbfb0 — new(116) =
 *                                          sizeof(PKGIconViewItem);
 *                                          the QIconViewItem ctor ADDS
 *                                          the item to the view)
 *   m_iconView->ensureItemVisible(item);   (@0x4cbfe4)
 *   return 1; */
int VLPkgBrowser::addPackageToView(const QString& path)
{
    VLPackage* pkg = new VLPackage(path);
    if (pkg->isValidPkg() != 0) {
        delete pkg;
        return 0;
    }
    PKGIconViewItem* item = new PKGIconViewItem(pkg, m_iconView);
    m_iconView->ensureItemVisible(item);
    return 1;
}

/* addOnePackage @0x4ce008 (1220 B) — INSTRUCTION-LEVEL (round 8e):
 * the config-write side (the loadPkgFromConfig counterpart):
 *   if (!addPackageToView(path)) return;   (@0x4ce034 — the [0x644DEC]
 *                                           slot = 0x4cbee8 =
 *                                           addPackageToView; 0 =
 *                                           invalid → return)
 *   count = m_iconView->count();           (@0x4ce070 — INCLUDES the
 *                                           just-added item)
 *   key = QString("PACK%1").arg(count-1, 0, 10)
 *                                          (@0x5cf7b0 — "PACK%1";
 *                                           QString::arg(ulong,
 *                                           fieldwidth = 0, base = 10)
 *                                           — qstring.h:388; the
 *                                           vendor's ulong cast +
 *                                           a3 = 0 + [16] = 10)
 *   m_config.writeEntry(key, path);        (@0x4ce118 — a0 = this+244,
 *                                           a2 = s3 = the path arg)
 *   m_config.writeEntry("PACK_NUM",        (@0x5cf8a0)
 *       QString("%1").arg(count, 0, 10));  (@0x5cf7b4 — "%1"; a2 = s4 =
 *                                           count, NO -1)
 * The three QString temps' cleanup @0x4ce0c4-0x4ce2dc. */
void VLPkgBrowser::addOnePackage(const QString& path)
{
    if (!addPackageToView(path))
        return;
    int count = m_iconView->count();
    QString key = QString("PACK%1").arg((unsigned long)(count - 1), 0, 10);
    m_config.writeEntry(key, path);
    m_config.writeEntry(QString("PACK_NUM"),
                        QString("%1").arg((unsigned long)count, 0, 10));
}

void VLPkgBrowser::loadPkgFromConfig()
{
}

void VLPkgBrowser::procSearchPkg()
{
}

void VLPkgBrowser::toProcSearchPkg()
{
}

/* procLoadPkg @0x4cdf18 (240 B) — INSTRUCTION-LEVEL (round 8e):
 *   loadPkgFromConfig();                   (@0x4cdf3c)
 *   if (m_iconView->count() != 0) {
 *       m_iconView->setCurrentItem(m_iconView->firstItem());
 *                                          (@0x4cdf9c-0x4cfc0 — vtable
 *                                          [137] = QIconView::
 *                                          setCurrentItem via the
 *                                          libqte reloc table)
 *       m_iconView->verticalScrollBar()->setValue(0);
 *                                          (@0x4cdfd0-0x4cdfe8 — the
 *                                          [0x6475A4] stub →
 *                                          QScrollView::
 *                                          verticalScrollBar; the tail
 *                                          slot = QScrollBar::setValue)
 *   } else {
 *       tail procSearchPkg();              (@0x4cdf94)
 *   }
 * The showEvent 50ms auto-populate slot: config → view → select the
 * first package (or search mode when the config is empty). */
void VLPkgBrowser::procLoadPkg()
{
    loadPkgFromConfig();
    if (m_iconView->count() != 0) {
        m_iconView->setCurrentItem(m_iconView->firstItem());
        m_iconView->verticalScrollBar()->setValue(0);
    } else {
        procSearchPkg();
    }
}

/* showEvent @0x4cbde4 (260 B) — CALL-FLOW-LEVEL (round 8c), decoded:
 *   if (m_nested) {                          (@0x4cbe08-0x4cbe14 —
 *                                             the +272 gate)
 *       item = m_iconView->currentItem();    (@0x4cbe1c — QIconView::
 *                                             currentItem)
 *       if (item) {
 *           pkg = (VLPackage*)item->[+112];  (@0x4cbe3c — the
 *                                             PKGIconViewItem's package
 *                                             field @+112 — the
 *                                             PKGIconViewItem class
 *                                             @0x4d01a4 (1148 B) is a
 *                                             later round)
 *           pkg->mountISO();                 (@0x4cbe40)
 *           pkg->parseTagConfig();           (@0x4cbe58)
 *       }
 *       QTimer::singleShot(0, this,
 *                          SLOT(showFileBrowser()));
 *   }                                        (@0x4cbe6c — msec 0,
 *                                             "1showFileBrowser()"
 *                                             @0x5cf7e0)
 *   if (m_iconView->count() == 0)            (@0x4cbe88 — QIconView::
 *     QTimer::singleShot(50, this,             count via the [0x6450A4]
 *     SLOT(procLoadPkg()));                    stub → dynsym; @0x4cbe9c
 *                                             — msec 50, "1procLoadPkg()"
 *                                             @0x5cf7f4 — the empty-view
 *                                             auto-populate)
 *   tail: QWidget::showEvent(e)              (@0x4cbec4 — the [0x645DB8]
 *                                             slot; runtime probe =
 *                                             libqte 0x2eaef8 =
 *                                             QWidget::showEvent — the
 *                                             symbol is absent from the
 *                                             dynsym → the round-5d
 *                                             vtable technique:
 *                                             _ZTV7QWidget slot 77) */
extern const void* nk2_qwVtable[] __asm__("_ZTV7QWidget");
typedef void (*Nk2BaseShowFn)(QWidget*, QShowEvent*);
#define NK2_QW_SHOWEVENT 77   /* QWidget::showEvent slot */

void VLPkgBrowser::showEvent(QShowEvent* e)
{
    if (m_nested) {
        QIconViewItem* item = m_iconView->currentItem();
        if (item) {
            VLPackage* pkg = *(VLPackage**)((char*)item + 112);
            pkg->mountISO();
            pkg->parseTagConfig();
        }
        QTimer::singleShot(0, this, SLOT(showFileBrowser()));
    }
    if (m_iconView->count() == 0)
        QTimer::singleShot(50, this, SLOT(procLoadPkg()));
    ((Nk2BaseShowFn)nk2_qwVtable[2 + NK2_QW_SHOWEVENT])(this, e);
}

void VLPkgBrowser::procIconViewItemClicked(QIconViewItem*)
{
}

#include "vlpkgbrowser.moc"