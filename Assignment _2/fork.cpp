#include <iostream>
#include <unistd.h>     // Required for fork(), getpid(), getppid()
#include <sys/types.h>  // Required for pid_t

using namespace std;

int main() {
    pid_t p;

    cout << "--- Before fork ---" << endl;
    cout << "Current Process PID: " << getpid() << endl;

    p = fork();

    if (p < 0) {
        // Fork failed
        perror("fork failed");
        return 1;
    }

    if (p == 0) {
        // CHILD PROCESS
        cout << "\n[Child Process]" << endl;
        cout << "My PID (getpid): " << getpid() << endl;
        cout << "My Parent's PID (getppid): " << getppid() << endl;
        cout << "Return value from fork (p): " << p << endl;
    } 
    else {
        // PARENT PROCESS
        cout << "\n[Parent Process]" << endl;
        cout << "My PID (getpid): " << getpid() << endl;
        cout << "My Child's PID (p): " << p << endl;
        cout << "My Parent's PID (getppid): " << getppid() << endl;
    }

    cout << "Common execution area for PID: " << getpid() << endl;

    return 0;
}