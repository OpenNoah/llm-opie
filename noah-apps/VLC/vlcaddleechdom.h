/* vlcaddleechdom.h: the dialog that adds a reagent to a container (添加药品), one page for each state. */
#ifndef VLCADDLEECHDOM_H
#define VLCADDLEECHDOM_H

#include "nk2dialog.h"
#include "vlcpub.h"

class QPushButton;
class QTabWidget;
class QVBox;
class vlcAddLeechdomItem;

class vlcAddLeechdom : public NK2Dialog
{
    Q_OBJECT
public:
    vlcAddLeechdom(bool more, QWidget* parent = 0, const char* name = 0);
    ~vlcAddLeechdom();

    /* The reagent that was added, with its amount in mol and in g and its volume; for a solution first the
     * solute, then the water. */
    int getAddYp(QString* name, double* mol, double* zhiliang, double* tiji,
                 QString* name2, double* mol2, double* zhiliang2, double* tiji2);

public slots:
    void addLeechdom();
    void createData(QWidget* page);

private:
    QTabWidget*         m_tab;           /* +236 */
    QPushButton*        m_ok;            /* +240 */
    QPushButton*        m_cancel;        /* +244 */
    QVBox*              m_page[6];       /* +248 */
    vlcAddLeechdomItem* m_item[6];       /* +272 */
    bool                m_added;         /* +296 */
    bool                m_created[6];    /* +297 */
    QString             m_name;          /* +304 */
    QString             m_name2;         /* +308 */
    double              m_mol;           /* +312 */
    double              m_mol2;          /* +320 */
    double              m_zhiliang;      /* +328 */
    double              m_zhiliang2;     /* +336 */
    double              m_tiji;          /* +344 */
    double              m_tiji2;         /* +352 */
    bool                m_more;          /* +360 the dialog stays open */
};

#endif /* VLCADDLEECHDOM_H */
