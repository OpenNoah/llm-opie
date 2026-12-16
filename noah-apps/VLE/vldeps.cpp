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

VLRecentListItem::VLRecentListItem(QString& s1, QString& s2, QString& s3,
                                   QListView* view)
    : QListViewItem(view)
{
    m_str1 = s1;
    m_str2 = s2;
    m_str3 = s3;
    /* vendor @0x4cac54 additionally: empty-check (operator!=(QString,
     * "")), caption elision (QFontMetrics/width/"..." + operator+(QChar)
     * — the NK2Dialog::resetCaption pattern), the vleLoadPixmap
     * ("labsmall") icon, and the path→name derivation (findRev('/') +
     * right(len-pos-1), findRev('.') + left(dotPos)) — register-level
     * pass pending (notes §15f). */
}
VLRecentListItem::~VLRecentListItem() { }   /* vendor D1 544 B — pending */

QPixmap vleLoadPixmap(const QString&) { return QPixmap(); }
/* addRecentItemToList: IMPLEMENTED in vlfree.cpp (round 4,
 * instruction-level — the MRU writer with the 15-node/5-item cap). */

VLEMainWindow::VLEMainWindow(QWidget* parent, const char* name)
    : NK2Dialog(parent, name) { }
VLEMainWindow::VLEMainWindow(const char*, QWidget* parent, const char* name)
    : NK2Dialog(parent, name) { }