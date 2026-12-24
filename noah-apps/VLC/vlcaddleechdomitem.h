/* vlcaddleechdomitem.h: one page of vlcAddLeechdom: the reagents of one state and the amount to add, in mol, in g or
 * in ml. */
#ifndef VLCADDLEECHDOMITEM_H
#define VLCADDLEECHDOMITEM_H

#include <qbuttongroup.h>
#include <qstring.h>
#include <qwidget.h>
#include "vlcpub.h"

class QLabel;
class QLineEdit;
class QPushButton;
class QRadioButton;
class VLMNumLineEdit;
class vlcTable;

class vlcAddLeechdomItem : public QWidget
{
    Q_OBJECT
public:
    /* kind: 0 solids, 1 liquids, 2 gases, 3 solutes, 4 solutions, 5 ions */
    vlcAddLeechdomItem(int kind, QWidget* parent = 0, const char* name = 0);
    ~vlcAddLeechdomItem();

    void createValue(int kind);      /* fills the table */
    bool saveData();                 /* adds the reagent to myrq[adjust_no] */
    int  getAddYp(QString* name, double* mol, double* zhiliang, double* tiji,
                  QString* name2, double* mol2, double* zhiliang2, double* tiji2);

public slots:
    void choicePg(int no);           /* 0 by mol, 1 by mass, 2 by volume */
    void celChange(int row, int col);
    void searchLeechdom();
    void setSearchBut(const QString& s);

private:
    bool getDoubleValue(VLMNumLineEdit* edit, double* v);
    int  addOneAdd();

    vlcTable*       m_table;            /* +156 */
    QLineEdit*      m_nameEdit;         /* +160 */
    QButtonGroup    m_group;            /* +164 */
    int             m_count;            /* +408 the reagents in the table */
    int             m_kind;             /* +412 */
    QRadioButton*   m_tijiRadio;        /* +416 */
    QRadioButton*   m_molRadio;         /* +420 */
    QRadioButton*   m_zhiliangRadio;    /* +424 */
    VLMNumLineEdit* m_tijiEdit;         /* +428 */
    VLMNumLineEdit* m_molEdit;          /* +432 for a solution its concentration */
    VLMNumLineEdit* m_zhiliangEdit;     /* +436 */
    QLabel*         m_nameLabel;        /* +440 */
    QLabel*         m_molUnit;          /* +444 */
    QLabel*         m_zhiliangUnit;     /* +448 */
    QLabel*         m_tijiUnit;         /* +452 */
    QLabel*         m_nongduLabel;      /* +456 */
    QString         m_name;             /* +460 */
    QString         m_name2;            /* +464 */
    double          m_mol;              /* +472 */
    double          m_mol2;             /* +480 */
    double          m_zhiliang;         /* +488 */
    double          m_zhiliang2;        /* +496 */
    double          m_tiji;             /* +504 */
    double          m_tiji2;            /* +512 */
    QPushButton*    m_search;           /* +520 */
};

#endif /* VLCADDLEECHDOMITEM_H */
