#ifndef VLCVARIANTWND_H
#define VLCVARIANTWND_H

/* VLCVariantWnd: the program-variable manager (变量编辑器) and picker
 * (变量选择器). It lists myallbl in a QListView of VLCVariantItems
 * (名称/初始值/说明). The title buttons 添加/编辑/删除 run
 * VLCVariantEditWnd or delete a variable; "t" and system variables
 * (bl::i4 != 0) are protected. In select mode it adds 确定/取消, and
 * select() returns the chosen variable.
 *
 * Object layout (264 B; NK2Dialog ends at +236):
 *   +236 select mode (char)   +244 the three title buttons
 *   +240 the chosen bl*       +256 the QListView
 *                             +260 the changed flag that show() returns
 *
 * VLCVariantItem (44 B): a QListViewItem with the bl* at +36 and its
 * myallbl index at +40. */

#include "nk2dialog.h"
#include "vlallbl.h"     /* bl */
#include <qlistview.h>

class NK2SkinButton;

class VLCVariantItem : public QListViewItem
{
public:
    VLCVariantItem(bl* b, int index, QListView* parent, QListViewItem* after);
    VLCVariantItem(bl* b, int index, QListView* parent);   /* unused */
    ~VLCVariantItem();

    void setVariant(bl* b);
    void setVarName(QString& s);
    void setVarInitValue(QString& s);
    void setVarNote(QString& s);

    bl* m_bl;       /* +36 */
    int m_index;    /* +40 */
};

class VLCVariantWnd : public NK2Dialog
{
    Q_OBJECT
public:
    VLCVariantWnd(char selectMode, QWidget* parent = 0, const char* name = 0);
    ~VLCVariantWnd();

    /* Modal runs. select() returns true with *out set when a variable
     * was chosen with 确定; show() returns whether myallbl changed. */
    static bool select(bl** out, QWidget* parent);
    static bool show(QWidget* parent);

public slots:
    void procOkClicked();
    void procCancelClicked();
    void procNewClicked();
    void procEditClicked();
    void procDelClicked();

private slots:   /* the vendor moc table gives this slot access 0 (private) */
    void procTitleButtonClicked();

protected:
    void closeEvent(QCloseEvent*);

private:
    void initUI();
    void initTitleWidgets();
    void loadData();

    char           m_selectMode;   /* +236 */
    bl*            m_selected;     /* +240 */
    NK2SkinButton* m_buttons[3];   /* +244 添加/编辑/删除 */
    QListView*     m_list;         /* +256 */
    bool           m_changed;      /* +260 */
};

#endif /* VLCVARIANTWND_H */
