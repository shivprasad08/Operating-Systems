// writer.cpp — IPC Demo using Named Pipe (FIFO)
// Role: Creates the FIFO, reads user input, and writes it to the pipe.
//
// Compile: g++ -o writer writer.cpp
// Run:     ./writer

#include <iostream>   // std::cin, std::cout, std::cerr
#include <cstring>    // strlen()
#include <fcntl.h>    // open(), O_WRONLY
#include <sys/stat.h> // mkfifo(), S_IRUSR, S_IWUSR
#include <unistd.h>   // write(), close(), sleep()
#include <cstdlib>    // exit()

#define FIFO_NAME "mypipe"
#define BUFFER_SIZE 256

int main() {
    // ─── Step 1: Create the Named Pipe (FIFO) ───────────────────────────────
    // mkfifo() creates a special filesystem entry that acts as a pipe.
    // Mode 0666 grants read+write permission to owner, group, and others
    // (subject to the process umask).
    // If the FIFO already exists from a previous run, mkfifo() returns -1
    // with errno == EEXIST — that's harmless, so we only abort on other errors.
    if (mkfifo(FIFO_NAME, 0666) == -1) {
        perror("[Writer] mkfifo failed (pipe may already exist — continuing)");
        // Not fatal; the file might already be there from a prior run.
    }

    std::cout << "[Writer] Named pipe '" << FIFO_NAME << "' is ready.\n";

    // ─── Step 2: Get input from the user ────────────────────────────────────
    char buffer[BUFFER_SIZE];
    std::cout << "[Writer] Enter a message to send: ";
    std::cin.getline(buffer, BUFFER_SIZE);

    // ─── Step 3: Open the FIFO for writing ──────────────────────────────────
    // BLOCKING BEHAVIOUR:
    //   open() with O_WRONLY on a FIFO blocks here until another process
    //   opens the same FIFO for reading (O_RDONLY).  This synchronises the
    //   two processes automatically — the writer will wait until the reader
    //   is ready before either side proceeds.
    std::cout << "[Writer] Waiting for a reader to open the pipe...\n";
    int fd = open(FIFO_NAME, O_WRONLY);
    if (fd == -1) {
        perror("[Writer] open() failed");
        exit(EXIT_FAILURE);
    }

    // ─── Step 4: Write the message into the pipe ────────────────────────────
    ssize_t bytes_written = write(fd, buffer, strlen(buffer) + 1); // +1 for '\0'
    if (bytes_written == -1) {
        perror("[Writer] write() failed");
        close(fd);
        exit(EXIT_FAILURE);
    }
    std::cout << "[Writer] Sent " << bytes_written << " bytes: \"" << buffer << "\"\n";

    // ─── Step 5: Keep the pipe open briefly (WSL workaround) ────────────────
    // On WSL the pipe can be torn down before the reader has finished
    // processing the data.  Sleeping for 5 seconds after write() ensures
    // the file descriptor stays open long enough for the reader to drain
    // the pipe successfully.
    std::cout << "[Writer] Sleeping 5 s to keep pipe open for the reader...\n";
    sleep(5);

    // ─── Step 6: Clean up ───────────────────────────────────────────────────
    close(fd);

    // Remove the FIFO from the filesystem so it doesn't linger between runs.
    unlink(FIFO_NAME);

    std::cout << "[Writer] Done. Pipe removed.\n";
    return 0;
}