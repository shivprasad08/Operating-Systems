#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
using namespace std;

int num_philosophers;
int num_meals;

sem_t* fork_sem;    // one binary semaphore per fork

void* Philosopher(void* arg)
{
    int id = *(int*)arg;

    // Resource hierarchy: always pick lower-numbered fork first
    // This prevents deadlock (no circular wait)
    int left  = id;
    int right = (id + 1) % num_philosophers;

    int first  = (left < right) ? left  : right;
    int second = (left < right) ? right : left;

    for (int i = 0; i < num_meals; i++)
    {
        // THINKING
        cout << "Philosopher " << id << " is THINKING" << endl;
        usleep(100000);

        // HUNGRY - pick up forks
        cout << "Philosopher " << id << " is HUNGRY  - waiting for forks " << first << " & " << second << endl;

        sem_wait(&fork_sem[first]);    // pick up lower fork first
        sem_wait(&fork_sem[second]);   // pick up higher fork second

        // EATING
        cout << "Philosopher " << id << " is EATING  (meal " << i + 1 << "/" << num_meals << ")" << endl;
        usleep(150000);

        // Put forks down
        sem_post(&fork_sem[second]);
        sem_post(&fork_sem[first]);

        cout << "Philosopher " << id << " finished eating, put down forks" << endl;
    }
    return NULL;
}

int main()
{
    cout << "Enter number of philosophers : ";
    cin  >> num_philosophers;

    cout << "Enter number of meals each   : ";
    cin  >> num_meals;

    // One binary semaphore per fork (1 = available, 0 = in use)
    fork_sem = new sem_t[num_philosophers];
    for (int i = 0; i < num_philosophers; i++)
        sem_init(&fork_sem[i], 0, 1);

    pthread_t threads[num_philosophers];
    int ids[num_philosophers];

    for (int i = 0; i < num_philosophers; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, Philosopher, &ids[i]);
    }

    for (int i = 0; i < num_philosophers; i++)
        pthread_join(threads[i], NULL);

    for (int i = 0; i < num_philosophers; i++)
        sem_destroy(&fork_sem[i]);
    delete[] fork_sem;

    cout << "\nAll philosophers have finished dining." << endl;
    return 0;
}