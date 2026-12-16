/* vldeps.cpp — DOCUMENTED STUB BODIES for the partial dependency
 * declarations (vldeps.h). All dead behind the integrity gate. Each
 * class/function gets its real reconstruction round later; the stubs
 * exist so vlmainwnd.cpp can build and link. Behaviour note: any path
 * reaching a stub would differ from the vendor — none can (gate). */

#include "vldeps.h"

/* VLPKG_ERROR_MSG — the vendor's exported table (0x6444a0, size 20):
 * {正常, 数据包文件不存在, 数据包格式错误, 未知错误} (GBK). */
const char *const VLPKG_ERROR_MSG[] = {
    "\xd5\xfd\xb3\xa3",                                            /* 正常 */
    "\xca\xfd\xbe\xdd\xb0\xfc\xce\xc4\xbc\xfe\xb2\xbb\xb4\xe6\xd4\xda", /* 数据包文件不存在 */
    "\xca\xfd\xbe\xdd\xb0\xfc\xb8\xf1\xca\xbd\xb4\xed\xce\xf3",    /* 数据包格式错误 */
    "\xce\xb4\xd6\xaa\xb4\xed\xce\xf3",                            /* 未知错误 */
    0
};

VLPackage::VLPackage(const QString&) { }
VLPackage::~VLPackage() { }
int VLPackage::isValidPkg() { return 0; }

VLFileBrowser::VLFileBrowser(VLPackage*, QWidget* parent, const char* name)
    : NK2Dialog(parent, name) { }

VLPkgBrowser::VLPkgBrowser(QWidget* parent, const char* name)
    : NK2Dialog(parent, name) { }

void NK2MessageBox::message(const QString&, const QString&, const QString&,
                            QWidget*, const char*) { }
void NK2MessageBox::warning(QWidget*, const QString&, const QString&,
                            const QString&, const QString&, int, int) { }

NK2SkinLabel::NK2SkinLabel(QWidget* parent, const QPixmap&, const QPixmap&,
                           const QPixmap&, const QString&, const char* name)
    : QWidget(parent, name) { }

/* ------------------------------------------------------------------ */
/* VLRecentListItem ctor @0x4cac54 (2764 B) — INSTRUCTION-LEVEL (round 4
 * register pass). Decoded body:
 *
 *  - QListViewItem(view) base; the three members default-init to the
 *    shared-null QString (ref ×3 via the lazy [0x6467d4] global), then
 *    m_str1 = s1 / m_str2 = s2 / m_str3 = s3 (QString::operator=).
 *  - display name:  if (m_str3 != "")            (operator!=(QString,
 *    "" @0x5cf380))  name = m_str3;  else derive from the path:
 *      name  = m_str1;                           (dead — overwritten)
 *      name  = m_str1.right(m_str1.length() - m_str1.findRev('/',-1,1) - 1)
 *      name  = name.left(name.findRev('.', -1, 1))
 *    — strips directory + extension (@0x4cb124-0x4cb270; the second
 *    findRev runs on the right()-result).
 *  - elision to 101 px (@0x4cadc0-0x4cafc0): QFontMetrics fm(view's
 *    font — vendor copies the QFont at QListView+104 = QWidget::fnt,
 *    qwidget.h:585); if (fm.width(name,-1) >= 101) { res accumulates
 *    name[i] via operator+=(QChar) while width("...") + width(res) <
 *    101 — the overflow-causing char STAYS in res — then res += "..."
 *    (operator+=(QString)) and name = res; }.
 *  - setText(1, name) @0x4caff0 and setPixmap(0, vleLoadPixmap
 *    ("labsmall")) @0x4cb020/0x4cb03c — the item's column layout:
 *    col 0 = labsmall icon, col 1 = display name.
 *
 * VENDOR QUIRK: the setText/setPixmap calls are `lw t9,[got]; jalr t9`
 * through GOT slots 0x645274/0x644a24 that are ZERO in the file with
 * no reloc and no writer anywhere in the binary — QListViewItem::
 * setText/setPixmap are UND imports (dynsym 362/1100, present in the
 * vendor libqte) the modified vendor linker left WITHOUT indexed
 * stubs. Either the vendor loader pre-fills import GOT slots or the
 * sites are latent jump-to-zero bugs — unreachable either way behind
 * the dead gate. FileIconItem's ctor (@0x4dc728) uses the same slots
 * (setText(0, name)), confirming the targets. We emit the plain calls
 * (documented deviation — strictly correct).
 * ------------------------------------------------------------------ */

VLRecentListItem::VLRecentListItem(QString& s1, QString& s2, QString& s3,
                                   QListView* view)
    : QListViewItem(view)
{
    m_str1 = s1;
    m_str2 = s2;
    m_str3 = s3;

    QString name;
    if (m_str3 != "") {
        name = m_str3;
    } else {
        name = m_str1;                /* vendor dead assignment */
        name = m_str1.right(m_str1.length()
                            - m_str1.findRev('/', -1, 1) - 1);
        name = name.left(name.findRev('.', -1, 1));
    }
    {
        QFontMetrics fm(view->font());   /* vendor: QFont(view+104) */
        if (fm.width(name, -1) >= 101) {
            QString res;
            int dw = fm.width("...", -1);
            for (uint i = 0; i < name.length(); i++) {
                res += name[i];
                if (dw + fm.width(res, -1) >= 101)
                    break;
            }
            res += "...";
            name = res;
        }
        setText(1, name);
    }
    QPixmap pm = vleLoadPixmap("labsmall");
    setPixmap(0, pm);
}
VLRecentListItem::~VLRecentListItem() { }   /* vendor D1 544 B: ~QListViewItem
                                             + the three QString derefs —
                                             the implicit body is equivalent */

QPixmap vleLoadPixmap(const QString&) { return QPixmap(); }
/* addRecentItemToList: IMPLEMENTED in vlfree.cpp (round 4,
 * instruction-level — the MRU writer with the 15-node/5-item cap). */

VLEMainWindow::VLEMainWindow(QWidget* parent, const char* name)
    : NK2Dialog(parent, name) { }
VLEMainWindow::VLEMainWindow(const char*, QWidget* parent, const char* name)
    : NK2Dialog(parent, name) { }