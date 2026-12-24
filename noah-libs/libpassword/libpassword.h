// libpassword: asks for the password of the user, the games or the parents.
#ifndef LIBPASSWORD_H
#define LIBPASSWORD_H

class QWidget;

enum T_PasswordType { UserPassword, GamePassword, ParentPassword };

// TRUE: no password is set, or it was entered.
extern "C" bool judgePassword( T_PasswordType type, QWidget *parent );

#endif
