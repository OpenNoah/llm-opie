#ifndef CLEARHISTORYCONTROL_H
#define CLEARHISTORYCONTROL_H

class ClearHistoryUI;
class NMMessageBoxUI;

class ClearHistoryControl
{
public:
    ClearHistoryControl();
    virtual ~ClearHistoryControl();
    void showView();
    void closeView();
    void clearHistory(int what);        // 1 exercises, 2 stamps, 4 tests, 8 packages

private:
    ClearHistoryUI *m_ui;
    NMMessageBoxUI *m_message;
};

#endif
