/* vlcsearchonname.h: asks for the name of a reagent to look for (查找). */
#ifndef VLCSEARCHONNAME_H
#define VLCSEARCHONNAME_H

#include "nk2dialog.h"
#include "vlcpub.h"

class QLineEdit;
class QPushButton;

class vlcSearchOnName : public NK2Dialog
{
    Q_OBJECT
public:
    vlcSearchOnName(QWidget* parent = 0, const char* name = 0);
    ~vlcSearchOnName();

    QString getName();

public slots:
    void saveData();

private:
    QLineEdit*   m_edit;       /* +236 */
    QPushButton* m_ok;         /* +240 */
    QPushButton* m_cancel;     /* +244 */
    QString      m_name;       /* +248 */
};

#endif /* VLCSEARCHONNAME_H */
