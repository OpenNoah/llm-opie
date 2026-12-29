/* The lessons of animations (.nwe) as packages: the list of files is a package, a file is a
   category, 30 of its words are a group and 5 a division.
   RE: the names of the classes and functions are the vendor's, those of the members ours. */
#ifndef NFLASH_H
#define NFLASH_H

#include <qvaluelist.h>
#include "PLObject.h"

enum { NFLASH_ITEMS = 1000, WORDS_IN_GROUP = 30, WORDS_IN_DIVISION = 5, DIVISIONS_IN_GROUP = 6 };

class NFlashFile : public Category
{
public:
    NFlashFile(int index, Package *package);
    NFlashFile(int id, int index, Package *package);
    ~NFlashFile();
    Package *ownerPackage();
    QString getName();
    List<Group> *getGroups();
    int getIndex();
    bool inherits(const char *name) const;
    virtual int getID();

    QString getHeadword(int index);
    QByteArray *getPronunciation(int index);
    QString getExplain(int index);
    int getWordCount();
    QString getFilePath();
    QString getFileMd5();

    // where the three parts of a word are in the decrypted file
private:
    QString NewPath(QString text);
    int DecodeFile(QString path, QString newPath);
    void ReadFile(QString path, unsigned char **data, unsigned long *size);
    int WriteFile(QString path, unsigned char *data, unsigned long size);
    int AnasyleFile(QString path, int offset, char *data, int size);
    bool FileExist(QString path);

    int m_id;
    int m_index;
    Package *m_package;
    int m_count;
    unsigned int m_table[NFLASH_ITEMS]; /* 6 of each word: place and size of head, explanation, sound */
};

class NFlashFileTransient : public NFlashFile
{
public:
    NFlashFileTransient(int index, Package *package);
    ~NFlashFileTransient();
    List<Group> *getGroups();
    bool inherits(const char *name) const;

private:
    List<Group> *m_groups;
};

class NFlashFileListItem
{
public:
    NFlashFileListItem();
    NFlashFileListItem(QString path, QString md5);
    QString filePath();
    QString md5();

private:
    QString m_path;
    QString m_md5;
};

class NFlashFileList : public Package
{
public:
    NFlashFileList();
    NFlashFileList(int id);
    ~NFlashFileList();
    int getMID();
    QString getVersion();
    QString getName();
    QString getPath();
    List<Category> *getCategories();
    List<CategoryMap> *getCategoryMaps();
    bool inherits(const char *name) const;
    virtual int getID();

    int update();
    NFlashFileListItem *getItem(int index);
    int getItemCount();
    QString AddVersionNo(QString version, int major, int minor);

private:
    int m_id;
    QString m_version;
    QValueList<NFlashFileListItem> *m_items;
};

class NFlashFileListTransient : public NFlashFileList
{
public:
    NFlashFileListTransient();
    ~NFlashFileListTransient();
    List<Category> *getCategories();
    bool inherits(const char *name) const;

private:
    List<Category> *m_categories;
};

class NFlashWord : public Word
{
public:
    NFlashWord(int index, Division *division);
    NFlashWord(int id, int index, Division *division);
    ~NFlashWord();
    Division *ownerDivision();
    QString getHeadword();
    QByteArray *getPronunciation();
    QString getExplain();
    int getIndex();
    bool inherits(const char *name) const;
    virtual int getID();

private:
    int m_index;
    Division *m_division;
    int m_id;
};

class NFlashWordTransient : public NFlashWord
{
public:
    NFlashWordTransient(int index, Division *division);
    ~NFlashWordTransient();
    bool inherits(const char *name) const;
};

class NFlashWordDivision : public Division
{
public:
    NFlashWordDivision(int index, Group *group);
    NFlashWordDivision(int id, int index, Group *group);
    Group *ownerGroup();
    int getIndex();
    List<Word> *getWords();
    bool inherits(const char *name) const;
    virtual int getID();

private:
    int m_index;
    Group *m_group;
    int m_id;
};

class NFlashWordDivisionTransient : public NFlashWordDivision
{
public:
    NFlashWordDivisionTransient(int index, Group *group);
    ~NFlashWordDivisionTransient();
    List<Word> *getWords();
    bool inherits(const char *name) const;

private:
    List<Word> *m_words;
};

class NFlashWordGroup : public Group
{
public:
    NFlashWordGroup(int index, Category *category);
    NFlashWordGroup(int id, int index, Category *category);
    ~NFlashWordGroup();
    Category *ownerCategory();
    int getIndex();
    QString getName();
    GroupExercise *getExerciseStat(Account *account);
    List<Division> *getDivisions();
    bool inherits(const char *name) const;
    GroupTestLevel *getTestLevel(Account *account);
    virtual int getID();

private:
    int m_index;
    Category *m_category;
    int m_id;
};

class NFlashWordGroupTransient : public NFlashWordGroup
{
public:
    NFlashWordGroupTransient(int index, Category *category);
    ~NFlashWordGroupTransient();
    List<Division> *getDivisions();
    bool inherits(const char *name) const;

private:
    List<Division> *m_divisions;
};

#endif
