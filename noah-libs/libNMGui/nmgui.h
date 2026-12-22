/*
 * nmgui.h: the part of libNMGui that the dictionary apps use. The library
 * ships without a header: the classes follow libNMGui's own symbols and
 * vtables (sizes from the vendor's operator new calls), the parameter and
 * enumerator names are ours.
 */
#ifndef NMGUI_H
#define NMGUI_H

#include <qtextview.h>

/* QTextView with text selection and image clicks (vtable = QTextView's: no
 * new virtuals; 196 bytes = sizeof(QTextView), no data members). */
class NMQTextView : public QTextView
{
    Q_OBJECT
public:
    enum TextSelectionMethod { SelectByTap, SelectByDrag };    /* names ours */

    NMQTextView(QWidget *parent = 0, const char *name = 0);

    void setText(const QString &text);
    void setTextFormat(Qt::TextFormat f);
    void clearSelection();
    void setPageKeyEnabled(bool on);
    QString visibleText() const;

signals:
    void textSelected(const QString &, const QRect &, const QPoint &,
                      NMQTextView::TextSelectionMethod);
    void imageClicked(unsigned int);
};

/* The interface AutoScreen reads the screen through (no symbols of its own:
 * the vtable is emitted where it is used). */
class TTSPlayer
{
public:
    virtual void playTTS(QString text, bool b) = 0;
};

/* Reads the text view aloud page by page (56 bytes). */
class AutoScreen : public QObject
{
    Q_OBJECT
public:
    AutoScreen();
    void procScrollScreen(NMQTextView *view, TTSPlayer *player);
    void stopTimer();
private:
    char m_priv[56 / 4 * sizeof(void *) - sizeof(QObject)];
signals:
    void finishAutoScreen();
};

#endif
