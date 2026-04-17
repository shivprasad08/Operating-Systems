#include <iostream>
#include <algorithm>
#include <iomanip>
#include <climits>

using namespace std;

struct Process {
    string name;
    int arrivalTime;
    int burstTime;
    int remainingTime;
    int completionTime;
    int turnaroundTime;
    int waitingTime;
    bool isCompleted;
};

// --- NON-PREEMPTIVE SJF ---
void calculateNonPreemptive(Process processes[], int n) {
    int currentTime = 0, completed = 0;
    while (completed < n) {
        int idx = -1;
        int minBurst = INT_MAX;

        for (int i = 0; i < n; i++) {
            if (!processes[i].isCompleted && processes[i].arrivalTime <= currentTime) {
                if (processes[i].burstTime < minBurst) {
                    minBurst = processes[i].burstTime;
                    idx = i;
                }
            }
        }

        if (idx == -1) {
            currentTime++;
        } else {
            processes[idx].completionTime = currentTime + processes[idx].burstTime;
            processes[idx].turnaroundTime = processes[idx].completionTime - processes[idx].arrivalTime;
            processes[idx].waitingTime = processes[idx].turnaroundTime - processes[idx].burstTime;
            processes[idx].isCompleted = true;
            currentTime = processes[idx].completionTime;
            completed++;
        }
    }
}

// --- PREEMPTIVE SJF (SRTF) ---
void calculatePreemptive(Process processes[], int n) {
    int currentTime = 0, completed = 0;
    int minRemaining = INT_MAX;
    int shortest = 0;
    bool found = false;

    while (completed < n) {
        // Find process with minimum remaining time at every single time unit
        minRemaining = INT_MAX;
        found = false;

        for (int i = 0; i < n; i++) {
            if (processes[i].arrivalTime <= currentTime && !processes[i].isCompleted) {
                if (processes[i].remainingTime < minRemaining) {
                    minRemaining = processes[i].remainingTime;
                    shortest = i;
                    found = true;
                }
            }
        }

        if (!found) {
            currentTime++;
            continue;
        }

        // Process for only 1 unit of time
        processes[shortest].remainingTime--;

        if (processes[shortest].remainingTime == 0) {
            processes[shortest].isCompleted = true;
            completed++;
            processes[shortest].completionTime = currentTime + 1;
            processes[shortest].turnaroundTime = processes[shortest].completionTime - processes[shortest].arrivalTime;
            processes[shortest].waitingTime = processes[shortest].turnaroundTime - processes[shortest].burstTime;
        }
        currentTime++;
    }
}

void displayResults(Process processes[], int n) {
    cout << "\nPID\tAT\tBT\tCT\tTAT\tWT\n";
    float totalTAT = 0, totalWT = 0;
    for (int i = 0; i < n; i++) {
        totalTAT += processes[i].turnaroundTime;
        totalWT += processes[i].waitingTime;
        cout << processes[i].name << "\t" << processes[i].arrivalTime << "\t" << processes[i].burstTime 
             << "\t" << processes[i].completionTime << "\t" << processes[i].turnaroundTime 
             << "\t" << processes[i].waitingTime << endl;
    }
    cout << fixed << setprecision(2);
    cout << "\nAverage Turnaround Time: " << totalTAT / n;
    cout << "\nAverage Waiting Time: " << totalWT / n << endl;
}

int main() {
    int n, choice;
    cout << "Enter number of processes: ";
    cin >> n;

    Process processes[n];
    for (int i = 0; i < n; i++) {
        cout << "\nEnter Name for Process " << i + 1 << ": ";
        cin >> processes[i].name;
        cout << "Arrival Time: ";
        cin >> processes[i].arrivalTime;
        cout << "Burst Time: ";
        cin >> processes[i].burstTime;
        processes[i].remainingTime = processes[i].burstTime;
        processes[i].isCompleted = false;
    }

    cout << "\nChoose Scheduling Algorithm:\n1. SJF (Non-Preemptive)\n2. SJF (Preemptive/SRTF)\nChoice: ";
    cin >> choice;

    if (choice == 1) {
        calculateNonPreemptive(processes, n);
    } else {
        calculatePreemptive(processes, n);
    }

    displayResults(processes, n);
    return 0;
}
