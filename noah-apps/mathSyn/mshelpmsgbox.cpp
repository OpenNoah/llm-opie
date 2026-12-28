#include "mshelpmsgbox.h"
#include "msglobal.h"
#include <qlayout.h>
#include <qtextbrowser.h>
#include <qtextview.h>
#include <iostream>

MSHelpMsgBox::MSHelpMsgBox(QWidget *parent, const char *name)
    : NMQDialog(parent, name)
{
    clearWFlags(WStyle_ContextHelp);
    if (!name)
        setName("MSHelpMsgBox");
    setCaption(tr("提示"));
    setFont(QFont("times", 16));
    SetCustomButtons(0);
    m_pView = new QTextView(this, "textView");
    m_pView->setText("");
    m_pView->setTextFormat(RichText);
    m_pBrowser = new QTextBrowser(this, "browser");
    m_pBrowser->hide();
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(m_pView);
    layout->addWidget(m_pBrowser);
    m_strText = QString::null;
}

MSHelpMsgBox::~MSHelpMsgBox()
{
}

void MSHelpMsgBox::setPromptContent(int type)
{
    m_pBrowser->hide();
    m_pView->show();
    switch (type) {
    case 1:
        m_strText = tr("\t\t当我们学习了大量的知识后，知识遗忘会给我们增加很多烦恼，那为什么会出现这样的情况呢？<br/> \t原因不外乎这些：1.没有深刻理解知识，找到知识间的内在联系，形成知识网，所以当我们提取知识的时候就会遇到麻烦。\t2.没有养成良好的学习习惯，没有有计划的去复习回顾，练习应用。<br/> \t找到原因后自然就会想到克服的办法，孔子曾讲过“学而时习之，不亦乐乎”“温故而知新，可以为师矣”，当我们学习了新知识后，要找一找它和已学知识的联系，把它安在已形成的知识链上，在记忆的时候，多动动脑筋，看看是否可以找到一些小规律，抓住重点来记忆，此外，我们还要有意识有计划的复习回顾，并作一些相关的习题来应用哦。");
        break;
    case 2:
        m_strText = tr("\t\t当你对题目的题干理解不清，不知题目所言；或者是思路不明，不知从何下手，或者是做到一半便不知如何继续，或者按自己方法做出错误答案，但自己又找不到错误的原因时，或者计算繁琐，算不出最终结果......你就可以将题目保存于此，同时别忘了努力探索，看看是不是能自己解决问题呀。");
        break;
    case 3:
        m_strText = tr("\t\t这是我们平时练习中常犯的错误，可能是审题有误，也可能计算错误，也可能出现笔误，或者是思维的瞬间错位......千万不要掉以轻心啊，否则关键时候会吃大亏。<br/> \t克服粗心的办法就是我们要重视所做的每道练习，从每道习题做起，会做的题保证不做错，常此以往，养成习惯后，你会发现从中你会受益匪浅。");
        break;
    case 4:
        m_strText = tr("\t\t如果你认为此题是重点难点知识巧妙综合，或者是解题思路典型有代表性，可归纳出一般模型，或者是新近的中考题（或相关的类题），或者此题可以一题多解，培养你的发散思维......那么请你把它收集于此。");
        break;
    case 5:
        m_strText = tr("\t\t数学最讲究严密，如果你做题时，出现考虑不周的情况，说明你的知识还存在缺陷，对于没考虑到的情况要好好理解，分析漏掉它的原因，保存起来，以后要经常回顾。");
        break;
    case 6:
        m_strText = tr("\t\t当本来能正确的题目错误时，说明你精力不够集中，下次记得要专心做题哦！");
        break;
    default:
        m_strText = QString::null;
        break;
    }
}
