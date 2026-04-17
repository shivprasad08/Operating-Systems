#include <iostream>
#include <vector>

using namespace std;

void calculateSSTF(int head, vector<int> requests) {
    int n = requests.size();
    vector<bool> visited(n, false);
    int totalMovement = 0;
    int currentPos = head;
    int count = 0;

    cout << "\n--- SSTF Disk Scheduling ---" << endl;
    cout << "Sequence of Movement: " << head;

    while (count < n) {
        int minDistance = 1e9; // Large value for initialization
        int index = -1;

        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                // Manual absolute difference calculation
                int distance;
                if (requests[i] > currentPos) distance = requests[i] - currentPos;
                else distance = currentPos - requests[i];

                if (distance < minDistance) {
                    minDistance = distance;
                    index = i;
                }
            }
        }

        // Move to the closest track found
        visited[index] = true;
        totalMovement += minDistance;
        currentPos = requests[index];
        cout << " -> " << currentPos;
        count++;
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

    calculateSSTF(head, requests);

    return 0;
}