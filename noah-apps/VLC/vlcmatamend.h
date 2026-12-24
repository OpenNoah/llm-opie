/* vlcmatamend.h: the amount of a reagent in a container (修改), in mol or in g. */
#ifndef VLCMATAMEND_H
#define VLCMATAMEND_H

#include "nk2dialog.h"
#include "vlcpub.h"
#include <qbuttongroup.h>

class QLabel;
class QPushButton;
class QRadioButton;
class VLMNumLineEdit;

class vlcMatAmend : public NK2Dialog
{
    Q_OBJECT
public:
    vlcMatAmend(QString yp, QString mol, QString zhiliang, QWidget* parent = 0, const char* name = 0);
    ~vlcMatAmend();

    void getData(double* mol, double* zhiliang);

public slots:
    void saveData();
    void clicked(int no);

private:
    QLabel*         m_nameLabel;      /* +236 */
    VLMNumLineEdit* m_molEdit;        /* +240 */
    VLMNumLineEdit* m_zhiliangEdit;   /* +244 */
    QRadioButton*   m_molRadio;       /* +248 */
    QRadioButton*   m_zhiliangRadio;  /* +252 */
    QPushButton*    m_ok;             /* +256 */
    QPushButton*    m_cancel;         /* +260 */
    QButtonGroup    m_group;          /* +264 */
    double          m_mol;            /* +512 */
    double          m_zhiliang;       /* +520 */
    QString         m_name;           /* +528 */
};

#endif /* VLCMATAMEND_H */
