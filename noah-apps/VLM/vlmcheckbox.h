#ifndef VLMCHECKBOX_H
#define VLMCHECKBOX_H

#include <qcheckbox.h>

class QWidget;

/* vlmCheckBox: the dialogs' check box, a QCheckBox that keeps its own state and reports it with pReleased()
 * Vendor unit from 0x492de0; 176 bytes. */
class vlmCheckBox : public QCheckBox
{
    Q_OBJECT
public:
    bool isChecked();
    void setChecked(bool a1);
    void setChecked(int a1);
    void setChecked(long a1);
    void setChecked(double k);
    vlmCheckBox(int size, const QString& text, QWidget* parent, const char* name = 0);
    ~vlmCheckBox();

signals:
    void pReleased();

public slots:
    void vlmReleased();

private:
    bool             m_b172; /* +172 */
};

#endif /* VLMCHECKBOX_H */
