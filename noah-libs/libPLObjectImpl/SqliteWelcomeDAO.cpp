#include "SqliteDAO.h"
#include "SqliteDBManager.h"
#include "PLObjectImpl.h"
#include <qtextcodec.h>
#include <stdio.h>
#include <stdlib.h>

List<WelcomeWord> *SqliteWelcomeDAO::getAllWelcomeWords()
{
    QString text;
    QString sound;
    QString emotion;
    int rows;
    int cols;
    char **result;
    char *sql = sqlite3_mprintf("SELECT %q,%q,%q,%q,%q FROM %q", C_WELCOMENO, C_TYPENO, C_TEXT, C_SOUNDPATH, C_EMOTIONPATH,
                                T_WELCOMES);

    SqliteDBManager::createInstance()->open();

    int rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);

    sqlite3_free(sql);
    if (rc != SQLITE_OK || rows <= 0) {
        printf("getAllWelcomeWords error\n");
        sqlite3_free_table(result);
        SqliteDBManager::createInstance()->close();
        return 0;
    }

    List<WelcomeWord> *words = new List<WelcomeWord>;

    for (int i = 0; i < rows; i++) {
        int id = atoi(result[(i + 1) * cols]);
        int type = atoi(result[(i + 1) * cols + 1]);

        text = QString::fromUtf8(result[(i + 1) * cols + 2]);
        sound = QString::fromUtf8(result[(i + 1) * cols + 3]);
        emotion = QString::fromUtf8(result[(i + 1) * cols + 4]);
        words->append(new WelcomeWordImpl(id, type, text, sound, emotion));
    }
    sqlite3_free_table(result);
    SqliteDBManager::createInstance()->close();
    return words;
}

SqliteWelcomeDAO::SqliteWelcomeDAO()
{
    Init();
}

/* Fills the table if it is empty. The types: 0 last seen today, 1 yesterday, 2 two days ago,
   3 longer. */
bool SqliteWelcomeDAO::Init()
{
    int rows;
    int cols;
    char **result;
    int types[] = {0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3};
    QString texts[] = {
        QTextCodec::codecForName("gbk")->toUnicode("Hi！刚刚分开又见面啦！你可真努力呀！不过努力之余也别忘了要保护好自己的眼睛哦！加油！"),
        QTextCodec::codecForName("gbk")->toUnicode("嘿，又见到你了，真的很有干劲哦！努力吧！奋斗吧！开始吧！Yeah！"),
        QTextCodec::codecForName("gbk")->toUnicode("未来的小博士！学习诚可贵，休息价也高，不要废寝忘食哦！"),
        QTextCodec::codecForName("gbk")->toUnicode("来吧！让我们再次练习！坚持下去，相信你一定会成功的！"),
        QTextCodec::codecForName("gbk")->toUnicode("Well done！很刻苦呀！但适当的休息也是必要的哦，先打开窗呼吸一下新鲜空气我们再开始吧！"),
        QTextCodec::codecForName("gbk")->toUnicode("Hi！天天学英语，天天好心情! 赶快进入今天的学习吧！"),
        QTextCodec::codecForName("gbk")->toUnicode("好的开始是成功的一半，你真的很努力呀！Wish you success！"),
        QTextCodec::codecForName("gbk")->toUnicode("呵呵，看起来今天你也是劲头十足呢！准备好了吗？让我们开始吧！"),
        QTextCodec::codecForName("gbk")->toUnicode("今天要继续加油哦，快开始吧！"),
        QTextCodec::codecForName("gbk")->toUnicode("恒心是学习的关键哟!要反复的练习、练习、再练习，一定会有很多收获的。抓紧时间，咱们开始吧！"),
        QTextCodec::codecForName("gbk")->toUnicode("昨天没来练习哟！不过没关系，认真仔细的回忆一下，然后开始今天的学习之旅吧！"),
        QTextCodec::codecForName("gbk")->toUnicode("咦？昨天没有来哦！那今天咱们可要加把劲儿了，争取把昨天漏掉的都补回来！Are you ready？Let's go！"),
        QTextCodec::codecForName("gbk")->toUnicode("最近功课有点忙吧，昨天都没来练习哟！今天可要加把劲儿了！"),
        QTextCodec::codecForName("gbk")->toUnicode("学习是场持久战，你可不能偷懒哟！以后每天都要来练习呀!"),
        QTextCodec::codecForName("gbk")->toUnicode("又是新的一天了，要更加努力呀！"),
        QTextCodec::codecForName("gbk")->toUnicode("哇！你好久都没来了，单词还记得吗？千万别做学习的小懒虫呀！一定要有恒心哦！"),
        QTextCodec::codecForName("gbk")->toUnicode("嘿!你可有几天没来了呀，都有些生疏了呢！英语学习要勤奋，以后要更加努力哦!"),
        QTextCodec::codecForName("gbk")->toUnicode("好几天没有来了，要批评一下你哦，学习可是件不能偷懒的事呢！每天坚持练，进步才能看得见哦！"),
        QTextCodec::codecForName("gbk")->toUnicode("Hi！不管多忙都要坚持学习哟！只要肯努力一定会有收获的！"),
        QTextCodec::codecForName("gbk")->toUnicode("Z'ZZZZ'Z'，很长时间没来练习了，都结出蜘蛛网了。这样下去可不行呀！要做有恒心的好孩子哦！"),
    };
    QString sounds[] = {
        "S0_1", "S0_2", "S0_3", "S0_4", "S0_5",
        "S1_1", "S1_2", "S1_3", "S1_4", "S1_5",
        "S2_1", "S2_2", "S2_3", "S2_4", "S2_5",
        "S3_1", "S3_2", "S3_3", "S3_4", "S3_5",
    };
    QString emotions[] = {
        "pl_emotion_tongue.gif", "pl_emotion_thumbup.gif", "pl_emotion_tongue.gif", "pl_emotion_thumbup.gif",
        "pl_emotion_twinkle.gif", "pl_emotion_smile.gif", "pl_emotion_thumbup.gif", "pl_emotion_smile.gif",
        "pl_emotion_smile.gif", "pl_emotion_twinkle.gif", "pl_emotion_smile.gif", "pl_emotion_encourage.gif",
        "pl_emotion_encourage.gif", "pl_emotion_smile.gif", "pl_emotion_smile.gif", "pl_emotion_upset.gif",
        "pl_emotion_upset.gif", "pl_emotion_angry.gif", "pl_emotion_upset.gif", "pl_emotion_upset.gif",
    };
    char *sql = sqlite3_mprintf("BEGIN IMMEDIATE TRANSACTION Trans_getAllWelcomeWords");

    SqliteDBManager::createInstance()->open();

    int rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);

    sqlite3_free(sql);
    if (rc != SQLITE_OK) {
        printf(" sqlite3_errmsg:%s\n", sqlite3_errmsg(SqliteDBManager::createInstance()->Handle()));
        printf("create table error! error code = %d\n", rc);
        /* RE: vendor: the database stays open here */
        return FALSE;
    }
    sql = sqlite3_mprintf("SELECT COUNT(*) FROM %q", T_WELCOMES);
    rc = sqlite3_get_table(SqliteDBManager::createInstance()->Handle(), sql, &result, &rows, &cols, 0);
    sqlite3_free(sql);
    if (rc != SQLITE_OK || rows <= 0) {
        printf("get welcome count error\n");
        sqlite3_free_table(result);
        rollback_trans("Trans_getAllWelcomeWords");
        SqliteDBManager::createInstance()->close();
        return FALSE;
    }

    int count = 0;

    if (result[cols])
        count = atoi(result[cols]);
    sqlite3_free_table(result);
    if (count <= 0) {
        for (int i = 0; i < 20; i++) {
            sql = sqlite3_mprintf("INSERT INTO %q(%q,%q,%q,%q) VALUES(%d,'%q','%q','%q')", T_WELCOMES, C_TYPENO, C_TEXT,
                                  C_SOUNDPATH, C_EMOTIONPATH, types[i], (const char *)texts[i].utf8(),
                                  (const char *)sounds[i].utf8(), (const char *)emotions[i].utf8());
            printf("%s\n", sql);
            rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
            sqlite3_free(sql);
            if (rc != SQLITE_OK) {
                printf("insert WelcomeWord error!\n");
                rollback_trans("Trans_getAllWelcomeWords");
                SqliteDBManager::createInstance()->close();
                return FALSE;
            }
        }
    }
    sql = sqlite3_mprintf("COMMIT TRANSACTION Trans_getAllWelcomeWords");
    rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);
    sqlite3_free(sql);
    if (rc != SQLITE_OK) {
        printf(" sqlite3_errmsg:%s\n", sqlite3_errmsg(SqliteDBManager::createInstance()->Handle()));
        printf("Trans_getAllWelcomeWords error! error code = %d\n", rc);
        SqliteDBManager::createInstance()->close();
        return FALSE;
    }
    SqliteDBManager::createInstance()->close();
    return TRUE;
}

SqliteWelcomeDAO::~SqliteWelcomeDAO()
{
}

void SqliteWelcomeDAO::rollback_trans(const char *name)
{
    char *sql = sqlite3_mprintf("ROLLBACK TRANSACTION %q", name);
    int rc = sqlite3_exec(SqliteDBManager::createInstance()->Handle(), sql, 0, 0, 0);

    sqlite3_free(sql);
    if (rc != SQLITE_OK) {
        printf(" sqlite3_errmsg:%s\n", sqlite3_errmsg(SqliteDBManager::createInstance()->Handle()));
        printf("rollback_trans error! error code = %d\n", rc);
    }
}
