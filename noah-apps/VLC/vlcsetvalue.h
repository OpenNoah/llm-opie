/* vlcsetvalue.h: names the variables that follow the amount of a reagent in mol and in g (为实验数据定义变量). It
 * works on tmp_myrq and tmp_myallbl, the copies vlcCaseAttr edits. */
#ifndef VLCSETVALUE_H
#define VLCSETVALUE_H

#include "nk2dialog.h"
#include "vlcpub.h"

class QLabel;
class QLineEdit;
class QPushButton;

class vlcSetValue : public NK2Dialog
{
    Q_OBJECT
public:
    vlcSetValue(int no, QWidget* parent = 0, const char* name = 0);
    ~vlcSetValue();

public slots:
    void saveData();

private:
    QLabel*      m_nameLabel;      /* +236 */
    QLineEdit*   m_mol;            /* +240 */
    QLineEdit*   m_zhiliang;       /* +244 */
    QPushButton* m_ok;             /* +248 */
    QPushButton* m_cancel;         /* +252 */
    QString      m_ypName;         /* +256 */
    QString      m_zhiliangName;   /* +260 */
    QString      m_molName;        /* +264 */
    int          m_no;             /* +268 the reagent in the container */
};

#endif /* VLCSETVALUE_H */
