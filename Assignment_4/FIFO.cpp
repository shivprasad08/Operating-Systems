#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, frames;

    cout << "Enter the number of pages in reference string: ";
    cin >> n;

    int pages[n];
    cout << "Enter the reference string: ";
    for (int i = 0; i < n; i++)
        cin >> pages[i];

    cout << "Enter the number of frames: ";
    cin >> frames;

    queue<int> fifoQueue;   // tracks insertion order
    set<int> inMemory;      // tracks pages currently in memory
    int pageFaults = 0;

    cout << "\nStep-by-step execution:\n";
    cout << "-------------------------------------------------------------\n";

    for (int i = 0; i < n; i++) {
        int page = pages[i];
        cout << "Page " << page << " -> ";

        if (inMemory.find(page) == inMemory.end()) {
            // Page fault
            pageFaults++;

            if ((int)fifoQueue.size() == frames) {
                // Remove oldest page
                int oldest = fifoQueue.front();
                fifoQueue.pop();
                inMemory.erase(oldest);
                cout << "Fault | Replaced page " << oldest;
            } else {
                cout << "Fault | Loaded into empty frame";
            }

            fifoQueue.push(page);
            inMemory.insert(page);
        } else {
            cout << "Hit   |";
        }

        // Print current frames
        cout << " | Frames: [ ";
        queue<int> temp = fifoQueue;
        while (!temp.empty()) {
            cout << temp.front() << " ";
            temp.pop();
        }
        cout << "]\n";
    }

    cout << "-------------------------------------------------------------\n";
    cout << "Total Page Faults : " << pageFaults << "\n";
    cout << "Total Page Hits   : " << n - pageFaults << "\n";
    cout << "Hit Ratio         : " << (float)(n - pageFaults) / n << "\n";

    return 0;
}