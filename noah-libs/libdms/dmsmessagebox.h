#ifndef DMSMESSAGEBOX_H
#define DMSMESSAGEBOX_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include "nmqdialog.h"

class QTextView;
class QWidget;

class DMSMessageBox : public NMQDialog
{
    Q_OBJECT
public:
    DMSMessageBox(QWidget *parent = 0, const char *name = 0);
    virtual ~DMSMessageBox();
    void setArithmetic(int);

    static bool s_bInitialed;    // 1 bytes
    static int s_iIntersectType;    // 4 bytes
    static int s_iAreaType;    // 4 bytes
    static int s_iPerimeterType;    // 4 bytes
    static int s_iTangentLineType;    // 4 bytes
    static int s_iRadiusType;    // 4 bytes

public:
    QTextView *             m_212;
};

#endif
