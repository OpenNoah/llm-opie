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

int NK2MessageBox::s_iCloseTime = 2000;

QPixmap nk2LoadPixmap(const QString&);
static QString* translatedTextAboutQt = 0;

static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";
static QRect   s_nk2Rect( 57, 67, 205, 79 );

static const char* const kNk2BtnLabels[8] = {
    0, "OK", "Cancel", "Yes", "No", "Abort", "Retry", "Ignore"
};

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
    if ( parent && parent->icon() && !parent->icon()->isNull() )
        QDialog::setIcon( *parent->icon() );
    else if ( qApp->mainWidget() && qApp->mainWidget()->icon() && !qApp->mainWidget()->icon()->isNull() )
        QDialog::setIcon( *qApp->mainWidget()->icon() );

    init( 1, 0, 0 );   /* Qt: init( Ok, 0, 0 ) — Ok = 1 */
}

NK2MessageBox::~NK2MessageBox()
{
    delete m_buttons;
}

/* ------------------------------------------------------------------ */
void NK2MessageBox::setText(const QString& text)
{
    m_textWidget->setText( text );
}

void NK2MessageBox::setIconPixmap(const QPixmap& pixmap)
{
    m_buttons->iconLabel.setPixmap(pixmap);
    m_buttons->flag4 = NoIcon;
}

void NK2MessageBox::setIcon(const QPixmap& pm)
{
    QWidget::setIcon(pm);
}

void NK2MessageBox::setIcon(Icon icon)
{
    setIconPixmap( standardIcon(icon, style()) );
    m_buttons->flag4 = icon;
}

/* ------------------------------------------------------------------ */
extern QRect qt_maxWindowRect;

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
    const char * const * xpm_data;
    switch ( icon ) {
    case IconInformation:
        xpm_data = kNk2Icon1Xpm;
        break;
    case IconWarning:
        xpm_data = kNk2Icon2Xpm;
        break;
    case IconError:
        xpm_data = kNk2Icon3Xpm;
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

void NK2MessageBox::resizeButtons()
{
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

QPixmap nk2LoadPixmap(const QString& name)
{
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
    int index = -1;
    for ( int i=0; i<m_buttons->count; i++ ) {
        if ( m_buttons->specs[i] == button ) {
            index = i;
            break;
        }
    }
    return index;
}

void NK2MessageBox::setButtonText(int n, const QString& text)
{
    int i = indexOf(n);
    if (i < 0)
        return;
    QPushButton* btn = (QPushButton*) m_buttons->widgets[i];
    if (btn == 0)
        return;
    btn->setText(text);
    resizeButtons();
}

/* ------------------------------------------------------------------ */
void NK2MessageBox::buttonClicked()
{
    int reply = 0;
    const QObject *s = sender();
    for ( int i=0; i<m_buttons->count; i++ ) {
        if ( m_buttons->widgets[i] == s )
            reply = m_buttons->specs[i];
    }
    done( reply );
}

void NK2MessageBox::setCloseTime(int t)
{
    s_iCloseTime = t;
}

/* ------------------------------------------------------------------ */
void NK2MessageBox::setBackgroundColor(const QColor& c)
{
    QDialog::setBackgroundColor(c);
    m_textWidget->setBackgroundColor(c);
    m_buttons->iconLabel.setBackgroundColor(c);
}

void NK2MessageBox::setBackgroundPixmap(const QPixmap& pm)
{
    QDialog::setBackgroundPixmap(pm);
    m_textWidget->setBackgroundPixmap(pm);
    m_buttons->iconLabel.setBackgroundPixmap(pm);
}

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

static int showBox(QWidget* parent, int type,
                            const QString& caption, const QString& text,
                            const QString& button, const QString& detail1,
                            const QString* detail2, int sel1, int sel2)
{
    int flags[3];
    flags[0] = button.isEmpty() ? 0 : 1;
    flags[1] = detail1.isEmpty() ? 0 : 2;
    flags[2] = (detail2 && !detail2->isEmpty()) ? 3 : 0;

    for (int i = 0; i < 3; i++) {
        if (flags[i]) {
            if (i == sel1)
                flags[i] |= 256;
            if (i == sel2)
                flags[i] |= 512;
        }
    }

    NK2MessageBox* box =
        new NK2MessageBox(caption, text, (NK2MessageBox::Icon)type,
                          flags[0], flags[1], flags[2],
                          parent, "information", true, 64);

    QString btn = button;
    if (btn.isEmpty())
        btn = NK2MessageBox::tr("OK");              /* local-copy deviation (header) */

    box->setButtonText(1, btn);

    if (flags[1])
        box->setButtonText(2, detail1);

    if (flags[2])
        box->setButtonText(3, *detail2);

    box->setCursor(Qt::arrowCursor);

    int result = box->exec();

    delete box;
    return result - 1;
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
    QString btn = button.isEmpty() ? tr("OK") : button;
    return information(parent, caption, text, btn,
                       QString::null, QString::null, 0, -1) == 0;
}

int NK2MessageBox::query(const QString& caption, const QString& text,
                         const QString& button, const QString& detail,
                         QWidget* parent, const char* /*name*/)
{
    QString btn = button.isEmpty() ? tr("OK") : button;
    return information(parent, caption, text, btn, detail,
                       QString::null, 0, -1) == 0;
}

/* ------------------------------------------------------------------ */

