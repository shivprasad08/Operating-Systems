#include <iostream>
#include <cstring>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <cstdlib>
#include <string>

#define PIPE_REQUEST  "pipe_request"   // Writer → Reader
#define PIPE_RESPONSE "pipe_response"  // Reader → Writer
#define BUFFER_SIZE 512
#define CAESAR_SHIFT 3

string caesarEncrypt(const string& text, int shift) {
    string result = text;
    for (char& c : result) {
        if (c >= 'A' && c <= 'Z')
            c = (char)(((c - 'A' + shift) % 26) + 'A');
        else if (c >= 'a' && c <= 'z')
            c = (char)(((c - 'a' + shift) % 26) + 'a');
    }
    return result;
}

string caesarDecrypt(const string& text, int shift) {
    return caesarEncrypt(text, 26 - shift);
}

int main() {
    cout << "PASSWORD VAULT - READER\n";
    cout << "Caesar Shift: " << CAESAR_SHIFT << "\n";
    cout << "Waiting for requests...\n\n";

    int msgCount = 0;

    while (true) {
        // If writer exited and removed pipes, stop waiting
        if (access(PIPE_REQUEST, F_OK) == -1) {
            cout << "Pipe removed by writer. Exiting.\n";
            break;
        }

        char buffer[BUFFER_SIZE] = {0};

        // BLOCKING: waits until Writer sends a request through pipe_request
        int reqFd = open(PIPE_REQUEST, O_RDONLY);
        if (reqFd == -1) { perror("open pipe_request failed"); break; }
        ssize_t bytes = read(reqFd, buffer, sizeof(buffer) - 1);
        close(reqFd);

        if (bytes <= 0) continue;

        string received(buffer);

        // Check for EXIT signal from writer
        if (received.find("EXIT") == 0) {
            cout << "Writer exited.\n";
            cout << "Total requests handled: " << msgCount << "\n";
            break;
        }

        // Parse "MODE|text"
        size_t sep  = received.find('|');
        string mode = received.substr(0, sep);
        string text = received.substr(sep + 1);

        // Encrypt or Decrypt
        string result;
        if (mode == "ENCRYPT") {
            result = caesarEncrypt(text, CAESAR_SHIFT);
            cout << "Request #" << ++msgCount << " | ENCRYPT\n";
            cout << "Received  : " << text   << "\n";
            cout << "Encrypted : " << result << "\n";
        } else {
            result = caesarDecrypt(text, CAESAR_SHIFT);
            cout << "Request #" << ++msgCount << " | DECRYPT\n";
            cout << "Received  : " << text   << "\n";
            cout << "Decrypted : " << result << "\n";
        }

        // BLOCKING: waits until Writer opens pipe_response for reading
        int resFd = open(PIPE_RESPONSE, O_WRONLY);
        if (resFd == -1) { perror("open pipe_response failed"); continue; }
        write(resFd, result.c_str(), result.size() + 1);
        sleep(1);
        close(resFd);

        cout << "Result sent back to writer.\n\n";
    }

    cout << "Reader terminated.\n";
    return 0;
}