#ifndef NK2INPUTDIALOG_H
#define NK2INPUTDIALOG_H

#include "nk2dialog.h"
#include <qstring.h>
#include <qlineedit.h>   /* QLineEdit::EchoMode — the getText param */

class QSpinBox;
class QComboBox;
class QWidgetStack;
class QPushButton;
class QFrame;

class NK2InputDialog : public NK2Dialog
{
    Q_OBJECT
public:
    enum Type { Line, Spin, Combo, EditCombo };   /* 0/1/2/3 — the setType switch */

    NK2InputDialog(const QString& caption, QWidget* parent = 0,
                   const char* name = 0, bool modal = false, Type type = Line);
    ~NK2InputDialog();

    static QPixmap* s_pPixmap;

    QLineEdit* lineEdit() const;
    QSpinBox*  spinBox() const;
    QComboBox* comboBox() const;
    QComboBox* editableComboBox() const;

    Type type() const;                    /* uncalled in VLP */
    static void setBoxPixmap(const QPixmap& pm);   /* uncalled in VLP, name ours */

    void setType(Type type);

    static QString getText(const QString& caption, const QString& text,
                           QLineEdit::EchoMode echoMode, const QString& prefill,
                           bool* ok, QWidget* parent = 0,
                           const char* name = 0);

    /* Nobody calls it. Qt's QInputDialog. */
    static QString getText(const QString& caption, const QString& label,
                           const QString& text, bool* ok = 0,
                           QWidget* parent = 0, const char* name = 0);

    static int getInteger(const QString& caption, const QString& label,
                          int num = 0, int from = -2147483647,
                          int to = 2147483647, int step = 1, bool* ok = 0,
                          QWidget* parent = 0, const char* name = 0);

    static double getDouble(const QString& caption, const QString& label,
                            double num = 0, double from = -2147483647,
                            double to = 2147483647, int decimals = 1,
                            bool* ok = 0, QWidget* parent = 0,
                            const char* name = 0);

    static QString getItem(const QString& caption, const QString& label,
                           const QStringList& list, int current = 0,
                           bool editable = TRUE, bool* ok = 0,
                           QWidget* parent = 0, const char* name = 0);

private slots:
    void textChanged(const QString&);
    void tryAccept();

private:
    struct Hub {
        QFrame*       frame;            /* +0  — the QFrame container */
        QLineEdit*    lineEdit;         /* +4 */
        QSpinBox*     spinBox;          /* +8 */
        QComboBox*    comboBox;         /* +12 */
        QComboBox*    editableComboBox; /* +16 */
        QPushButton*  okButton;         /* +20 — 确定 */
        QWidgetStack* stack;            /* +24 — the QWidgetStack */
        int           type;             /* +28 — the setType store */
    };
    Hub* m_hub;   /* +236 — the first own member (NK2Dialog ends at +236) */
};

#endif /* NK2INPUTDIALOG_H */