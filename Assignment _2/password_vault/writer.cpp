#include <iostream>
#include <cstring>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <cstdlib>
#include <string>

using namespace std;

#define PIPE_REQUEST  "pipe_request"   // Writer → Reader
#define PIPE_RESPONSE "pipe_response"  // Reader → Writer
#define BUFFER_SIZE 512

int main() {
    // Create both pipes
    if (mkfifo(PIPE_REQUEST, 0666) == -1)
        perror("mkfifo pipe_request (may already exist)");
    if (mkfifo(PIPE_RESPONSE, 0666) == -1)
        perror("mkfifo pipe_response (may already exist)");

    cout << "PASSWORD VAULT - WRITER\n\n";  

    while (true) {
        cout << "1. Encrypt\n";
        cout << "2. Decrypt\n";
        cout << "3. Exit\n";
        cout << "Choice: ";

        int choice;
        cin >> choice;
        cin.ignore();

        if (choice == 3) {
            // Send EXIT signal to reader then stop
            int fd = open(PIPE_REQUEST, O_WRONLY);
            if (fd != -1) {
                write(fd, "EXIT|bye", 9);
                sleep(1);
                close(fd);
            }
            break;
        }

        if (choice != 1 && choice != 2) {
            cout << "Invalid choice.\n\n";
            continue;
        }

        string inputText;
        if (choice == 1)
            cout << "Enter text to encrypt: ";
        else
            cout << "Enter text to decrypt: ";
        getline(cin, inputText);

        // Build message "MODE|text" and send to Reader
        string mode    = (choice == 1) ? "ENCRYPT" : "DECRYPT";
        string message = mode + "|" + inputText;

        // BLOCKING: waits until Reader opens pipe_request for reading
        int reqFd = open(PIPE_REQUEST, O_WRONLY);
        if (reqFd == -1) { perror("open pipe_request failed"); continue; }
        write(reqFd, message.c_str(), message.size() + 1);
        sleep(1);
        close(reqFd);

        cout << "Sent to reader. Waiting for result...\n";

        // BLOCKING: waits until Reader writes result into pipe_response
        char buffer[BUFFER_SIZE] = {0};
        int resFd = open(PIPE_RESPONSE, O_RDONLY);
        if (resFd == -1) { perror("open pipe_response failed"); continue; }
        ssize_t bytes = read(resFd, buffer, sizeof(buffer) - 1);
        close(resFd);

        // Display the result sent back by Reader
        if (bytes > 0) {
            if (choice == 1)
                cout << "Encrypted result: " << buffer << "\n\n";
            else
                cout << "Decrypted result: " << buffer << "\n\n";
        }
    }

    // Remove both pipes
    unlink(PIPE_REQUEST);
    unlink(PIPE_RESPONSE);
    cout << "Pipes removed. Goodbye.\n";
    return 0;
}
