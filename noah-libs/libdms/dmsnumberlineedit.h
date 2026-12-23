#ifndef DMSNUMBERLINEEDIT_H
#define DMSNUMBERLINEEDIT_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include <qlineedit.h>
#include <qstring.h>

class QKeyEvent;
class QWidget;

class DMSNumberLineEdit : public QLineEdit
{
    Q_OBJECT
public:
    DMSNumberLineEdit(QWidget *parent = 0, const char *name = 0);
    DMSNumberLineEdit(const QString &, QWidget *parent = 0, const char *name = 0);
    virtual ~DMSNumberLineEdit();
    virtual void keyPressEvent(QKeyEvent *);
    void setMaxValue(double);

public:
    int                     m_204;    // not seen in use
    double                  m_208;
    bool                    m_216;
    bool                    m_217;
    bool                    m_218;
    int                     m_220;    // not seen in use
};

#endif
