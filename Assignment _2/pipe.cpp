#include <iostream>
#include <unistd.h>     // For pipe(), fork(), getpid(), getppid()
#include <sys/types.h>  // For pid_t
#include <sys/wait.h>   
#include <cstring>      

using namespace std;

int main() {
    int fd[2];          
    int n;
    char buffer[100];   
    pid_t p;            

    // Create the unnamed pipe
    if (pipe(fd) == -1) {
        perror("Pipe failed");
        return 1;
    }

    p = fork();

    if (p < 0) {
        perror("Fork failed");
        return 1;
    }

    if (p > 0) { 
        close(fd[0]); 

        cout << "\n[Parent] PID: " << getpid() << " | Child PID: " << p << endl;
        cout << "[Parent] Passing value to the child..." << endl;
        
        write(fd[1], "Hello from Parent Process!\n", 28);

        close(fd[1]); 
        wait(NULL);   // Wait for child to finish
    } 
    else {
        close(fd[1]); 

        // Print Child's own PID and its Parent's PID
        cout << "[Child] PID: " << getpid() << " | Parent PID: " << getppid() << endl;
        
        cout << "[Child] Waiting for data..." << endl;
        n = read(fd[0], buffer, 100);
        
        cout << "[Child] Received data: \n";
        write(1, buffer, n); // Write buffer to standard output

        close(fd[0]);
        exit(0);
    }

    return 0;
}