#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void calculateSCAN(int head, vector<int> requests, int diskSize) {
    int totalMovement = 0;
    int currentPos = head;
    vector<int> left, right;
    vector<int> sequence;

    // Boundary Logic: SCAN must touch both ends
    int maxTrack = diskSize; // If user enters 199, max is 199
    left.push_back(0); 
    right.push_back(maxTrack);

    for (int r : requests) {
        if (r < head) left.push_back(r);
        else if (r > head) right.push_back(r);
    }

    sort(left.begin(), left.end());
    sort(right.begin(), right.end());

    // Step 1: Move Right to Max Track
    for (int i = 0; i < right.size(); i++) {
        int nextTrack = right[i];
        if (nextTrack > currentPos) totalMovement += (nextTrack - currentPos);
        else totalMovement += (currentPos - nextTrack);
        
        currentPos = nextTrack;
        sequence.push_back(currentPos);
    }

    // Step 2: Move Left to 0
    for (int i = left.size() - 1; i > 0; i--) {
        int nextTrack = left[i];
        if (nextTrack > currentPos) totalMovement += (nextTrack - currentPos);
        else totalMovement += (currentPos - nextTrack);
        
        currentPos = nextTrack;
        sequence.push_back(currentPos);
    }

    cout << "\n--- Corrected SCAN Disk Scheduling ---" << endl;
    cout << "Sequence: " << head;
    for (int s : sequence) cout << " -> " << s;
    cout << "\nTotal Track Movement: " << totalMovement << endl;
}

int main() {
    int n, head, diskSize;
    cout << "Enter the length of the request queue: "; cin >> n;
    vector<int> requests(n);
    cout << "Enter the request queue values: ";
    for (int i = 0; i < n; i++) cin >> requests[i];
    cout << "Enter current head position: "; cin >> head;
    cout << "Enter the maximum track number (e.g., 199): "; cin >> diskSize;

    calculateSCAN(head, requests, diskSize);
    return 0;
}