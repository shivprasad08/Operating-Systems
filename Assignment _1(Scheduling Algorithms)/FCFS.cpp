#include <bits/stdc++.h>
using namespace std;

struct Process {
    string name;
    int at, bt, ct, tat, wt;
};

bool compareArrival(Process a, Process b) {
    return a.at < b.at;
}

int main() {
    int n;
    cout << "Enter the number of processes: ";
    cin >> n;

    vector<Process> p(n);

    for(int i = 0; i < n; i++) {
        cout << "Enter Process name, Arrival Time and Burst Time: ";
        cin >> p[i].name >> p[i].at >> p[i].bt;
    }

    // Sort processes based on arrival time
    sort(p.begin(), p.end(), compareArrival);

    // Calculate Times
    int currentTime = 0;
    float totalTAT = 0, totalWT = 0;

    for(int i = 0; i < n; i++) {
        if(currentTime < p[i].at) {
            currentTime = p[i].at;
        }

        p[i].ct = currentTime + p[i].bt;
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;

        currentTime += p[i].bt;

        totalTAT += p[i].tat;
        totalWT += p[i].wt;
    }

    cout << "\n" << setw(10) << "Process" << " | " << "AT" << " | " << "BT" << " | " << "CT" << " | " << "TAT" << " | " << "WT" << endl;
    cout << "-----------------------------------------------" << endl;
    for(int i = 0; i < n; i++) {
        cout << setw(10) << p[i].name << " | "
        << p[i].at << " | " << p[i].bt << " | "
        << p[i].ct << " | " << p[i].tat << " | " << p[i].wt << endl;
    }

    cout << fixed << setprecision(2);
    cout << "\nAverage TAT: " << (totalTAT / n) << endl;
    cout << "\nAverage WT: " << (totalWT / n) << endl;

    return 0;
}
