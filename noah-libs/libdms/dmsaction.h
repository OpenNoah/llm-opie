#ifndef DMSACTION_H
#define DMSACTION_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include <qaction.h>
#include <qstring.h>

class QIconSet;
class QObject;

class DMSAction : public QAction
{
    Q_OBJECT
public:
    DMSAction(QObject *, const char *, bool);
    DMSAction(QString, QObject *, const char *, bool);
    DMSAction(const QString &, const QIconSet &, const QString &, int, QObject *, const char *,
              bool);
    DMSAction(const QString &, const QString &, int, QObject *, const char *, bool);
    virtual ~DMSAction();
    void activate();

public slots:
    void emitActivate();

signals:
    void signalActivated(QString);

public:
    QString                 m_40;
};

#endif
