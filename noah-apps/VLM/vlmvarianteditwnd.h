#ifndef VLMVARIANTEDITWND_H
#define VLMVARIANTEDITWND_H

/* VLMVariantEditWnd: the 新增变量/修改变量 dialog, vendor unit
 * 0x46fcb0..0x4720b0 plus its moc unit. It edits one bl
 * (名称/初始值/说明). add()/edit() return true when 确定 saved valid
 * input into *b. The destructor is the implicit one (inlined in
 * add/edit; the vendor's out-of-line copies sit with the moc code).
 *
 * Object layout (NK2Dialog ends at +236):
 *   +236 the bl*           +252 "new" flag (index == -1)
 *   +240/+244/+248 the 名称/初始值/说明 QLineEdits
 *   +256 the myallbl index, or -1
 */

#include "nk2dialog.h"
#include "vlmrecords.h"   /* bl */

class QLineEdit;

class VLMVariantEditWnd : public NK2Dialog
{
    Q_OBJECT
public:
    VLMVariantEditWnd(int index, bl* b, QWidget* parent = 0, const char* name = 0);

    static bool add(int index, bl* b, QWidget* parent);
    static bool edit(int index, bl* b, QWidget* parent);

public slots:
    void procOkClicked();
    void procCancelClicked();

private:
    void initUI();
    void loadData();
    bool saveData();

    bl*        m_bl;      /* +236 */
    QLineEdit* m_name;    /* +240 */
    QLineEdit* m_value;   /* +244 */
    QLineEdit* m_note;    /* +248 */
    char       m_isNew;   /* +252 */
    int        m_index;   /* +256 */
};

#endif /* VLMVARIANTEDITWND_H */
