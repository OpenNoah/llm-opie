/* NK2MessageBox — reconstruction (round 5a, 2026-12-16).
 *
 * See nk2messagebox.h for the full decode documentation (vendor export
 * map, vtable layout, the PLT/resolver scheme, the +16 stack-arg
 * convention, the static family, the common impl, C1).
 *
 * Fidelity levels per method are marked inline. The init/standardIcon/
 * adjustSize/resizeButtons/events/C2/D0/D1 bodies are PENDING — their
 * vendor addresses/sizes are in the header; they light up in the
 * init round (which also reveals the +168 text-widget class and the
 * +172 container's real type).
 */

#include "nk2messagebox.h"

#include <qapplication.h>
#include <qcursor.h>
#include <qevent.h>
#include <qlabel.h>
#include <qpushbutton.h>
#include <qtimer.h>
#include <qstyle.h>
#include <qpalette.h>
#include <stdlib.h>
#include <new>              /* placement new for the embedded QLabel */
#include "nmpushbutton.h"   /* noah-libs/libnm — libnm's NMPushButton  */
#include "resource.h"       /* opie-vendor/library — Resource::loadPixmap */

int NK2MessageBox::s_iCloseTime = 2000; /* vendor .data 0x6442c0 = 0x7d0
                                           (ms) — the auto-close default */

/* nk2public shared pixmap loader @0x4545a4 (2012 B) — forward decl
 * (skeleton body below; init consumes it for "bg_popup_large"). */
QPixmap nk2LoadPixmap(const QString&);
/* The About-Qt text: a file static as in Qt's qmessagebox.cpp
 * (translatedTextAboutQt); the vendor does not export it (2026-12-18). */
static QString* translatedTextAboutQt = 0;

/* The vendor's file-scope statics (2026-12-18), built by this unit's
 * .ctors initialiser 0x43fa00: the nk2public picture directory
 * ($OPIEDIR/pics/np1000/nk2pub/) and the box geometry, corners
 * (57,67)-(261,145) = QRect(57, 67, 205, 79). The picture loader below
 * uses the directory: the earlier constant "/pics/np1000/nk2pub/" came
 * from a qemu probe without OPIEDIR set and dropped the $OPIEDIR prefix. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";
static QRect   s_nk2Rect( 57, 67, 205, 79 );

/* Button label table — vendor .data.rel.ro 0x63c320 (8 entries,
 * indexed by the low 3 bits of a button spec; entry 0 = NULL).
 * Entries 9+ of the vendor table are 32x32 XPM bitmaps (icon art),
 * not labels. */
static const char* const kNk2BtnLabels[8] = {
    0, "OK", "Cancel", "Yes", "No", "Abort", "Retry", "Ignore"
};

/* The about-Qt HTML — vendor .rodata 0x5cb4b0 (the standard Qt about
 * text; %1 ← "2.3.10" @0x5cb5e8 via QString::arg). */
static const char kAboutQtHtml[] =
    "<h3>About Qt</h3><p>This program uses Qt version %1, a "
    "multiplatform C++ GUI toolkit from Trolltech. Qt provides "
    "single-source portability across Windows 95/98/NT4/Me/2000, "
    "Linux, Solaris, HP-UX and many other versions of Unix with "
    "X11.</p><p>See <tt>http://www.trolltech.com/qt/</tt> for more "
    "information.</p>";

/* ------------------------------------------------------------------ */
/* C1 @0x440b34 (704 B) — INSTRUCTION-LEVEL except the init/adjustSize/
 * setIcon(Icon) calls (skeletons). Vendor sequence:
 *   QDialog(parent, name, modal, wflags')  where
 *     wflags' = caption.isEmpty() ? (w & ~0x41) | 0x190 : w | 0x190
 *   (the caption-empty path clears bits 0+6 — vendor window-flag
 *    quirk, reproduced verbatim; @0x440b80 bnez → 0x440d6c/0x440b88)
 *   icon inheritance chain (parent, then QApplication::main_widget):
 *     the vendor validity check [[icon+12]+4] == the patched
 *     QPixmap::isNull() ("!data || data->w == 0", np1501 tree) →
 *     reproduced via isNull(). The vendor calls libqte
 *     QWidget::setIcon directly (devirtualized, [0x646844]); our
 *     class declares NO setIcon(QPixmap) override, so the base
 *     virtual serves vtable slot 31 with identical behaviour.
 *   init(f0, f1, f2);  setCaption(caption);  setText(text);
 *   setIcon((Icon)type);
 *   qApp->processEvents();          [vendor: [0x645710] = &qApp]
 *   adjustSize();
 *   setFixedSize(205, 79);          [@0x440d24 li a1,205 li a2,79]
 *   qApp->processEvents();
 */
NK2MessageBox::NK2MessageBox(const QString& caption, const QString& text,
                             Icon icon, int f0, int f1, int f2,
                             QWidget* parent, const char* name,
                             bool modal, uint wflags)
    : QDialog(parent, name, modal,
              (caption.isEmpty() ? (wflags & ~(uint)WStyle_DialogBorder) : wflags)
              | WStyle_Customize | WStyle_Title | WStyle_SysMenu)
{
    /* Qt 2.3's QMessageBox ctor with the vendor's changes (2026-12-18):
     * the flags drop Qt's WStyle_DialogBorder, and clear it from the
     * caller's flags when the caption is empty (the vendor's mask is
     * ~0x40; ours was ~0x41, which also cleared WType_TopLevel). No
     * member stores here: init() sets them. The tail adds
     * processEvents/adjustSize/setFixedSize(205, 79). */
    if ( parent && parent->icon() && !parent->icon()->isNull() )
        QDialog::setIcon( *parent->icon() );
    else if ( qApp->mainWidget() && qApp->mainWidget()->icon() && !qApp->mainWidget()->icon()->isNull() )
        QDialog::setIcon( *qApp->mainWidget()->icon() );

    init(f0, f1, f2);
    setCaption(caption);
    setText(text);
    setIcon(icon);

    qApp->processEvents();
    adjustSize();              /* [skeleton — @0x43e7b8, 1084 B] */
    setFixedSize(205, 79);
    qApp->processEvents();
}


/* C2 @0x442000 (448 B) — (QWidget*, char const*). ROUND 8af FINDING:
 * the ctor's ONLY caller = the unnamed factory @0x4421c0 (the
 * new(188) + C1 + about-Qt-global setText path @0x442244/0x4422f4 —
 * the "about box" builder) — and THAT factory has NO caller in the
 * binary (no direct call, no GOT slot, no data reference beyond the
 * .eh_frame FDE entries @0x5d9250/0x609a20; not in dynsym) → the
 * about-box feature is DEAD CODE in the shipped binary. The ctor
 * stays (the symtab exports it; the reconstruction keeps the
 * approximate base-only + setText form — harmless, mirrors a dead
 * path). The queue item closes as dead. */
NK2MessageBox::NK2MessageBox(QWidget* parent, const char* name)
    : QDialog(parent, name, TRUE,
              WStyle_Customize | WStyle_DialogBorder | WStyle_Title | WStyle_SysMenu)
{
    /* Qt 2.3's QMessageBox(QWidget*, const char*) verbatim
     * (2026-12-18). Ours called the plain QDialog ctor and then
     * setText(*translatedTextAboutQt) (aboutQt's text) without init(). */
    if ( parent && parent->icon() && !parent->icon()->isNull() )
        QDialog::setIcon( *parent->icon() );
    else if ( qApp->mainWidget() && qApp->mainWidget()->icon() && !qApp->mainWidget()->icon()->isNull() )
        QDialog::setIcon( *qApp->mainWidget()->icon() );

    init( 1, 0, 0 );   /* Qt: init( Ok, 0, 0 ) — Ok = 1 */
}


/* The Qt logo, Qt 2.3's qtlogo_xpm verbatim (vendor .data.rel.ro
 * 0x5CD9D8, 68 strings, identical). */
static const char * const qtlogo_xpm[] = {
/* width height ncolors chars_per_pixel */
"50 50 17 1",
/* colors */
"  c #000000",
". c #495808",
"X c #2A3304",
"o c #242B04",
"O c #030401",
"+ c #9EC011",
"@ c #93B310",
"# c #748E0C",
"$ c #A2C511",
"% c #8BA90E",
"& c #99BA10",
"* c #060701",
"= c #181D02",
"- c #212804",
"; c #61770A",
": c #0B0D01",
"/ c None",
/* pixels */
"/$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$/",
"$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$",
"$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$",
"$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$",
"$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$",
"$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$",
"$$$$$$$$$$$$$$$$$$$$$$$+++$$$$$$$$$$$$$$$$$$$$$$$$",
"$$$$$$$$$$$$$$$$$$$@;.o=::=o.;@$$$$$$$$$$$$$$$$$$$",
"$$$$$$$$$$$$$$$$+#X*         **X#+$$$$$$$$$$$$$$$$",
"$$$$$$$$$$$$$$$#oO*         O  **o#+$$$$$$$$$$$$$$",
"$$$$$$$$$$$$$&.* OO              O*.&$$$$$$$$$$$$$",
"$$$$$$$$$$$$@XOO            * OO    X&$$$$$$$$$$$$",
"$$$$$$$$$$$@XO OO  O  **:::OOO OOO   X@$$$$$$$$$$$",
"$$$$$$$$$$&XO      O-;#@++@%.oOO      X&$$$$$$$$$$",
"$$$$$$$$$$.O  :  *-#+$$$$$$$$+#- : O O*.$$$$$$$$$$",
"$$$$$$$$$#*OO  O*.&$$$$$$$$$$$$+.OOOO **#$$$$$$$$$",
"$$$$$$$$+-OO O *;$$$$$$$$$$$&$$$$;*     o+$$$$$$$$",
"$$$$$$$$#O*  O .+$$$$$$$$$$@X;$$$+.O    *#$$$$$$$$",
"$$$$$$$$X*    -&$$$$$$$$$$@- :;$$$&-    OX$$$$$$$$",
"$$$$$$$@*O  *O#$$$$$$$$$$@oOO**;$$$#    O*%$$$$$$$",
"$$$$$$$;     -+$$$$$$$$$@o O OO ;+$$-O   *;$$$$$$$",
"$$$$$$$.     ;$$$$$$$$$@-OO OO  X&$$;O    .$$$$$$$",
"$$$$$$$o    *#$$$$$$$$@o  O O O-@$$$#O   *o$$$$$$$",
"$$$$$$+=    *@$$$$$$$@o* OO   -@$$$$&:    =$$$$$$$",
"$$$$$$+:    :+$$$$$$@-      *-@$$$$$$:    :+$$$$$$",
"$$$$$$+:    :+$$$$$@o* O    *-@$$$$$$:    :+$$$$$$",
"$$$$$$$=    :@$$$$@o*OOO      -@$$$$@:    =+$$$$$$",
"$$$$$$$-    O%$$$@o* O O    O O-@$$$#*   OX$$$$$$$",
"$$$$$$$. O *O;$$&o O*O* *O      -@$$;    O.$$$$$$$",
"$$$$$$$;*   Oo+$$;O*O:OO--      Oo@+=    *;$$$$$$$",
"$$$$$$$@*  O O#$$$;*OOOo@@-O     Oo;O*  **@$$$$$$$",
"$$$$$$$$X* OOO-+$$$;O o@$$@-    O O     OX$$$$$$$$",
"$$$$$$$$#*  * O.$$$$;X@$$$$@-O O        O#$$$$$$$$",
"$$$$$$$$+oO O OO.+$$+&$$$$$$@-O         o+$$$$$$$$",
"$$$$$$$$$#*    **.&$$$$$$$$$$@o      OO:#$$$$$$$$$",
"$$$$$$$$$+.   O* O-#+$$$$$$$$+;O    OOO:@$$$$$$$$$",
"$$$$$$$$$$&X  *O    -;#@++@#;=O    O    -@$$$$$$$$",
"$$$$$$$$$$$&X O     O*O::::O      OO    Oo@$$$$$$$",
"$$$$$$$$$$$$@XOO                  OO    O*X+$$$$$$",
"$$$$$$$$$$$$$&.*       **  O      ::    *:#$$$$$$$",
"$$$$$$$$$$$$$$$#o*OO       O    Oo#@-OOO=#$$$$$$$$",
"$$$$$$$$$$$$$$$$+#X:* *     O**X#+$$@-*:#$$$$$$$$$",
"$$$$$$$$$$$$$$$$$$$%;.o=::=o.#@$$$$$$@X#$$$$$$$$$$",
"$$$$$$$$$$$$$$$$$$$$$$$$+++$$$$$$$$$$$+$$$$$$$$$$$",
"$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$",
"$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$",
"$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$",
"$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$",
"$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$",
"/$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$/",
};

/* Uncalled (no caller, so no dynamic symbol; the name is Qt's): Qt 2.3's
 * QMessageBox::aboutQt on NK2MessageBox, the C2 constructor's only
 * caller (np1380 0x43F4C0, 2444 B; VLE skipped it as dead). The local
 * caption copy is unused, as in Qt. */
void NK2MessageBox::aboutQt(QWidget* parent, const QString& caption)
{
    QString c = caption;
    if ( c.isNull() )
        c = "About Qt";
    NK2MessageBox *mb = new NK2MessageBox( parent, "about qt" );
    mb->setCaption( caption.isNull()?QString::fromLatin1("About Qt"):caption );
    mb->setText( *translatedTextAboutQt );
    QPixmap pm;
    QImage logo( (const char **)qtlogo_xpm);
    if ( qGray(mb->palette().active().text().rgb()) >
         qGray(mb->palette().active().base().rgb()) )
    {
        // light on dark, adjust some colors
        logo.setColor( 0,0xFFffffff);
        logo.setColor( 1,0xFF666666);
        logo.setColor( 2,0xFFcccc66);
        logo.setColor( 4,0xFFcccccc);
        logo.setColor( 6,0xFFffff66);
        logo.setColor( 7,0xFF999999);
        logo.setColor( 8,0xFF3333FF);
        logo.setColor( 9,0xFFffff33);
        logo.setColor(11,0xFFcccc99);
    }
    if ( pm.convertFromImage( logo ) )
        mb->setIconPixmap( pm );
    mb->setButtonText( 0, tr("OK") );
    if ( mb->m_buttons && mb->m_buttons->widgets[0] ) {
        mb->m_buttons->widgets[0]->setAutoDefault( TRUE );
        mb->m_buttons->widgets[0]->setFocusPolicy( QWidget::StrongFocus );
        mb->m_buttons->widgets[0]->setDefault( TRUE );
        mb->m_buttons->widgets[0]->setFocus();
    }
    mb->exec();
}


/* D1 @0x43f210 (188 B) — INSTRUCTION-LEVEL (round 5d). Vendor:
 *   vtable reset ([this] = _ZTV+8, [this+36] = _ZTV+432
 *   @0x43f230-0x43f24c — compiler-generated);
 *   if ([this+172]) { QLabel::~QLabel(container+8) — the delay-slot
 *     addiu a0,s0,8 @0x43f25c verified; operator delete(container)
 *     @0x43f268-274); }
 *   tail QDialog::~QDialog (@0x43f280 — compiler-generated).
 * D0 @0x43f140 (208 B) = D1 + operator delete(this) — the compiler's
 * deleting dtor. m_buttons is a raw pointer → no automatic member
 * destruction; the explicit ~QLabel + delete below is the whole
 * vendor body. */
NK2MessageBox::~NK2MessageBox()
{
    delete m_buttons;    /* Qt's ~QMessageBox: delete mbd (2026-12-18; the
                          * old form also nulled the pointer, which the
                          * vendor does not) */
}

/* ------------------------------------------------------------------ */
/* setText @0x43e2f4 (32 B) — INSTRUCTION-LEVEL:
 *     a0 = [this+168]; tail [[a0]]->vtable[113](text)
 * i.e. m_textWidget->vtable[113](text). Slot 113 of the QLabel vtable
 * = QLabel::setText(QString const&) (verified vs libqte _ZTV6QLabel
 * relocs @0x52be0c) — QLabel::setText IS virtual in this build, so
 * the tail == a plain virtual call. */
void NK2MessageBox::setText(const QString& text)
{
    /* Qt 2.3's QMessageBox::setText verbatim (2026-12-18; Ghidra) */
    m_textWidget->setText( text );
}


/* setIconPixmap @0x43e624 (80 B) — INSTRUCTION-LEVEL:
 *   QLabel::setPixmap([this+172]+8, pm)  — the vendor's direct call
 *     into libqte's QLabel::setPixmap (@0x43e644 lw a0,172(a0) +
 *     the delay-slot addiu a0,a0,8 @0x43e654 — the EMBEDDED icon
 *     label at container+8; resolved via the [0x646100] slot probe:
 *     libqte 0x323998 = QLabel::setPixmap);
 *   [container+4] = 0  (@0x43e660 — the flag4 field).
 * DEVIATION: the vendor has no null guard; ours returns early when
 * init hasn't run (defensive). */
void NK2MessageBox::setIconPixmap(const QPixmap& pixmap)
{
    /* Qt 2.3's QMessageBox::setIconPixmap verbatim (2026-12-18; Ghidra) */
    m_buttons->iconLabel.setPixmap(pixmap);
    m_buttons->flag4 = NoIcon;
}


/* setIcon(Icon) @0x43f8f8 (212 B) — INSTRUCTION-LEVEL:
 *   QStyle* st = style();                       (@0x43f91c)
 *   setIconPixmap(standardIcon(icon, [st+36]))  (@0x43f934-0x43f958 —
 *     [st+36] = QStyle's gs field (qstyle.h:61, the GUIStyle the
 *     conversion operator yields); QPixmap dtor after) */
void NK2MessageBox::setIcon(const QPixmap& pm)
{
    /* @0x43e608 (28 B): the pure tail (jr — the vendor: gp setup +
     * lw t9,[0x646844] + jr t9) to QWidget::setIcon(QPixmap const&) —
     * the §9c-resolved import (round 8eS — §38dz mapping). The virtual
     * override reproduces the vendor's vtable-slot-31 surface; the
     * behaviour is the base's (identical). */
    QWidget::setIcon(pm);
}

void NK2MessageBox::setIcon(Icon icon)
{
    /* Qt 2.3's QMessageBox::setIcon verbatim (2026-12-18; Ghidra):
     * ours did not store mbd->icon (flag4). */
    setIconPixmap( standardIcon(icon, style()) );
    m_buttons->flag4 = icon;
}


/* ------------------------------------------------------------------ */
/* standardIcon(Icon, Qt::GUIStyle) @0x43f308 (1520 B) —
 * CALL-FLOW-LEVEL (round 5c). Vendor structure:
 *
 *   Icon dispatch (@0x43f340-0x43f354): 2 → XPM array @0x63C3DC
 *   (32x32, None/yellow #ffff00/black #999999/gray — the warning
 *   badge), 3 → @0x63C470 (32x32, None/gray/red #ff0000/white — the
 *   red error disc), 1 → @0x63C33C, else → QPixmap() empty.
 *
 *   [Corrected 2026-12-20: the paragraph below is a misreading. The
 *   vendor's base is 0x63C344 (addiu s0,v0,-15548 @0x43F4C0), the real
 *   information XPM; the vendor shows the icon and so does ours now.]
 *   VENDOR DATA BUG (documented, reproduced): the Icon-1 base
 *   @0x63C33C points at the LABEL TABLE's last entry — the array
 *   there is {"Ignore", NULL}, one line of nothing. The real
 *   5-colour 32x32 XPM (black/gray/white/blue — the information
 *   art) starts 8 bytes later @0x63C344. QImage's XPM parser fails
 *   on the "Ignore" header → standardIcon(Icon 1) returns an EMPTY
 *   pixmap in the vendor binary. The reconstruction reproduces the
 *   vendor's base (kNk2Icon1Xpm = {"Ignore"}) so the behaviour —
 *   information boxes without icons — matches.
 *
 *   The XPM arrays in the vendor are contiguous runs in
 *   .data.rel.ro (the parser consumes header + colour lines +
 *   width*height rows and ignores the trailing strings — the runs
 *   continue into the app's toolbar names: xianquan0/1, citie0/1,
 *   add/edit/delete, 添加/编辑/删除/变量编辑器/... GBK labels).
 *
 *   Style dispatch (@0x43f3d4): style == 4 → the PALETTE path
 *   (@0x43f4c4: QApplication::palette(0) → QColorGroup copy from
 *   the palette's +28 group → per-icon recolour with EIGHT
 *   QImage::warningIndexRange("setColor", i) guards (@0x43f668-
 *   0x43f814) mapping the XPM colour indices onto the app palette —
 *   the per-index colour selection is PENDING (documented).
 *   Any other style → the SCALE path (@0x43f3dc):
 *     avail = qt_maxWindowRect.w - qt_maxWindowRect.x + 1
 *             (the vendor reads [obj+0] = x and [obj+8] = w of the
 *             libqte global QRect qt_maxWindowRect @0x5435d0 —
 *             [0x647610] = &qt_maxWindowRect, resolver-filled;
 *             runtime probe at main: QRect(0,0,-1,-1) pre-screen)
 *     if (avail < image.width * 8)          (@0x43f3fc slt)
 *         image = image.smoothScale(avail >> 3, avail >> 3);
 *                                             (@0x43f408-0x43f41c —
 *                                              square, 1/8 of avail)
 *   then QPixmap::convertFromImage(image, AutoColor = 0)
 *   (@0x43f458-0x43f468).
 */
extern QRect qt_maxWindowRect;   /* libqte global (QRect @0x5435d0) */

static const char* kNk2Icon2Xpm[] = {
    "32 32 4 1",
    ". c None",
    "a c #ffff00",
    "* c #000000",
    "b c #999999",
    ".............***................",
    "............*aaa*...............",
    "...........*aaaaa*b.............",
    "...........*aaaaa*bb............",
    "..........*aaaaaaa*bb...........",
    "..........*aaaaaaa*bb...........",
    ".........*aaaaaaaaa*bb..........",
    ".........*aaaaaaaaa*bb..........",
    "........*aaaaaaaaaaa*bb.........",
    "........*aaaa***aaaa*bb.........",
    ".......*aaaa*****aaaa*bb........",
    ".......*aaaa*****aaaa*bb........",
    "......*aaaaa*****aaaaa*bb.......",
    "......*aaaaa*****aaaaa*bb.......",
    ".....*aaaaaa*****aaaaaa*bb......",
    ".....*aaaaaa*****aaaaaa*bb......",
    "....*aaaaaaaa***aaaaaaaa*bb.....",
    "....*aaaaaaaa***aaaaaaaa*bb.....",
    "...*aaaaaaaaa***aaaaaaaaa*bb....",
    "...*aaaaaaaaaa*aaaaaaaaaa*bb....",
    "..*aaaaaaaaaaa*aaaaaaaaaaa*bb...",
    "..*aaaaaaaaaaaaaaaaaaaaaaa*bb...",
    ".*aaaaaaaaaaaa**aaaaaaaaaaa*bb..",
    ".*aaaaaaaaaaa****aaaaaaaaaa*bb..",
    "*aaaaaaaaaaaa****aaaaaaaaaaa*bb.",
    "*aaaaaaaaaaaaa**aaaaaaaaaaaa*bb.",
    "*aaaaaaaaaaaaaaaaaaaaaaaaaaa*bbb",
    "*aaaaaaaaaaaaaaaaaaaaaaaaaaa*bbb",
    ".*aaaaaaaaaaaaaaaaaaaaaaaaa*bbbb",
    "..*************************bbbbb",
    "....bbbbbbbbbbbbbbbbbbbbbbbbbbb.",
    ".....bbbbbbbbbbbbbbbbbbbbbbbbb..",
};

static const char* kNk2Icon3Xpm[] = {
    "32 32 4 1",
    ". c None",
    "a c #999999",
    "* c #ff0000",
    "b c #ffffff",
    "...........********.............",
    ".........************...........",
    ".......****************.........",
    "......******************........",
    ".....********************a......",
    "....**********************a.....",
    "...************************a....",
    "..*******b**********b*******a...",
    "..******bbb********bbb******a...",
    ".******bbbbb******bbbbb******a..",
    ".*******bbbbb****bbbbb*******a..",
    "*********bbbbb**bbbbb*********a.",
    "**********bbbbbbbbbb**********a.",
    "***********bbbbbbbb***********aa",
    "************bbbbbb************aa",
    "************bbbbbb************aa",
    "***********bbbbbbbb***********aa",
    "**********bbbbbbbbbb**********aa",
    "*********bbbbb**bbbbb*********aa",
    ".*******bbbbb****bbbbb*******aa.",
    ".******bbbbb******bbbbb******aa.",
    "..******bbb********bbb******aaa.",
    "..*******b**********b*******aa..",
    "...************************aaa..",
    "....**********************aaa...",
    "....a********************aaa....",
    ".....a******************aaa.....",
    "......a****************aaa......",
    ".......aa************aaaa.......",
    ".........aa********aaaaa........",
    "...........aaaaaaaaaaa..........",
    ".............aaaaaaa............",
};


/* vendor @0x63C344: Qt 2.3's information XPM (32x32, 5 colours).
 * standardIcon loads it with addiu s0,v0,-15548 @0x43F4C0 (GOT page
 * 0x640000 - 0x3CBC = 0x63C344). Corrected 2026-12-20: this was
 * {"Ignore"} (the label-table entry 8 bytes earlier, 0x63C33C), so our
 * information boxes had no icon. */
static const char* kNk2Icon1Xpm[] = {
    "32 32 5 1",
    ". c None",
    "c c #000000",
    "* c #999999",
    "a c #ffffff",
    "b c #0000ff",
    "...........********.............",
    "........***aaaaaaaa***..........",
    "......**aaaaaaaaaaaaaa**........",
    ".....*aaaaaaaaaaaaaaaaaa*.......",
    "....*aaaaaaaabbbbaaaaaaaac......",
    "...*aaaaaaaabbbbbbaaaaaaaac.....",
    "..*aaaaaaaaabbbbbbaaaaaaaaac....",
    ".*aaaaaaaaaaabbbbaaaaaaaaaaac...",
    ".*aaaaaaaaaaaaaaaaaaaaaaaaaac*..",
    "*aaaaaaaaaaaaaaaaaaaaaaaaaaaac*.",
    "*aaaaaaaaaabbbbbbbaaaaaaaaaaac*.",
    "*aaaaaaaaaaaabbbbbaaaaaaaaaaac**",
    "*aaaaaaaaaaaabbbbbaaaaaaaaaaac**",
    "*aaaaaaaaaaaabbbbbaaaaaaaaaaac**",
    "*aaaaaaaaaaaabbbbbaaaaaaaaaaac**",
    "*aaaaaaaaaaaabbbbbaaaaaaaaaaac**",
    ".*aaaaaaaaaaabbbbbaaaaaaaaaac***",
    ".*aaaaaaaaaaabbbbbaaaaaaaaaac***",
    "..*aaaaaaaaaabbbbbaaaaaaaaac***.",
    "...caaaaaaabbbbbbbbbaaaaaac****.",
    "....caaaaaaaaaaaaaaaaaaaac****..",
    ".....caaaaaaaaaaaaaaaaaac****...",
    "......ccaaaaaaaaaaaaaacc****....",
    ".......*cccaaaaaaaaccc*****.....",
    "........***cccaaaac*******......",
    "..........****caaac*****........",
    ".............*caaac**...........",
    "...............caac**...........",
    "................cac**...........",
    ".................cc**...........",
    "..................***...........",
    "...................**...........",
};

QPixmap NK2MessageBox::standardIcon(Icon icon, Qt::GUIStyle style)
{
    /* Qt 2.3's QMessageBox::standardIcon with the _WS_QWS_ scale step,
     * verbatim (2026-12-18, checked with Ghidra). The old form skipped
     * the scale step in Motif style and used width() - x() + 1 as the
     * available width. */
    const char * const * xpm_data;
    switch ( icon ) {
    case IconInformation:
        xpm_data = kNk2Icon1Xpm;         /* 0x63C344 */
        break;
    case IconWarning:
        xpm_data = kNk2Icon2Xpm;         /* 0x63C3DC */
        break;
    case IconError:
        xpm_data = kNk2Icon3Xpm;         /* 0x63C470 */
        break;
    default:
        xpm_data = 0;
    }
    QPixmap pm;
    if ( xpm_data ) {
        QImage image( (const char **) xpm_data);
        if ( style == MotifStyle ) {
            // All that color looks ugly in Motif
            QColorGroup g = QApplication::palette().normal();
            switch ( icon ) {
            case IconInformation:
                image.setColor( 2, 0xff000000 | g.dark().rgb() );
                image.setColor( 3, 0xff000000 | g.base().rgb() );
                image.setColor( 4, 0xff000000 | g.text().rgb() );
                break;
            case IconWarning:
                image.setColor( 1, 0xff000000 | g.base().rgb() );
                image.setColor( 2, 0xff000000 | g.text().rgb() );
                image.setColor( 3, 0xff000000 | g.dark().rgb() );
                break;
            case IconError:
                image.setColor( 1, 0xff000000 | g.dark().rgb() );
                image.setColor( 2, 0xff000000 | g.text().rgb() );
                image.setColor( 3, 0xff000000 | g.base().rgb() );
                break;
            default:
                break; // Can't happen
            }
        }
        // check displaysize, if smaller than say, 8 times current image width,
        // than the 'icon' should be smaller as the text is more important.
        extern Q_EXPORT QRect qt_maxWindowRect;
        if ((image.width() << 3) > qt_maxWindowRect.width()) {
            image = image.smoothScale(qt_maxWindowRect.width() >> 3, qt_maxWindowRect.width() >> 3);
        }
        pm.convertFromImage(image);
    }
    return pm;
}

/* ------------------------------------------------------------------ */
/* init(int, int, int) @0x43fd50 (3556 B) — decoded in full 2026-12-18.
 * It is Qt 2.3.10's QMessageBox::init (src/dialogs/qmessagebox.cpp) with
 * the vendor's changes:
 *  - no "no buttons → add an Ok button" substitution for button 0;
 *  - each button gets the "np1000/system/calibrate" pixmap as its
 *    background (virtual setBackgroundPixmap) and ParentOrigin;
 *  - after the propagation calls: ParentOrigin on the text and icon
 *    labels, a white-foreground palette, setGeometry(s_nk2Rect),
 *    NoBackground, the "bg_popup_large" background, three
 *    processEvents();
 *  - auto-close: only with s_iCloseTime > 0 and fewer than 2 buttons,
 *    m_b184 = 1 and a singleShot(s_iCloseTime, close()); otherwise 0.
 * Behaviour fixes against the previous reconstruction: setDefault /
 * setFocus / setAutoDefault / StrongFocus on the buttons, the button
 * pixmaps, the geometry, the full validation (invalid specifier, "button
 * %d defined but not button %d"), the About-Qt text, and the auto-close
 * rule (ours armed the timer for any button count and stored the count).
 * CHECK_PTR is the vendor's: an unconditional qt_check_pointer with the
 * vendor source path and line. */
#define NK2_CHECK_PTR(p, line) \
    qt_check_pointer((p) == 0, "../nk2public/src/nk2messagebox.cpp", line)

void NK2MessageBox::init(int button0, int button1, int button2)
{
    if (!translatedTextAboutQt) {
        translatedTextAboutQt = new QString;
        *translatedTextAboutQt = tr(kAboutQtHtml).arg(QT_VERSION_STR);
    }
    m_textWidget = new QLabel(this, "text");
    NK2_CHECK_PTR(m_textWidget, 729);
    m_textWidget->setAlignment(AlignLeft | AlignVCenter | WordBreak);   /* 1057 */

    if ((button2 && !button1) || (button1 && !button0)) {
        qWarning("NK2MessageBox: Inconsistent button parameters");
        button0 = button1 = button2 = 0;
    }
    m_buttons = new Nk2BtnCont(this);
    NK2_CHECK_PTR(m_buttons, 747);
    m_buttons->count = 0;
    m_buttons->specs[0] = button0;
    m_buttons->specs[1] = button1;
    m_buttons->specs[2] = button2;
    m_buttons->defIndex = -1;
    m_buttons->escIndex = -1;
    int i;
    for (i = 0; i < 3; i++) {
        int b = m_buttons->specs[i];
        if (b & 0x100) {               /* Default */
            if (m_buttons->defIndex >= 0)
                qWarning("NK2MessageBox: There can be at most one "
                         "default button");
            else
                m_buttons->defIndex = i;
        }
        if (b & 0x200) {               /* Escape */
            if (m_buttons->escIndex >= 0)
                qWarning("NK2MessageBox: There can be at most one "
                         "escape button");
            else
                m_buttons->escIndex = i;
        }
        b &= 7;                        /* ButtonMask */
        if (b == 0) {
            /* (vendor: no Ok substitution for button 0) */
        } else if (b < 0 || b > 7) {   /* LastButton */
            qWarning("NK2MessageBox: Invalid button specifier");
            b = 1;                     /* Ok */
        } else {
            if (i > 0 && m_buttons->specs[i-1] == 0) {
                qWarning("NK2MessageBox: Inconsistent button parameters; "
                         "button %d defined but not button %d",
                         i+1, i);
                b = 0;
            }
        }
        m_buttons->specs[i] = b;
        if (b)
            m_buttons->count++;
    }
    for (i = 0; i < 3; i++) {
        if (i >= m_buttons->count) {
            m_buttons->widgets[i] = 0;
        } else {
            QCString buttonName;
            buttonName.sprintf("button%d", i+1);
            m_buttons->widgets[i] = new NMPushButton(
                tr(kNk2BtnLabels[m_buttons->specs[i]]),
                this, buttonName, 0);
            QPixmap pm = Resource::loadPixmap("np1000/system/calibrate");
            /* Qt's form: mbd->pb[i] re-read for each call (2026-12-18) */
            m_buttons->widgets[i]->setBackgroundPixmap(pm);
            m_buttons->widgets[i]->setBackgroundOrigin(QWidget::ParentOrigin);
            if ( m_buttons->defIndex == i ) {
                m_buttons->widgets[i]->setDefault( TRUE );
                m_buttons->widgets[i]->setFocus();
            }
            m_buttons->widgets[i]->setAutoDefault( TRUE );
            m_buttons->widgets[i]->setFocusPolicy( QWidget::StrongFocus );
            connect( m_buttons->widgets[i], SIGNAL(clicked()), SLOT(buttonClicked()) );
        }
    }
    resizeButtons();
    m_w176 = m_w180 = 0;               /* Qt: reserved1 = reserved2 = 0 (+176/+180) */
    setFontPropagation(SameFont);
    setPalettePropagation(SamePalette);
    m_textWidget->setBackgroundOrigin(QWidget::ParentOrigin);
    m_buttons->iconLabel.setBackgroundOrigin(QWidget::ParentOrigin);
    QPalette pal(palette());
    pal.setColor(QColorGroup::Foreground, Qt::white);
    setPalette(pal);
    setGeometry(s_nk2Rect);
    qApp->processEvents();
    setBackgroundMode(NoBackground);
    qApp->processEvents();
    setBackgroundPixmap(nk2LoadPixmap(QString("bg_popup_large")));
    qApp->processEvents();
    if (s_iCloseTime > 0 && m_buttons->count < 2) {
        m_b184 = 1;
        QTimer::singleShot(s_iCloseTime, this, SLOT(close()));
    } else {
        m_b184 = 0;
    }
}

/* resizeButtons @0x43e674 (324 B) -- re-read 2026-12-18 (was APPROXIMATE):
 *   QSize s(0,0) on the stack (sp+24/28). For each button: sizeHint()
 *   (vtable +208); s.width = max(s.width, hint.width); s.height = 22 is
 *   stored INSIDE the loop (0x43e710), so with no buttons the height stays 0.
 *   After the loop, `slti a2,45` + `li a2,45`: a MINIMUM width of 45 (the old
 *   reading "if (maxW == 0) maxW = 45" kept narrower buttons narrow).
 *   btnWidth/btnHeight = s, then QPushButton::resize(const QSize &)
 *   (imported _ZN11QPushButton6resizeERK5QSize) on each button.
 *   m_buttons is re-read on every loop test, and there is no null guard
 *   (init always creates the container first).
 */
void NK2MessageBox::resizeButtons()
{
    /* Qt 2.3's QMessageBox::resizeButtons, _WS_QWS_ branch, with the
     * vendor's change: the height is the constant 22, not the max
     * sizeHint height (2026-12-18). */
    int i;
    QSize maxSize( 0, 0 );
    for ( i=0; i<m_buttons->count; i++ ) {
        QSize s = m_buttons->widgets[i]->sizeHint();
        maxSize.setWidth(  QMAX(maxSize.width(), s.width()) );
        maxSize.setHeight( 22 );
    }
    // small buttons hard to hit with stylus
    maxSize.setWidth( QMAX(maxSize.width(), 45) );
    m_buttons->buttonSize = maxSize;
    for ( i=0; i<m_buttons->count; i++ )
        m_buttons->widgets[i]->resize( maxSize );
}

/* nk2public shared pixmap loader @0x4545a4 (2012 B) —
 * CALL-FLOW-LEVEL (round 5f). Structure decoded:
 *   pm = QPixmap(name)                       (@0x4545f4, format 0,
 *                                             ColorMode Auto — the
 *                                             sret IS the return
 *                                             buffer)
 *   if (pm has data && data->w) return pm    (@0x454604-0x45461c:
 *                                             [pm+12] = data, [data+4]
 *                                             = w — the isNull pair;
 *                                             valid → 0x4547c0 → 0x454968
 *                                             return)
 *   s = PREFIX + name; s += ".png"           (@0x454624-0x45469c —
 *                                             fromLatin1(".png")
 *                                             @0x5cf500)
 *   pm.load(s) → valid → return              (@0x45479c)
 *   s = PREFIX + name; s += ".bmp"           (@0x4547d8-0x454850 —
 *                                             fromLatin1(".bmp")
 *                                             @0x5d1928)
 *   pm.load(s); return pm                    (@0x454950)
 * PREFIX = the QString global at vendor .bss 0x647a70 (ctor-
 * initialized; runtime probe: UCS-2 "/pics/np1000/nk2pub/", len 20 —
 * the nk2public pixmap directory). */

QPixmap nk2LoadPixmap(const QString& name)
{
    /* (2026-12-18) one local reassigned per extension, as in the vendor;
     * load()'s result is ignored, isNull() decides. */
    QString file = name;
    QPixmap pm(file);
    if (pm.isNull()) {
        file = s_nk2PicDir + name + ".png";
        pm.load(file, 0, QPixmap::Auto);
    }
    if (pm.isNull()) {     /* a second, separate test (vendor block order) */
        file = s_nk2PicDir + name + ".bmp";
        pm.load(file, 0, QPixmap::Auto);
    }
    return pm;
}

/* adjustSize @0x43e7b8 (1084 B) — PENDING [skeleton, virtual
 * override]. Structure decoded (round 5f): a text-metric + style-
 * metric size calculator — the text label's measurement
 * (@0x43e818-0x43e850: [box+168] + its +76/+8/+4 size fields),
 * QStyle::buttonDefaultIndicatorWidth() (@0x43e888), a style-number
 * check (v1 == 4 → s5 = 7, @0x43e8d8-0x43e8e4), the container's
 * contribution (@0x43e8ec), width arithmetic s3 = s0*3 + s3 + s2
 * (@0x43e8fc-0x43e908), then TWO QDialog::resize(QSize) calls
 * (@0x43e9e0/0x43ea94) and QApplication::sendPostedEvents(0, ...)
 * (@0x43eaac — flush). BEHAVIOURALLY ABSORBED: C1 pins the result
 * with setFixedSize(205, 79) immediately after adjustSize() — the
 * box is always fixed-size, so the skeleton cannot change any
 * observable outcome. resizeEvent @0x43ed54 (804 B) is the same
 * machinery for live resizes — likewise pending (the box never
 * resizes: setFixedSize). */
void NK2MessageBox::adjustSize()
{
    /* Qt 2.3's QMessageBox::adjustSize, _WS_QWS_ branch, verbatim
     * (2026-12-18, from Ghidra's decompile of @0x43e7b8 — was a
     * skeleton). label = m_textWidget, mbd = m_buttons, numButtons =
     * count, buttonSize = (btnWidth, btnHeight). */
    if ( !testWState(WState_Polished) )
        polish();
    resizeButtons();
    m_textWidget->adjustSize();
    QSize labelSize( m_textWidget->size() );
    int n  = m_buttons->count;
    int bw = m_buttons->buttonSize.width();
    int bh = m_buttons->buttonSize.height();
    int border = bh/3 - style().buttonDefaultIndicatorWidth();
    if ( border <= 0 )
        border = 6;
    int btn_spacing = 7;
    if ( style() == MotifStyle )
        btn_spacing = border;
    int buttons = m_buttons->count * bw + (n-1) * btn_spacing;
    int h = bh;
    if ( labelSize.height() )
        h += labelSize.height() + 3*border;
    else
        h += 2*border;
    int lmargin = 0;
    if ( m_buttons->iconLabel.pixmap() && m_buttons->iconLabel.pixmap()->width() )  {
        m_buttons->iconLabel.adjustSize();
        lmargin += m_buttons->iconLabel.width() + border;
        if ( h < m_buttons->iconLabel.height() + 3*border + bh )
            h = m_buttons->iconLabel.height() + 3*border + bh;
    }
    int w = QMAX( buttons, labelSize.width() + lmargin ) + 2*border;

    extern Q_EXPORT QRect qt_maxWindowRect;
    QSize s( w, h );
    s = s.boundedTo( qt_maxWindowRect.size() );
    if ( s.width() < w && m_textWidget->sizePolicy().hasHeightForWidth() ) {
        resize( s );
        QApplication::sendPostedEvents( this, QEvent::Resize );
        s.rheight() += m_textWidget->heightForWidth( m_textWidget->width() ) - m_textWidget->height();
        s = s.boundedTo( qt_maxWindowRect.size() );
    }
    resize( s );
    setMinimumSize( size() );
}


/* ------------------------------------------------------------------ */
/* indexOf(int) const @0x43e290 (100 B) — INSTRUCTION-LEVEL.
 * Vendor: scan ids[] for the slot whose value == the argument; the
 * first slot is checked before the loop (a0 starts at 1 after the
 * delay-slot increment — the scan covers 0..count-1 exactly once);
 * not-found → -1. The container may be 0 (init skeleton) → guard. */
int NK2MessageBox::indexOf(int button) const
{
    /* Qt 2.3's QMessageBox::indexOf verbatim (2026-12-18; Ghidra) */
    int index = -1;
    for ( int i=0; i<m_buttons->count; i++ ) {
        if ( m_buttons->specs[i] == button ) {
            index = i;
            break;
        }
    }
    return index;
}


/* setButtonText(int, QString const&) @0x43ebf4 (164 B) —
 * IDENTICAL (2026-12-18).
 * Vendor: i = indexOf(n); if (i < 0) return;
 *         w = [container + 264 + 4*i]  (widgets[i]);
 *         if (!w) return;
 *         w->setText(text);   (vptr+400 = QButton::setText)
 *         tail resizeButtons(); */
void NK2MessageBox::setButtonText(int n, const QString& text)
{
    int i = indexOf(n);
    if (i < 0)
        return;
    /* vendor 0x43ec30 (2026-12-18): vptr+400 = vtable entry 408 =
     * QButton::setText; no container null check, and a missing widget
     * returns without resizeButtons(). Ours never set the text. */
    QPushButton* btn = (QPushButton*) m_buttons->widgets[i];
    if (btn == 0)
        return;
    btn->setText(text);
    resizeButtons();
}

/* ------------------------------------------------------------------ */
/* buttonClicked() @0x43e33c (120 B) — INSTRUCTION-LEVEL (slot).
 * Vendor: clicked = [this+32] (the base-region field holding the
 * clicked widget — set by the events round); scan widgets[i] for
 * clicked; id = ids[i] of the match (0 when none); tail
 * this->vtable[100](id) = QDialog::done(id) → ends the modal exec()
 * with the button's id as result. The vendor's loop double-increments
 * its counter in a delay slot (vestigial); semantics pinned as
 * "last matching id, else 0". */
void NK2MessageBox::buttonClicked()
{
    /* Qt 2.3's QMessageBox::buttonClicked verbatim (2026-12-18; Ghidra) */
    int reply = 0;
    const QObject *s = sender();
    for ( int i=0; i<m_buttons->count; i++ ) {
        if ( m_buttons->widgets[i] == s )
            reply = m_buttons->specs[i];
    }
    done( reply );
}


/* Uncalled in VLO (no caller, so no dynamic symbol): Qt 2.3's icon(),
 * iconPixmap(), buttonText() and text() (np1380 0x43B614/0x43B628,
 * 20 B; 0x43B6D4, 188 B; 0x43B790, 72 B), and an empty member at
 * 0x43B6B4 (8 B) whose purpose is unknown (the name is ours). */
NK2MessageBox::Icon NK2MessageBox::icon() const
{
    return (Icon)m_buttons->flag4;
}

const QPixmap *NK2MessageBox::iconPixmap() const
{
    return m_buttons->iconLabel.pixmap();
}

void NK2MessageBox::emptyHook()
{
}

QString NK2MessageBox::buttonText( int button ) const
{
    int b = indexOf( button );
    return b >= 0 && m_buttons->widgets[b] ? m_buttons->widgets[b]->text() : QString::null;
}

QString NK2MessageBox::text() const
{
    return m_textWidget->text();
}

/* setCloseTime(int) @0x43e3bc (24 B) — INSTRUCTION-LEVEL: the static
 * store, nothing else. */
void NK2MessageBox::setCloseTime(int t)
{
    s_iCloseTime = t;
}

/* ------------------------------------------------------------------ */
/* setBackgroundColor @0x43e550 (120 B) / setBackgroundPixmap
 * @0x43e4d8 (120 B) — CALL-FLOW-LEVEL (round 5b).
 * Vendor (both): f(this, value) via the imported base setter
 * ([0x647730] = QWidget::setBackgroundPixmap for the pixmap one;
 * [0x645594] for the colour one — a devirtualized direct call), then
 * [[this+168]]->vtable[20]/[21] (value) = the QLabel's
 * QWidget::setBackgroundColor/setBackgroundPixmap (same slots —
 * QLabel adds its virtuals only from ~106 up), then f(container,
 * value) — the container passed to the SAME QWidget setter (its
 * QWidget-ness unresolved).
 * DEVIATION: the qualified base call on `this` would re-enter our own
 * override (virtual dispatch) — the reconstruction calls the label
 * only; the base-on-box and container calls are documented-pending. */
void NK2MessageBox::setBackgroundColor(const QColor& c)
{
    /* vendor 0x43e550 (2026-12-18): the dialog itself, the text label (virtual,
     * no null check) and the button container's embedded icon label. */
    QDialog::setBackgroundColor(c);
    m_textWidget->setBackgroundColor(c);
    m_buttons->iconLabel.setBackgroundColor(c);
}

/* Uncalled (no caller, so no dynamic symbol; the names are Qt's
 * QMessageBox ones): the text label's format, forwarded. */
void NK2MessageBox::setTextFormat(Qt::TextFormat f)
{
    m_textWidget->setTextFormat(f);
}

Qt::TextFormat NK2MessageBox::textFormat() const
{
    return m_textWidget->textFormat();
}

void NK2MessageBox::setBackgroundPixmap(const QPixmap& pm)
{
    /* vendor 0x43e4d8 (2026-12-18): the dialog itself, the text label (virtual,
     * no null check) and the button container's embedded icon label. */
    QDialog::setBackgroundPixmap(pm);
    m_textWidget->setBackgroundPixmap(pm);
    m_buttons->iconLabel.setBackgroundPixmap(pm);
}

/* ------------------------------------------------------------------ */
/* ------------------------------------------------------------------ */
/* Event handlers.
 *
 * The vendor tails keyPress/mousePress into libqte's
 * QDialog::keyPressEvent / QWidget::mousePressEvent as direct .got
 * imports (libqte exports both). Until 2026-12-19 these were read
 * through the _ZTV7QDialog/_ZTV7QWidget vtables on the mistaken belief
 * that the symbols were not exported; same targets, no behaviour
 * change.
 */

/* keyPressEvent @0x43f078 (200 B) — INSTRUCTION-LEVEL:
 *   key = e->key()            (the vendor reads the ushort k field
 *                              at QEvent... QKeyEvent+16 with lhu —
 *                              key() returns it; @0x43f0a4)
 *   if (m_b184 && key != 0xffff)      (@0x43f09c/0x43f0ac)
 *       QWidget::close(0);            (vtable[51](this, 0) — the
 *                                      click/any-key-to-close flag)
 *       return;
 *   if (key == 0x1000)                (Key_Escape @0x43f0d0)
 *       if (escIndex >= 0) {
 *           widgets[escIndex]->animateClick();   (QButton::animateClick
 *                                                 via the [0x645318]
 *                                                 stub → dynsym idx;
 *                                                 @0x43f118)
 *           [event+20] |= 0x100;      (@0x43f120-0x43f12c — the
 *                                      accpt byte of QKeyEvent = e->accept())
 *           return;
 *       }
 *   QDialog::keyPressEvent(e);        (tail @0x43f0dc — direct
 *                                      .got import)
 * 0xffff = (ushort)-1: the synthetic key value the vendor exempts
 * from close-on-key. */
void NK2MessageBox::keyPressEvent(QKeyEvent* e)
{
    if (m_b184 && e->key() != 0xffff) {
        close(false);
        return;
    }
    if (e->key() == 0x1000 && m_buttons->escIndex >= 0) {
        /* no container/widget null checks in the vendor (2026-12-18) */
        ((NMPushButton*)m_buttons->widgets[m_buttons->escIndex])->animateClick();
        e->accept();               /* vendor: [event+20] |= 0x100 */
        return;
    }
    QDialog::keyPressEvent(e);
}

/* mousePressEvent @0x43f2cc (60 B) — INSTRUCTION-LEVEL:
 *   if (m_b184)  QWidget::close(0);   (vtable[51](this, 0) @0x43f2e8)
 *   else         QWidget::mousePressEvent(e);  (tail via the
 *                [0x647574] .got import) */
void NK2MessageBox::mousePressEvent(QMouseEvent* e)
{
    if (m_b184) {
        close(false);
    } else {
        QWidget::mousePressEvent(e);
    }
}

/* resizeEvent @0x43ed54 (804 B) — PENDING [skeleton]: the vendor body
 * re-lays-out the label/buttons on resize (decode next round). */
void NK2MessageBox::resizeEvent(QResizeEvent*)
{
    /* Qt 2.3's QMessageBox::resizeEvent, _WS_QWS_ branch, verbatim
     * (2026-12-18, from Ghidra's decompile of @0x43ed54 — was a
     * skeleton). pb[i] = m_buttons->widgets[i]. */
    int i;
    int n  = m_buttons->count;
    int bw = m_buttons->buttonSize.width();
    int bh = m_buttons->buttonSize.height();
    int border = bh/3 - style().buttonDefaultIndicatorWidth();
    if ( border <= 0 )
        border = 6;
    int btn_spacing = 7;
    if ( style() == MotifStyle )
        btn_spacing = border;
    int lmargin = 0;
    m_buttons->iconLabel.adjustSize();
    m_buttons->iconLabel.move( border, border );
    if ( m_buttons->iconLabel.pixmap() && m_buttons->iconLabel.pixmap()->width() )
        lmargin += m_buttons->iconLabel.width() + border;
    m_textWidget->setGeometry( lmargin+border,
                        border,
                        width() - lmargin -2*border,
                        height() - 3*border - bh );
    int extra_space = (width() - bw*n - 2*border - (n-1)*btn_spacing);
    if ( style() == MotifStyle )
        for ( i=0; i<n; i++ )
            m_buttons->widgets[i]->move( border + i*bw + i*btn_spacing + extra_space*(i+1)/(n+1),
                              height() - border - bh );
    else
        for ( i=0; i<n; i++ )
            m_buttons->widgets[i]->move( border + i*bw + extra_space/2 + i*btn_spacing,
                              height() - border - bh );
}


/* ------------------------------------------------------------------ */
/* The static family — all INSTRUCTION-LEVEL (round 4g/5a decodings).
 */

/* information @0x441270 / warning @0x441204 (108 B twins): tail into
 * the common impl with the type code (1/2). The vendor's parameter
 * parking (a2 = caption, a3 = text, stack re-park) is an artifact of
 * the common impl's register assignment; the reconstruction passes
 * named parameters. The mangled vendor prototypes declare 7 params
 * but every call site + the common impl use 8 stack-visible words —
 * the reconstruction uses honest prototypes (header). */
static int showBox(QWidget* parent, int type,
                   const QString& caption, const QString& text,
                   const QString& button0Text, const QString& button1Text,
                   const QString& button2Text,
                   int defaultButtonNumber, int escapeButtonNumber)
{
    /* Qt 2.3's QMessageBox textBox() (qmessagebox.cpp:1318), np1380
     * 0x43E0F4 (932 B). One vendor change: b[0] is 0 for an empty
     * button0Text (Qt: always 1). 256/512 are Qt's Default/Escape.
     * Before 2026-12-20 VLO's three-button boxes (the save prompt
     * 是/否/取消) showed two buttons; found on the VM. */
    int b[3];
    b[0] = button0Text.isEmpty() ? 0 : 1;
    b[1] = button1Text.isEmpty() ? 0 : 2;
    b[2] = button2Text.isEmpty() ? 0 : 3;

    int i;
    for( i=0; i<3; i++ ) {
        if ( b[i] && defaultButtonNumber == i )
            b[i] += 256;
        if ( b[i] && escapeButtonNumber == i )
            b[i] += 512;
    }

    NK2MessageBox *mb = new NK2MessageBox( caption, text,
                                           (NK2MessageBox::Icon)type,
                                           b[0], b[1], b[2],
                                           parent, "information" );
        /* objectName "information" for every type, as in Qt */
    NK2_CHECK_PTR( mb, 1472 );
    if ( button0Text.isEmpty() )
        mb->setButtonText( 1, NK2MessageBox::tr("OK") );
    else
        mb->setButtonText( 1, button0Text );
    if ( b[1] )
        mb->setButtonText( 2, button1Text );
    if ( b[2] )
        mb->setButtonText( 3, button2Text );

    mb->setCursor( Qt::arrowCursor );
    int reply = mb->exec();

    delete mb;
    return reply-1;
}

/* round 8aa: the RETURN convention — the vendor's common impl
 * @0x440DF4 ends: exec() → s0 = result (@0x441044) → delete the
 * dialog (@0x441058) → **return s0 - 1** (@0x441060 addiu v0,s0,-1)
 * → the jr ra @0x441090; the information/warning thunks (108 B
 * twins, type 1/2 via the li a1 + the [0x644704]+3572 = 0x440DF4
 * common-impl call) pass v0 through (the epilogue @0x44125c-0x441268
 * never touches it). So information/warning return **exec_result - 1**
 * (0 = the dialog was ACCEPTED). procEnterLab's beqz-s0 corner
 * (round 8n) branches on it — resolved there. */
int NK2MessageBox::information(QWidget* parent, const QString& caption,
                               const QString& text, const QString& button,
                               const QString& detail1,
                               const QString& detail2,
                               int sel1, int sel2)
{
    return showBox(parent, 1, caption, text, button, detail1, detail2,
                   sel1, sel2);
}

int NK2MessageBox::warning(QWidget* parent, const QString& caption,
                           const QString& text, const QString& button,
                           const QString& detail1,
                           const QString& detail2,
                           int sel1, int sel2)
{
    return showBox(parent, 2, caption, text, button, detail1, detail2,
                   sel1, sel2);
}

/* Uncalled in VLO (np1380 0x43E498, 108 B; no caller, so no dynamic
 * symbol): Qt's critical(), the same with type 3. */
int NK2MessageBox::critical(QWidget* parent, const QString& caption,
                            const QString& text, const QString& button,
                            const QString& detail1,
                            const QString& detail2,
                            int sel1, int sel2)
{
    return showBox(parent, 3, caption, text, button, detail1, detail2,
                   sel1, sel2);
}

/* Uncalled in VLO (no caller, so no dynamic symbol): Qt 2.3's
 * button-code information/warning/critical and about()
 * (qmessagebox.cpp:1202-1307; np1380 0x43EEF4/0x43EDA8/0x43EC5C, 332 B
 * each, and 0x43E8E4, 888 B). CHECK_PTR lines are the vendor's. */
int NK2MessageBox::information( QWidget *parent,
                                const QString& caption, const QString& text,
                                int button0, int button1, int button2 )
{
    NK2MessageBox *mb = new NK2MessageBox( caption, text, IconInformation,
                                           button0, button1, button2,
                                           parent, "information" );
    NK2_CHECK_PTR( mb, 1334 );
    int reply = mb->exec();
    delete mb;
    return reply;
}

int NK2MessageBox::warning( QWidget *parent,
                            const QString& caption, const QString& text,
                            int button0, int button1, int button2 )
{
    NK2MessageBox *mb = new NK2MessageBox( caption, text, IconWarning,
                                           button0, button1, button2,
                                           parent, "warning" );
    NK2_CHECK_PTR( mb, 1360 );
    int reply = mb->exec();
    delete mb;
    return reply;
}

int NK2MessageBox::critical( QWidget *parent,
                             const QString& caption, const QString& text,
                             int button0, int button1, int button2 )
{
    NK2MessageBox *mb = new NK2MessageBox( caption, text, IconError,
                                           button0, button1, button2,
                                           parent, "critical" );
    NK2_CHECK_PTR( mb, 1386 );
    int reply = mb->exec();
    delete mb;
    return reply;
}

void NK2MessageBox::about( QWidget *parent, const QString &caption,
                           const QString& text )
{
    NK2MessageBox *mb = new NK2MessageBox( caption, text,
                                           IconInformation,
                                           1 + 256, 0, 0,   /* Ok + Default */
                                           parent, "simple about box" );
    NK2_CHECK_PTR( mb, 1417 );
    QPixmap i;
    if ( parent && parent->icon())
        i = *(parent->icon());
    if ( i.isNull() && parent &&
         parent->topLevelWidget()->icon() )
        i = *(parent->topLevelWidget()->icon());
    if ( i.isNull() && qApp && qApp->mainWidget() &&
         qApp->mainWidget()->icon() )
        i = *(qApp->mainWidget()->icon());
    if ( !i.isNull() )
        mb->setIconPixmap( i );
    mb->exec();
    delete mb;
}

/* Uncalled in VLO (np1380 0x43CCCC, 52 B): Qt's styleChanged, not
 * virtual here (it is not in the vendor's vtable). */
void NK2MessageBox::styleChanged( QStyle& )
{
    if ( m_buttons->flag4 != NoIcon ) {
        // Reload icon for new style
        setIcon( (Icon)m_buttons->flag4 );
    }
}

/* message @0x441460 (388 B): btn = button.isEmpty() ? tr("OK") :
 * button ("OK" @0x5cb7a0; the isEmpty check = QStringData len@+12
 * @0x441490; tr = the per-class moc tr — vendor sret-a0 pattern);
 * then information(parent, caption, text, btn, &QString::null,
 * &QString::null, 0, -1). The name param (@0x5cb7a0's neighbour —
 * the vendor's 5th arg) is DISCARDED. */
bool NK2MessageBox::message(const QString& caption, const QString& text,
                            const QString& button, QWidget* parent,
                            const char* /*name*/)
{
    /* returns information() == 0 (the vendor's sltiu; ours was void,
     * 2026-12-18) */
    QString btn = button.isEmpty() ? tr("OK") : button;
    return information(parent, caption, text, btn,
                       QString::null, QString::null, 0, -1) == 0;
}

/* query @0x4412dc (388 B): the detail-string variant of message —
 * mangled (QString, QString, QString, QString, QWidget*, char const*)
 * (6 params): btn fallback as in message; the 4th QString (detail)
 * goes to information's detail1 slot:
 * information(parent, caption, text, btn, detail, &QString::null,
 *             0, -1). Name discarded. */
int NK2MessageBox::query(const QString& caption, const QString& text,
                         const QString& button, const QString& detail,
                         QWidget* parent, const char* /*name*/)
{
    QString btn = button.isEmpty() ? tr("OK") : button;
    /* the 8gL CORRECTION: the vendor's tail (@0x4413B8 sltiu v0,s0,1)
     * returns **information(...) == 0** — the boolean "confirmed?" (the
     * 8gE-era void reading was from a call site that ignored it;
     * deleteObject @0x545390 uses it: 0 → CANCEL). */
    return information(parent, caption, text, btn, detail,
                       QString::null, 0, -1) == 0;
}

/* ------------------------------------------------------------------ */
#include "nk2messagebox.moc"