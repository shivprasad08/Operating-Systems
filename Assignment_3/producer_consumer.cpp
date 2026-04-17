#include <iostream>
#include <thread>
#include <vector>
#include <semaphore.h>
#include <chrono>
#include <mutex>
using namespace std;

#define SIZE 5

int buffer[SIZE], in = 0, out = 0, count = 0, X;
sem_t empty_slots, full_slots, mutex_lock;
mutex print_lock;

void print(const string& msg) {
    lock_guard<mutex> g(print_lock);
    cout << msg << '\n';
}

void producer(int id, int items) {
    for (int i = 0; i < items; ++i) {
        this_thread::sleep_for(chrono::milliseconds(150));

        sem_wait(&mutex_lock);
        X *= 2;
        int item = X;
        sem_post(&mutex_lock);

        int avail = 0;
        sem_getvalue(&empty_slots, &avail);
        if (avail == 0)
            print("[Buffer full]  Producer " + to_string(id) + " waiting...");
        sem_wait(&empty_slots);

        sem_wait(&mutex_lock);
        buffer[in] = item;
        print("Producer " + to_string(id) + " produced: " + to_string(item) +
              " -> slot[" + to_string(in) + "] (" + to_string(++count) + "/" + to_string(SIZE) + ")");
        in = (in + 1) % SIZE;
        sem_post(&mutex_lock);

        sem_post(&full_slots);
    }
}

void consumer(int id, int items) {
    for (int i = 0; i < items; ++i) {
        this_thread::sleep_for(chrono::milliseconds(220));

        int avail = 0;
        sem_getvalue(&full_slots, &avail);
        if (avail == 0)
            print("[Buffer empty] Consumer " + to_string(id) + " waiting...");
        sem_wait(&full_slots);

        sem_wait(&mutex_lock);
        int item = buffer[out];
        print("Consumer " + to_string(id) + " consumed: " + to_string(item) +
              " <- slot[" + to_string(out) + "] (" + to_string(--count) + "/" + to_string(SIZE) + ")");
        out = (out + 1) % SIZE;
        sem_post(&mutex_lock);

        sem_post(&empty_slots);
    }
}

int main() {
    int P, C, items;
    cout << "Enter starting value of X : "; cin >> X;
    cout << "Enter number of producers : "; cin >> P;
    cout << "Enter number of consumers : "; cin >> C;
    cout << "Enter items per producer  : "; cin >> items;

    if (P <= 0 || C <= 0 || items <= 0) {
        cout << "Invalid input. All counts must be greater than zero.\n";
        return 1;
    }

    sem_init(&empty_slots, 0, SIZE);
    sem_init(&full_slots,  0, 0);
    sem_init(&mutex_lock,  0, 1);

    vector<thread> producers, consumers;
    int total = P * items, base = total / C, extra = total % C;

    for (int i = 0; i < P; ++i) producers.emplace_back(producer, i + 1, items);
    for (int i = 0; i < C; ++i) consumers.emplace_back(consumer, i + 1, base + (i < extra ? 1 : 0));

    for (auto& t : producers) t.join();
    for (auto& t : consumers) t.join();

    sem_destroy(&empty_slots);
    sem_destroy(&full_slots);
    sem_destroy(&mutex_lock);
    return 0;
}