#ifndef GROUPTESTLEVEL_H
#define GROUPTESTLEVEL_H

class Account;
class Group;

// The learner's level in a group
class GroupTestLevel
{
public:
    virtual ~GroupTestLevel() {}
    virtual Account *getAccount() const = 0;
    virtual Group *getGroup() const = 0;
    virtual int getLevel() const = 0;
    virtual int getRise() const = 0;
};

#endif
