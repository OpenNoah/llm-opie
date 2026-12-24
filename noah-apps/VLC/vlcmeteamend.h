/* vlcmeteamend.h: adds or changes a reagent of the reagent file. */
#ifndef VLCMETEAMEND_H
#define VLCMETEAMEND_H

#include "nk2dialog.h"
#include "vlcpub.h"
#include <qcolor.h>

class QLineEdit;
class QPushButton;
class VLMNumLineEdit;
class vlColorLabel;

class vlcMeteAmend : public NK2Dialog
{
    Q_OBJECT
public:
    /* symbol is null for a new reagent. */
    vlcMeteAmend(QString title, QString symbol, double fenziliang, int huahejia, double rongjiedu, QColor color,
                 QWidget* parent = 0, const char* name = 0);
    ~vlcMeteAmend();

    double  getFZL();
    int     getHHJ();
    double  getRJD();
    QString getName();
    QColor  getColor();

public slots:
    void saveData();

private:
    QLineEdit*      m_nameEdit;        /* +236 */
    VLMNumLineEdit* m_fenziliangEdit;  /* +240 */
    VLMNumLineEdit* m_huahejiaEdit;    /* +244 */
    VLMNumLineEdit* m_rongjieduEdit;   /* +248 */
    vlColorLabel*   m_colorLabel;      /* +252 */
    QPushButton*    m_ok;              /* +256 */
    QPushButton*    m_cancel;          /* +260 */
    double          m_fenziliang;      /* +264 */
    double          m_rongjiedu;       /* +272 */
    int             m_huahejia;        /* +280 */
    QColor          m_color;           /* +284 */
    QString         m_name;            /* +292 */
};

#endif /* VLCMETEAMEND_H */
