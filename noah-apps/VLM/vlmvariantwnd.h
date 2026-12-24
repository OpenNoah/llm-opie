#ifndef VLMVARIANTWND_H
#define VLMVARIANTWND_H

/* VLMVariantWnd: the program-variable manager (变量编辑器) and picker
 * (变量选择器), vendor unit 0x46b570..0x46fcb0 plus its moc unit. It lists
 * myallbl in a QListView of VLMVariantItems (名称/初始值/说明). The title
 * buttons 添加/编辑/删除 run VLMVariantEditWnd or delete a variable; "t"
 * and system variables (bl::i4 != 0) are protected. In select mode it adds
 * 确定/取消, and select() returns the chosen variable. VLE's class, plus
 * the calls that keep the instruments (du_liang) and the fixed points in
 * step with a renamed or deleted variable.
 * 260 B; NK2Dialog ends at +236. */

#include "nk2dialog.h"
#include "vlmrecords.h"   /* bl */
#include <qlistview.h>

class NK2SkinButton;

class VLMVariantItem : public QListViewItem
{
public:
    VLMVariantItem(bl* b, int index, QListView* parent, QListViewItem* after);
    VLMVariantItem(bl* b, int index, QListView* parent);   /* unused */
    ~VLMVariantItem();

    void setVariant(bl* b);
    void setVarName(QString& s);
    void setVarInitValue(QString& s);
    void setVarNote(QString& s);

    bl* m_bl;       /* +36 */
    int m_index;    /* +40 */
};

class VLMVariantWnd : public NK2Dialog
{
    Q_OBJECT
public:
    VLMVariantWnd(char selectMode, QWidget* parent = 0, const char* name = 0);
    ~VLMVariantWnd();

    /* Modal runs. select() returns true with *out set when a variable
     * was chosen with 确定. */
    static bool select(bl** out, QWidget* parent);
    static void show(QWidget* parent);
    void unused1();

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
};

#endif /* VLMVARIANTWND_H */
