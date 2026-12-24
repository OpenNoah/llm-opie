#ifndef VLMAINWND_H
#define VLMAINWND_H

#include "nk2dialog.h"
#include "vldeps.h"
#include "nk2skinlabel.h"

#include <qstring.h>

class QListView;
class QListViewItem;
class VLPkgBrowser;

inline VLRecentListItem::VLRecentListItem(QString& s1, QString& s2, QString& s3,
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
    QFontMetrics fm(view->font());       /* vendor: QFont(view+104); lives
                                            to the end, as in the vendor */
    if (fm.width(name, -1) >= 101) {
        int dw = fm.width("...", -1);
        QString res;
        uint i = 0;
        while (dw + fm.width(res, -1) < 101 && i < name.length()) {
            res += ((const QString&)name)[i];
            i++;
        }
        res += "...";
        name = res;
    }
    setText(1, name);
    setPixmap(0, vlpLoadPixmap("labsmall"));
}
inline VLRecentListItem::~VLRecentListItem() { }

class VLMainWnd : public NK2Dialog
{
    Q_OBJECT
public:
    VLMainWnd(const char *path, QWidget *parent, const char *name);
    VLMainWnd(QWidget *parent = 0, const char *name = 0);
    ~VLMainWnd();

    void initUI();
    void loadRecent();

protected:
    virtual void closeEvent(QCloseEvent *);
#ifdef NOAH_HOST_RESIZE
    virtual void resizeEvent(QResizeEvent *);
#endif

private slots:
    void procOpenAllClick();
    void procNewClick();
    void procFlashHelpClick();
    void procRecentClicked(QListViewItem *);
    void procDirectLoadFile();

private:
    NK2SkinLabel *m_btn[3];
    QListView     *m_recentView;   /* +248 */
    VLPkgBrowser  *m_pkgBrowser;
    QString        m_path;         /* +256 */
};

#endif /* VLMAINWND_H */