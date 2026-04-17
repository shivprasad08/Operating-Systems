#include <iostream>
#include <algorithm>
#include <iomanip>
#include <climits>
#include <vector>

using namespace std;

struct Process {
    string name;
    int arrivalTime;
    int burstTime;
    int priority; // Lower number usually means higher priority
    int remainingTime;
    int completionTime;
    int turnaroundTime;
    int waitingTime;
    bool isCompleted;
};

// --- NON-PREEMPTIVE PRIORITY ---
void calculateNonPreemptivePriority(Process proc[], int n) {
    int currentTime = 0, completed = 0;
    while (completed < n) {
        int idx = -1;
        int highestPriority = INT_MAX;

        for (int i = 0; i < n; i++) {
            if (!proc[i].isCompleted && proc[i].arrivalTime <= currentTime) {
                if (proc[i].priority < highestPriority) {
                    highestPriority = proc[i].priority;
                    idx = i;
                }
                // Tie-breaker: earlier arrival time
                else if (proc[i].priority == highestPriority) {
                    if (proc[i].arrivalTime < proc[idx].arrivalTime) {
                        idx = i;
                    }
                }
            }
        }

        if (idx == -1) {
            currentTime++;
        } else {
            proc[idx].completionTime = currentTime + proc[idx].burstTime;
            proc[idx].turnaroundTime = proc[idx].completionTime - proc[idx].arrivalTime;
            proc[idx].waitingTime = proc[idx].turnaroundTime - proc[idx].burstTime;
            proc[idx].isCompleted = true;
            currentTime = proc[idx].completionTime;
            completed++;
        }
    }
}

// --- PREEMPTIVE PRIORITY ---
void calculatePreemptivePriority(Process proc[], int n) {
    int currentTime = 0, completed = 0;
    int prev_idx = -1;

    while (completed < n) {
        int idx = -1;
        int highestPriority = INT_MAX;

        for (int i = 0; i < n; i++) {
            if (proc[i].arrivalTime <= currentTime && !proc[i].isCompleted) {
                if (proc[i].priority < highestPriority) {
                    highestPriority = proc[i].priority;
                    idx = i;
                }
                else if (proc[i].priority == highestPriority) {
                    if (proc[i].arrivalTime < proc[idx].arrivalTime) {
                        idx = i;
                    }
                }
            }
        }

        if (idx != -1) {
            proc[idx].remainingTime--;
            
            if (proc[idx].remainingTime == 0) {
                proc[idx].isCompleted = true;
                completed++;
                proc[idx].completionTime = currentTime + 1;
                proc[idx].turnaroundTime = proc[idx].completionTime - proc[idx].arrivalTime;
                proc[idx].waitingTime = proc[idx].turnaroundTime - proc[idx].burstTime;
            }
        }
        currentTime++;
    }
}

void displayResults(Process proc[], int n) {
    cout << "\nPID\tAT\tBT\tPrio\tCT\tTAT\tWT\n";
    float totalTAT = 0, totalWT = 0;
    for (int i = 0; i < n; i++) {
        totalTAT += proc[i].turnaroundTime;
        totalWT += proc[i].waitingTime;
        cout << proc[i].name << "\t" << proc[i].arrivalTime << "\t" << proc[i].burstTime << "\t"
             << proc[i].priority << "\t" << proc[i].completionTime << "\t" 
             << proc[i].turnaroundTime << "\t" << proc[i].waitingTime << endl;
    }
    cout << fixed << setprecision(2);
    cout << "\nAvg Turnaround Time: " << totalTAT / n;
    cout << "\nAvg Waiting Time: " << totalWT / n << endl;
}

int main() {
    int n, choice;
    cout << "Enter number of processes: ";
    cin >> n;

    Process proc[n];
    for (int i = 0; i < n; i++) {
        cout << "\nEnter Name for Process " << i + 1 << ": ";
        cin >> proc[i].name;
        cout << "Arrival Time: ";
        cin >> proc[i].arrivalTime;
        cout << "Burst Time: ";
        cin >> proc[i].burstTime;
        cout << "Priority (Lower = Higher Prio): ";
        cin >> proc[i].priority;
        proc[i].remainingTime = proc[i].burstTime;
        proc[i].isCompleted = false;
    }

    cout << "\nChoose Priority Scheduling Mode:\n1. Non-Preemptive\n2. Preemptive\nChoice: ";
    cin >> choice;

    if (choice == 1) calculateNonPreemptivePriority(proc, n);
    else calculatePreemptivePriority(proc, n);

    displayResults(proc, n);
    return 0;
}