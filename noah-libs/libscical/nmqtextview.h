/*
 * NMQTextView -- QTextView with the NoMobile meta-object (libscical.so).
 *
 * Reconstructed from the vendor binary. A bare QTextView subclass: no data members and no
 * method overrides beyond the destructor and the meta-object functions.
 */
#ifndef SCICAL_NMQ_TEXT_VIEW_H
#define SCICAL_NMQ_TEXT_VIEW_H

#include <qtextview.h>

class NMQTextView : public QTextView
{
    Q_OBJECT
public:
    NMQTextView( QWidget *parent, const char *name );
    ~NMQTextView();
};

#endif
