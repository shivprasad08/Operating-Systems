#include <iostream>
#include <vector>
#include <queue>
#include <iomanip>

using namespace std;

struct Process {
    string name;
    int arrivalTime;
    int burstTime;
    int remainingTime;
    int completionTime;
    int turnaroundTime;
    int waitingTime;
};

void calculateRoundRobin(vector<Process>& proc, int n, int quantum) {
    queue<int> q;
    int currentTime = 0;
    int completed = 0;
    vector<bool> inQueue(n, false);

    // Sort by arrival time initially to handle processes arriving at t=0
    // (Assuming input might not be sorted)
    
    // Find processes arriving at time 0
    for(int i = 0; i < n; i++) {
        if(proc[i].arrivalTime <= currentTime) {
            q.push(i);
            inQueue[i] = true;
        }
    }

    while (completed < n) {
        if (q.empty()) {
            currentTime++;
            for(int i = 0; i < n; i++) {
                if(proc[i].arrivalTime <= currentTime && proc[i].remainingTime > 0 && !inQueue[i]) {
                    q.push(i);
                    inQueue[i] = true;
                }
            }
            continue;
        }

        int idx = q.front();
        q.pop();

        // Execute for quantum or remaining time, whichever is smaller
        int executionTime = min(proc[idx].remainingTime, quantum);
        proc[idx].remainingTime -= executionTime;
        currentTime += executionTime;

        // Check for new arrivals while the current process was running
        for (int i = 0; i < n; i++) {
            if (proc[i].arrivalTime <= currentTime && proc[i].remainingTime > 0 && !inQueue[i] && i != idx) {
                q.push(i);
                inQueue[i] = true;
            }
        }

        if (proc[idx].remainingTime > 0) {
            // If not finished, put back in queue
            q.push(idx);
        } else {
            // Process finished
            proc[idx].completionTime = currentTime;
            proc[idx].turnaroundTime = proc[idx].completionTime - proc[idx].arrivalTime;
            proc[idx].waitingTime = proc[idx].turnaroundTime - proc[idx].burstTime;
            completed++;
            inQueue[idx] = false;
        }
    }
}

int main() {
    int n, quantum;
    cout << "Enter number of processes: ";
    cin >> n;
    cout << "Enter Time Quantum: ";
    cin >> quantum;

    vector<Process> proc(n);
    for (int i = 0; i < n; i++) {
        cout << "\nProcess " << i + 1 << " Name: ";
        cin >> proc[i].name;
        cout << "Arrival Time: ";
        cin >> proc[i].arrivalTime;
        cout << "Burst Time: ";
        cin >> proc[i].burstTime;
        proc[i].remainingTime = proc[i].burstTime;
    }

    calculateRoundRobin(proc, n, quantum);

    cout << "\nPID\tAT\tBT\tCT\tTAT\tWT\n";
    float totalTAT = 0, totalWT = 0;
    for (int i = 0; i < n; i++) {
        totalTAT += proc[i].turnaroundTime;
        totalWT += proc[i].waitingTime;
        cout << proc[i].name << "\t" << proc[i].arrivalTime << "\t" << proc[i].burstTime 
             << "\t" << proc[i].completionTime << "\t" << proc[i].turnaroundTime 
             << "\t" << proc[i].waitingTime << endl;
    }

    cout << fixed << setprecision(2);
    cout << "\nAvg Turnaround Time: " << totalTAT / n;
    cout << "\nAvg Waiting Time: " << totalWT / n << endl;

    return 0;
}