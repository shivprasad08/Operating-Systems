#include <bits/stdc++.h>
using namespace std;

// Returns the index of next use of 'page' after position 'current'
// Returns INT_MAX if page is never used again
int nextUse(int pages[], int n, int current, int page) {
    for (int i = current + 1; i < n; i++)
        if (pages[i] == page)
            return i;
    return INT_MAX;
}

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

    vector<int> memory;   // pages currently in frames
    int pageFaults = 0;

    cout << "\nStep-by-step execution:\n";
    cout << "-------------------------------------------------------------\n";

    for (int i = 0; i < n; i++) {
        int page = pages[i];
        cout << "Page " << page << " -> ";

        // Check if page already in memory
        bool found = false;
        for (int p : memory)
            if (p == page) { found = true; break; }

        if (!found) {
            // Page fault
            pageFaults++;

            if ((int)memory.size() < frames) {
                // Empty frame available
                memory.push_back(page);
                cout << "Fault | Loaded into empty frame";
            } else {
                // Find page in memory whose next use is farthest
                int farthest = -1;
                int victim = -1;

                for (int p : memory) {
                    int next = nextUse(pages, n, i, p);
                    if (next == INT_MAX) {
                        // This page is never used again — ideal victim
                        victim = p;
                        break;
                    }
                    if (next > farthest) {
                        farthest = next;
                        victim = p;
                    }
                }

                // Replace victim
                for (int j = 0; j < (int)memory.size(); j++) {
                    if (memory[j] == victim) {
                        memory[j] = page;
                        break;
                    }
                }
                cout << "Fault | Replaced page " << victim;
            }
        } else {
            cout << "Hit   |";
        }

        // Print current frames
        cout << " | Frames: [ ";
        for (int p : memory)
            cout << p << " ";
        cout << "]\n";
    }

    cout << "-------------------------------------------------------------\n";
    cout << "Total Page Faults : " << pageFaults << "\n";
    cout << "Total Page Hits   : " << n - pageFaults << "\n";
    cout << "Hit Ratio         : " << (float)(n - pageFaults) / n << "\n";

    return 0;
}