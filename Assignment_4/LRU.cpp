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

    list<int> lruList;                          // front = most recent, back = least recent
    unordered_map<int, list<int>::iterator> pageMap;  // page -> position in list
    int pageFaults = 0;

    cout << "\nStep-by-step execution:\n";
    cout << "-------------------------------------------------------------\n";

    for (int i = 0; i < n; i++) {
        int page = pages[i];
        cout << "Page " << page << " -> ";

        if (pageMap.find(page) == pageMap.end()) {
            // Page fault
            pageFaults++;

            if ((int)lruList.size() == frames) {
                // Remove least recently used (back of list)
                int lruPage = lruList.back();
                lruList.pop_back();
                pageMap.erase(lruPage);
                cout << "Fault | Replaced page " << lruPage;
            } else {
                cout << "Fault | Loaded into empty frame";
            }

            lruList.push_front(page);
            pageMap[page] = lruList.begin();

        } else {
            // Hit — move page to front (most recently used)
            lruList.erase(pageMap[page]);
            lruList.push_front(page);
            pageMap[page] = lruList.begin();
            cout << "Hit   |";
        }

        // Print current frames (front = most recent)
        cout << " | Frames: [ ";
        for (int p : lruList)
            cout << p << " ";
        cout << "]\n";
    }

    cout << "-------------------------------------------------------------\n";
    cout << "Total Page Faults : " << pageFaults << "\n";
    cout << "Total Page Hits   : " << n - pageFaults << "\n";
    cout << "Hit Ratio         : " << (float)(n - pageFaults) / n << "\n";

    return 0;
}