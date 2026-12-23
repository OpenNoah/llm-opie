/* nk2messagebox.cpp: the NK2 message box and its static helpers. */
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
#include <qiconview.h>

int NK2MessageBox::s_iCloseTime = 2000; /* vendor .data 0x6442c0 = 0x7d0
                                           (ms) — the auto-close default */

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
    adjustSize();
    setFixedSize(205, 79);
    qApp->processEvents();
}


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
extern QRect qt_maxWindowRect;   /* libqte global (QRect @0x5435d0) */

static const char* const kNk2Icon2Xpm[] = {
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

static const char* const kNk2Icon3Xpm[] = {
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
static const char* const kNk2Icon1Xpm[] = {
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

void NK2MessageBox::adjustSize()
{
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


/* setCloseTime(int) @0x43e3bc (24 B) — INSTRUCTION-LEVEL: the static
 * store, nothing else. */
void NK2MessageBox::setCloseTime(int t)
{
    s_iCloseTime = t;
}

/* ------------------------------------------------------------------ */
void NK2MessageBox::setBackgroundColor(const QColor& c)
{
    /* vendor 0x43e550 (2026-12-18): the dialog itself, the text label (virtual,
     * no null check) and the button container's embedded icon label. */
    QDialog::setBackgroundColor(c);
    m_textWidget->setBackgroundColor(c);
    m_buttons->iconLabel.setBackgroundColor(c);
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

void NK2MessageBox::keyPressEvent(QKeyEvent* e)
{
    if (m_b184 && e->key() != 0xffff) {
        close(false);
        return;
    }
    if (e->key() == 0x1000) {
        if (m_buttons->escIndex >= 0) {
        ((NMPushButton*)m_buttons->widgets[m_buttons->escIndex])->animateClick();
        e->accept();
            return;
        }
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

void NK2MessageBox::resizeEvent(QResizeEvent*)
{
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
                            const QString& button, const QString& detail1,
                            const QString* detail2, int sel1, int sel2)
{
    /* Qt 2.3's QMessageBox textBox(): button codes 1/2/3, default |256,
     * escape |512. Vendor: b[1] = (len != 0) << 1 (sltu/sll @0x440E50/
     * 0x440E74), b[2] = 3 when button2 is non-empty (li v1,3 @0x44109C),
     * escape |512 (@0x4410D0..0x4410DC), setButtonText(3, button2)
     * @0x440FF0..0x441004. Corrected 2026-12-20: b[1] was 1 or 2, b[2]
     * always 0 and the escape bit missing, so a three-button box (the
     * save prompt 是/否/取消) showed two buttons and its second one
     * returned the first button's code (= save). Found on the VM. */
    int flags[3];
    flags[0] = button.isEmpty() ? 0 : 1;
    flags[1] = detail1.isEmpty() ? 0 : 2;
    flags[2] = (detail2 && !detail2->isEmpty()) ? 3 : 0;

    for (int i = 0; i < 3; i++) {
        if (flags[i]) {
            if (i == sel1)
                flags[i] |= 256;     /* vendor @0x4410c4/0x4410cc */
            if (i == sel2)
                flags[i] |= 512;     /* vendor @0x4410d4/0x4410dc */
        }
    }

    NK2MessageBox* box =
        new NK2MessageBox(caption, text, (NK2MessageBox::Icon)type,
                          flags[0], flags[1], flags[2],
                          parent, "information", true, 64);
        /* objectName ALWAYS "information" (@0x5cb794) — even for
         * warning (type 2). Vendor quirk, reproduced. */

    QString btn = button;
    if (btn.isEmpty())
        btn = NK2MessageBox::tr("OK");              /* local-copy deviation (header) */

    box->setButtonText(1, btn);

    if (flags[1])
        box->setButtonText(2, detail1);

    if (flags[2])                    /* @0x440FF0 */
        box->setButtonText(3, *detail2);

    box->setCursor(Qt::arrowCursor); /* vtable[26] via [0x644d30] */

    int result = box->exec();

    delete box;                      /* vendor: vtable[1] = D0 */
    return result - 1;               /* @0x441060 addiu v0,s0,-1 — the
                                        -1 is here, not in the wrappers
                                        (2026-12-18) */
}

int NK2MessageBox::information(QWidget* parent, const QString& caption,
                               const QString& text, const QString& button,
                               const QString& detail1,
                               const QString& detail2,
                               int sel1, int sel2)
{
    return showBox(parent, 1, caption, text, button, detail1, &detail2,
                   sel1, sel2);
}

int NK2MessageBox::warning(QWidget* parent, const QString& caption,
                           const QString& text, const QString& button,
                           const QString& detail1,
                           const QString& detail2,
                           int sel1, int sel2)
{
    return showBox(parent, 2, caption, text, button, detail1, &detail2,
                   sel1, sel2);
}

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
    return information(parent, caption, text, btn, detail,
                       QString::null, 0, -1) == 0;
}

/* ------------------------------------------------------------------ */
/* The common impl @0x440df4 (1040 B) — CALL-FLOW-LEVEL. Full decode
 * in the header. Deviations (all documented there):
 *  - the in-place tr("OK") write into the caller's QString (the vendor
 *    writes even through &QString::null — a latent corruption of
 *    libqte's global null on direct information/warning calls with an
 *    empty button) → local copy here;
 *  - the dead += 512 / a1-walk stores in the selection loop → only
 *    the effective |= 256 reproduced;
 *  - the QStringData refcount cleanup block (@0x440fa0-0x440fe4,
 *    compiler-generated for the in-place assignment) → subsumed;
 *  - qt_check_pointer(box, "nk2messagebox.cpp", 1472) → new aborts on
 *    OOM anyway; not reproduced.
 */

