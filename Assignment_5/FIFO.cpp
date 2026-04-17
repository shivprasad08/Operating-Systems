#include <iostream>
#include <vector>

using namespace std;

void calculateFIFO(int head, vector<int> requests) {
    int totalMovement = 0;
    int currentPos = head;
    
    cout << "\n--- FIFO Disk Scheduling ---" << endl;
    cout << "Sequence of Movement: " << head;

    for (int i = 0; i < requests.size(); i++) {
        int nextTrack = requests[i];
        
        // Manual absolute calculation
        if (nextTrack > currentPos) {
            totalMovement += (nextTrack - currentPos);
        } else {
            totalMovement += (currentPos - nextTrack);
        }
        
        // Update current position
        currentPos = nextTrack;
        
        // Display the path
        cout << " -> " << currentPos;
    }

    cout << "\nTotal Track Movement: " << totalMovement << endl;
}

int main() {
    int n, head;

    cout << "Enter the length of the request queue: ";
    cin >> n;

    vector<int> requests(n);
    cout << "Enter the request queue values: ";
    for (int i = 0; i < n; i++) {
        cin >> requests[i];
    }

    cout << "Enter the current head position: ";
    cin >> head;

    calculateFIFO(head, requests);

    return 0;
}