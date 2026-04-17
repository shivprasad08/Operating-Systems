#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
using namespace std;

int rc = 0;           // reader count
int shared_db = 0;    // shared database

sem_t mutex;          // protects rc
sem_t db;             // protects shared_db

int num_readers, num_writers, num_iterations;

void* Reader(void* arg)
{
    int id = *(int*)arg;

    for (int i = 0; i < num_iterations; i++)
    {
        // Entry section
        sem_wait(&mutex);
        rc = rc + 1;
        if (rc == 1)
            sem_wait(&db);       // first reader locks out writers
        sem_post(&mutex);

        // Critical section - READ
        cout << "Reader " << id << " reads shared_db = " << shared_db << endl;
        usleep(100000);

        // Exit section
        sem_wait(&mutex);
        rc = rc - 1;
        if (rc == 0)
            sem_post(&db);       // last reader unlocks for writers
        sem_post(&mutex);

        usleep(50000);           // process data
    }
    return NULL;
}

void* Writer(void* arg)
{
    int id = *(int*)arg;

    for (int i = 0; i < num_iterations; i++)
    {
        // Entry section
        sem_wait(&db);

        // Critical section - WRITE
        shared_db += id * 10;
        cout << "Writer " << id << " writes shared_db = " << shared_db << endl;
        usleep(150000);

        // Exit section
        sem_post(&db);

        usleep(100000);
    }
    return NULL;
}

int main()
{
    cout << "Enter number of readers    : ";
    cin  >> num_readers;

    cout << "Enter number of writers    : ";
    cin  >> num_writers;

    cout << "Enter number of iterations : ";
    cin  >> num_iterations;

    cout << "Enter initial DB value     : ";
    cin  >> shared_db;

    // Binary semaphores
    sem_init(&mutex, 0, 1);
    sem_init(&db,    0, 1);

    pthread_t readers[num_readers], writers[num_writers];
    int r_ids[num_readers], w_ids[num_writers];

    for (int i = 0; i < num_writers; i++) {
        w_ids[i] = i + 1;
        pthread_create(&writers[i], NULL, Writer, &w_ids[i]);
    }

    for (int i = 0; i < num_readers; i++) {
        r_ids[i] = i + 1;
        pthread_create(&readers[i], NULL, Reader, &r_ids[i]);
    }

    for (int i = 0; i < num_readers; i++) pthread_join(readers[i], NULL);
    for (int i = 0; i < num_writers; i++) pthread_join(writers[i], NULL);

    sem_destroy(&mutex);
    sem_destroy(&db);

    cout << "\nFinal shared_db = " << shared_db << endl;
    return 0;
}