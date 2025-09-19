#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>
#include <string.h>

// --- Configuration ---
// The specific time the script should run (24-hour format).
// We'll set it for 4:05 PM.
const int TARGET_HOUR = 16; // 4 PM
const int TARGET_MINUTE = 5;

// The full path to the script we want to execute.
// IMPORTANT: Update this to the actual path where you saved my_script.sh
const char* SCRIPT_PATH = "/home/user/my_script.sh"; // <--- CHANGE THIS IF NEEDED

// The file where the daemon will log its status.
const char* LOG_FILE = "/tmp/daemon_log.txt";


// A helper function to log messages.
void log_message(const char* message) {
    FILE* logfile = fopen(LOG_FILE, "a"); // "a" for append
    if (logfile == NULL) {
        return; // Cannot open log file
    }
    // Get current time for the log entry
    time_t now = time(NULL);
    char* time_str = ctime(&now);
    time_str[strlen(time_str) - 1] = '\0'; // Remove newline

    fprintf(logfile, "[%s] %s\n", time_str, message);
    fclose(logfile);
}

int main() {
    // 1. Fork the parent process
    pid_t pid = fork();

    if (pid < 0) {
        exit(EXIT_FAILURE); // Fork failed
    }

    // 2. The parent process exits. This makes the shell think the command is done.
    if (pid > 0) {
        exit(EXIT_SUCCESS);
    }

    // 3. The child process becomes the session leader.
    // This detaches it from the controlling terminal.
    if (setsid() < 0) {
        exit(EXIT_FAILURE);
    }

    // Optional but good practice: Fork again to prevent the daemon from
    // ever re-acquiring a controlling terminal.
    pid = fork();
    if (pid < 0) { exit(EXIT_FAILURE); }
    if (pid > 0) { exit(EXIT_SUCCESS); }

    // 4. Change the working directory to the root directory.
    // This prevents the daemon from keeping any directory in use.
    chdir("/");

    // 5. Clear the file mode creation mask.
    umask(0);

    // 6. Close the standard file descriptors. A daemon doesn't need them.
    close(STDIN_FILENO);
    close(STDOUT_FILENO);
    close(STDERR_FILENO);

    // --- Daemon Logic Starts Here ---
    log_message("Daemon started. Waiting for target time.");

    while (1) {
        // Get the current time
        time_t now = time(NULL);
        struct tm* local_time = localtime(&now);

        // Check if the current time matches our target time
        if (local_time->tm_hour == TARGET_HOUR && local_time->tm_min == TARGET_MINUTE) {
            log_message("Target time reached. Executing script.");

            // Execute the script using system()
            int result = system(SCRIPT_PATH);
            if (result == 0) {
                log_message("Script executed successfully.");
            } else {
                log_message("Failed to execute script.");
            }

            // Task is done, break the loop and exit.
            break;
        }

        // Wait for 60 seconds before checking the time again.
        // This is efficient and avoids wasting CPU cycles.
        sleep(60);
    }

    log_message("Daemon finished its task and is shutting down.");
    return 0;
}