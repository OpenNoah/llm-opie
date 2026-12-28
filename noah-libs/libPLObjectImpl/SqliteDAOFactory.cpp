#include "SqliteDAO.h"

DAOFactory *gDAOFactory = 0;

SqliteDAOFactory::SqliteDAOFactory()
{
    gDAOFactory = this;
}

AccountDAO *SqliteDAOFactory::createProductAccountDAO()
{
    return new SqliteAccountDAO;
}

ResourceDAO *SqliteDAOFactory::createProductResourceDAO()
{
    return new SqliteResourceDAO;
}

WelcomeDAO *SqliteDAOFactory::createProductWelcomeDAO()
{
    return new SqliteWelcomeDAO;
}

ExerciseDAO *SqliteDAOFactory::createProductExerciseDAO()
{
    return new SqliteExerciseDAO;
}

StampDAO *SqliteDAOFactory::createProductStampDAO()
{
    return new SqliteStampDAO;
}

TestDAO *SqliteDAOFactory::createProductTestDAO()
{
    return new SqliteTestDAO;
}

TransactionalDAO *SqliteDAOFactory::createProductTranxDAO()
{
    return new SqliteTransactionalDAO;
}
