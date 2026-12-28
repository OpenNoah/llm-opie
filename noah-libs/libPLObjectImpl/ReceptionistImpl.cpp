#include "PLObjectImpl.h"
#include <stdlib.h>
#include <time.h>

/* Greets with a random text of those for the days since the last exercise.
   RE: vendor: the text is removed from the first list, all others are deleted with the lists. */
WelcomeWord *ReceptionistImpl::welcome(Account *account) const
{
    WelcomeDAO *welcomeDAO = gDAOFactory->createProductWelcomeDAO();
    List<WelcomeWord> *words = welcomeDAO->getAllWelcomeWords();
    ExerciseDAO *exerciseDAO = gDAOFactory->createProductExerciseDAO();
    ExerciseStatus *status = exerciseDAO->getExerciseStatus(account);

    WelcomeWord *welcome = 0;

    if (status) {
        QDateTime last = status->getLastDateTime();
        int days = last.daysTo(QDateTime::currentDateTime());
        int type;

        if (days <= 0)
            type = 0;
        else if (days == 1)
            type = 1;
        else if (days == 2)
            type = 2;
        else
            type = 3;
        words->list->setAutoDelete(FALSE);

        List<WelcomeWord> *matching = new List<WelcomeWord>;

        matching->list->setAutoDelete(FALSE);

        List<WelcomeWord> *others = new List<WelcomeWord>;

        for (WelcomeWord *word = words->list->first(); word; word = words->list->next()) {
            if (word->getType() == type)
                matching->append(word);
            else
                others->append(word);
        }

        if ((int)matching->list->count() > 0) {
            srand(time(0));

            int index = rand() % (int)matching->list->count();

            welcome = matching->list->at(index);
            matching->list->remove(welcome);
        }
        matching->list->setAutoDelete(TRUE);
        delete others;
        delete matching;
        delete status;
    }
    delete words;
    delete exerciseDAO;
    delete welcomeDAO;
    return welcome;
}
