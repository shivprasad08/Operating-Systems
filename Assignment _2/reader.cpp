// reader.cpp — IPC Demo using Named Pipe (FIFO)
// Role: Opens the existing FIFO, reads data from it, and prints the result.
//
// Compile: g++ -o reader reader.cpp
// Run:     ./reader          ← run in a SECOND terminal while writer is waiting

#include <iostream>   // std::cout, std::cerr
#include <fcntl.h>    // open(), O_RDONLY
#include <sys/stat.h> // (included for completeness; stat types used by open)
#include <unistd.h>   // read(), close()
#include <cstdlib>    // exit()

#define FIFO_NAME "mypipe"
#define BUFFER_SIZE 256

int main() {
    // ─── Step 1: Open the FIFO for reading ──────────────────────────────────
    // BLOCKING BEHAVIOUR:
    //   open() with O_RDONLY on a FIFO blocks until another process opens the
    //   same FIFO for writing (O_WRONLY).  This pairs perfectly with the
    //   writer's symmetric block on O_WRONLY — both sides unblock at the same
    //   moment, guaranteeing synchronised communication with no busy-waiting.
    std::cout << "[Reader] Waiting for a writer to open the pipe...\n";
    int fd = open(FIFO_NAME, O_RDONLY);
    if (fd == -1) {
        perror("[Reader] open() failed");
        exit(EXIT_FAILURE);
    }

    std::cout << "[Reader] Connection established. Reading data...\n";

    // ─── Step 2: Read the message from the pipe ──────────────────────────────
    char buffer[BUFFER_SIZE] = {0}; // zero-initialise for safety

    // read() blocks until data is available or the write end is closed.
    ssize_t bytes_read = read(fd, buffer, sizeof(buffer) - 1);
    if (bytes_read == -1) { 
        perror("[Reader] read() failed");
        close(fd);
        exit(EXIT_FAILURE);
    }

    // ─── Step 3: Display the received message ────────────────────────────────
    std::cout << "[Reader] Received " << bytes_read << " bytes.\n";
    std::cout << "[Reader] Message: \"" << buffer << "\"\n";

    // ─── Step 4: Clean up ────────────────────────────────────────────────────
    close(fd);

    std::cout << "[Reader] Done.\n";
    return 0;
}