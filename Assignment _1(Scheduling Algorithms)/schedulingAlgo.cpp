#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <queue>
#include <climits>

using namespace std;

struct Process {
    string name;
    int arrivalTime;
    int burstTime;
    int priority;
    int remainingTime;
    int completionTime;
    int turnaroundTime;
    int waitingTime;
    bool isCompleted;
};

// Global helper to print tables to avoid repetition
pair<double, double> displayResults(vector<Process>& processes, string title) {
    int n = processes.size();
    double totalTAT = 0, totalWT = 0;

    cout << "\n" << string(75, '=') << endl;
    cout << title << " - Scheduling Results" << endl;
    cout << string(75, '=') << endl;
    cout << left << setw(10) << "Process" << setw(8) << "AT" << setw(8) << "BT" 
         << setw(8) << "Prio" << setw(8) << "CT" << setw(10) << "TAT" << setw(10) << "WT" << endl;
    cout << string(75, '-') << endl;

    for (auto &p : processes) {
        totalTAT += p.turnaroundTime;
        totalWT += p.waitingTime;
        cout << left << setw(10) << p.name << setw(8) << p.arrivalTime << setw(8) << p.burstTime 
             << setw(8) << p.priority << setw(8) << p.completionTime << setw(10) << p.turnaroundTime 
             << setw(10) << p.waitingTime << endl;
    }
    cout << string(75, '-') << endl;
    cout << fixed << setprecision(2);
    cout << "Average TAT: " << (totalTAT / n) << " | Average WT: " << (totalWT / n) << endl;
    
    return {totalTAT / n, totalWT / n};
}

// ===== FCFS =====
pair<double, double> calculateFCFS(vector<Process> p) {
    int n = p.size();
    sort(p.begin(), p.end(), [](const Process& a, const Process& b) {
        return a.arrivalTime < b.arrivalTime;
    });

    int currentTime = 0;
    for(int i = 0; i < n; i++) {
        if(currentTime < p[i].arrivalTime) currentTime = p[i].arrivalTime;
        p[i].completionTime = currentTime + p[i].burstTime;
        p[i].turnaroundTime = p[i].completionTime - p[i].arrivalTime;
        p[i].waitingTime = p[i].turnaroundTime - p[i].burstTime;
        currentTime = p[i].completionTime;
    }
    return displayResults(p, "FCFS");
}

// ===== SJF Non-Preemptive =====
pair<double, double> calculateSJFNonPreemptive(vector<Process> p) {
    int n = p.size(), completed = 0, currentTime = 0;
    while (completed < n) {
        int idx = -1, minBT = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (!p[i].isCompleted && p[i].arrivalTime <= currentTime && p[i].burstTime < minBT) {
                minBT = p[i].burstTime; idx = i;
            }
        }
        if (idx == -1) currentTime++;
        else {
            p[idx].completionTime = currentTime + p[idx].burstTime;
            p[idx].turnaroundTime = p[idx].completionTime - p[idx].arrivalTime;
            p[idx].waitingTime = p[idx].turnaroundTime - p[idx].burstTime;
            p[idx].isCompleted = true;
            currentTime = p[idx].completionTime;
            completed++;
        }
    }
    return displayResults(p, "SJF Non-Preemptive");
}

// ===== SJF Preemptive (SRTF) =====
pair<double, double> calculateSJFPreemptive(vector<Process> p) {
    int n = p.size(), completed = 0, currentTime = 0;
    while (completed < n) {
        int idx = -1, minRT = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (!p[i].isCompleted && p[i].arrivalTime <= currentTime && p[i].remainingTime < minRT) {
                minRT = p[i].remainingTime; idx = i;
            }
        }
        if (idx == -1) currentTime++;
        else {
            p[idx].remainingTime--;
            if (p[idx].remainingTime == 0) {
                p[idx].completionTime = currentTime + 1;
                p[idx].turnaroundTime = p[idx].completionTime - p[idx].arrivalTime;
                p[idx].waitingTime = p[idx].turnaroundTime - p[idx].burstTime;
                p[idx].isCompleted = true;
                completed++;
            }
            currentTime++;
        }
    }
    return displayResults(p, "SJF Preemptive (SRTF)");
}

// ===== Priority Non-Preemptive =====
pair<double, double> calculatePriorityNonPreemptive(vector<Process> p) {
    int n = p.size(), completed = 0, currentTime = 0;
    while (completed < n) {
        int idx = -1, highestPrio = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (!p[i].isCompleted && p[i].arrivalTime <= currentTime && p[i].priority < highestPrio) {
                highestPrio = p[i].priority; idx = i;
            }
        }
        if (idx == -1) currentTime++;
        else {
            p[idx].completionTime = currentTime + p[idx].burstTime;
            p[idx].turnaroundTime = p[idx].completionTime - p[idx].arrivalTime;
            p[idx].waitingTime = p[idx].turnaroundTime - p[idx].burstTime;
            p[idx].isCompleted = true;
            currentTime = p[idx].completionTime;
            completed++;
        }
    }
    return displayResults(p, "Priority Non-Preemptive");
}

// ===== Priority Preemptive =====
pair<double, double> calculatePriorityPreemptive(vector<Process> p) {
    int n = p.size(), completed = 0, currentTime = 0;
    while (completed < n) {
        int idx = -1, highestPrio = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (!p[i].isCompleted && p[i].arrivalTime <= currentTime && p[i].priority < highestPrio) {
                highestPrio = p[i].priority; idx = i;
            }
        }
        if (idx == -1) currentTime++;
        else {
            p[idx].remainingTime--;
            if (p[idx].remainingTime == 0) {
                p[idx].completionTime = currentTime + 1;
                p[idx].turnaroundTime = p[idx].completionTime - p[idx].arrivalTime;
                p[idx].waitingTime = p[idx].turnaroundTime - p[idx].burstTime;
                p[idx].isCompleted = true;
                completed++;
            }
            currentTime++;
        }
    }
    return displayResults(p, "Priority Preemptive");
}

// ===== Round Robin =====
pair<double, double> calculateRoundRobin(vector<Process> p, int quantum) {
    int n = p.size(), completed = 0, currentTime = 0;
    queue<int> q;
    vector<bool> inQueue(n, false);

    auto updateQueue = [&](int time) {
        for (int i = 0; i < n; i++) {
            if (!p[i].isCompleted && p[i].arrivalTime <= time && !inQueue[i]) {
                q.push(i); inQueue[i] = true;
            }
        }
    };

    updateQueue(currentTime);
    while (completed < n) {
        if (q.empty()) { currentTime++; updateQueue(currentTime); continue; }
        int idx = q.front(); q.pop();
        int exec = min(p[idx].remainingTime, quantum);
        
        for(int i=1; i<=exec; i++) {
            currentTime++;
            updateQueue(currentTime);
        }
        
        p[idx].remainingTime -= exec;
        if (p[idx].remainingTime == 0) {
            p[idx].completionTime = currentTime;
            p[idx].turnaroundTime = p[idx].completionTime - p[idx].arrivalTime;
            p[idx].waitingTime = p[idx].turnaroundTime - p[idx].burstTime;
            p[idx].isCompleted = true;
            completed++;
        } else {
            q.push(idx);
        }
    }
    return displayResults(p, "Round Robin");
}

int main() {
    int n, tq;
    cout << "Enter number of processes: "; cin >> n;
    cout << "Enter Time Quantum for Round Robin: "; cin >> tq;

    vector<Process> processes(n);
    for (int i = 0; i < n; i++) {
        cout << "\nP" << i+1 << " Name, AT, BT, Priority: ";
        cin >> processes[i].name >> processes[i].arrivalTime >> processes[i].burstTime >> processes[i].priority;
        processes[i].remainingTime = processes[i].burstTime;
        processes[i].isCompleted = false;
    }

    // Execute and store results directly
    auto resFCFS = calculateFCFS(processes);
    auto resSJFNP = calculateSJFNonPreemptive(processes);
    auto resSJFP  = calculateSJFPreemptive(processes);
    auto resPrioNP = calculatePriorityNonPreemptive(processes);
    auto resPrioP = calculatePriorityPreemptive(processes);
    auto resRR    = calculateRoundRobin(processes, tq);

    // Final Summary Table
    cout << "\n\n" << string(60, '=') << endl;
    cout << left << setw(30) << "ALGORITHM" << setw(15) << "AVG TAT" << setw(15) << "AVG WT" << endl;
    cout << string(60, '=') << endl;
    
    auto printRow = [](string name, pair<double, double> res) {
        cout << left << setw(30) << name << setw(15) << res.first << setw(15) << res.second << endl;
    };

    printRow("FCFS", resFCFS);
    printRow("SJF (Non-Preemptive)", resSJFNP);
    printRow("SJF (Preemptive)", resSJFP);
    printRow("Priority (Non-Preemptive)", resPrioNP);
    printRow("Priority (Preemptive)", resPrioP);
    printRow("Round Robin", resRR);
    cout << string(60, '=') << endl;

    return 0;
}