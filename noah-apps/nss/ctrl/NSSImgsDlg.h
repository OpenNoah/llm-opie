#ifndef NSSIMGSDLG_H
#define NSSIMGSDLG_H

#include <iostream>
#include "NSSQDialog.h"
#include "mycdqlabel.h"

class QLabel;

// A small picture in the text of a question, a click opens NSSImgsDlg.
class NSSImgLabel : public MyCDQLabel
{
    Q_OBJECT
public:
    NSSImgLabel( QWidget *parent = 0, const char *name = 0 );
    ~NSSImgLabel();

    void setLabelName( QString name );
    void setBorderColor( const QColor &color );

protected:
    virtual void mouseReleaseEvent( QMouseEvent *e );

private:
    QString m_file;
};

// Shows a picture of a question, smaller and larger.
class NSSImgsDlg : public NSSQDialog
{
    Q_OBJECT
public:
    NSSImgsDlg( QWidget *parent = 0, const char *name = 0 );
    ~NSSImgsDlg();

    void setText( QString file );
    virtual int exec();

public slots:
    void zoomInImg();
    void zoomOutImg();

private:
    void initUI();

    QLabel *m_pImage;
    float   m_scale;
    int     m_width;
    int     m_height;
};

#endif
