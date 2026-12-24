/* vlccaseattr.h: the properties dialog of a container (容器属性): its reagents, the reactions possible in it,
 * its label and settings. It works on copies, tmp_myrq and tmp_myallbl. */
#ifndef VLCCASEATTR_H
#define VLCCASEATTR_H

#include "nk2dialog.h"
#include "vlcpub.h"
#include <qbuttongroup.h>

class NK2SkinButton;
class QCheckBox;
class QGroupBox;
class QMultiLineEdit;
class QPushButton;
class QSlider;
class QTabWidget;
class QVBox;
class vlColorLabel;
class vlcTable;

class vlcCaseAttr : public NK2Dialog
{
    Q_OBJECT
public:
    vlcCaseAttr(QWidget* parent = 0, const char* name = 0);
    ~vlcCaseAttr();

public slots:
    void addOneYP(QString yp, double mol, double zhiliang, double tiji);
    void addLeechdom();                  /* takes the copies over */
    void currentChanged(QWidget* page);
    void clickDingYiBianLiang();
    void clickZiDongSouSuo();
    void amend();
    void add();
    void deleted();
    void deleteAll();
    void clickBut(int no);
    void clickCheck(int no);
    void valueChangeFun(int value);
    void showRqYpLiang();                /* the amounts, while the experiment runs */

private:
    void setControlDisable();
    void setButtonEnabled();
    void initCount();
    void initTitleWidgets();
    void initTableData(int page);
    void initWinA();
    void initWinB();
    void initWinC();

    QTabWidget*     m_tab;               /* +236 */
    QPushButton*    m_ok;                /* +240 */
    QPushButton*    m_cancel;            /* +244 */
    QPushButton*    m_setValue;          /* +248 定义变量 */
    QPushButton*    m_search;            /* +252 自动搜索 */
    QCheckBox*      m_auto;              /* +256 智能处理反应 */
    QCheckBox*      m_lizi;              /* +260 考虑离子反应 */
    QCheckBox*      m_rongjie;           /* +264 计算物质的溶解和析出 */
    QSlider*        m_slider;            /* +268 反应速度调节 */
    QButtonGroup    m_noteGroup;         /* +272 */
    QButtonGroup    m_checkGroup;        /* +516 */
    NK2SkinButton*  m_buttons[4];        /* +760 */
    NK2SkinButton*  m_noteButtons[12];   /* +776 */
    QVBox*          m_page[3];           /* +824 */
    vlcTable*       m_table[2];          /* +836 the reagents, the equations */
    int             m_count[2];          /* +844 their rows */
    QMultiLineEdit* m_edit;              /* +852 the label */
    int             m_speed;             /* +856 */
    QString         m_yp;                /* +860 what add() gets */
    QString         m_yp2;               /* +864 and a solvent besides */
    double          m_mol[2];            /* +872 */
    double          m_zhiliang[2];       /* +888 */
    double          m_tiji[2];           /* +904 */
    vlColorLabel*   m_color;             /* +920 */
    QGroupBox*      m_editBox;           /* +924 */
};

#endif /* VLCCASEATTR_H */
