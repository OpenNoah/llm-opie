#ifndef SOUNDEFFECTER_H
#define SOUNDEFFECTER_H

#include <qobject.h>

// The sounds of the pen. RE: nothing in the program makes one
class SoundEffecter : public QObject
{
    Q_OBJECT
public:
    SoundEffecter();
    ~SoundEffecter();

public slots:
    void penDown();
    void penSound();
    void cancelPenSound();

private:
    bool m_ready;
};

extern SoundEffecter *gSoundEffecter;

#endif
