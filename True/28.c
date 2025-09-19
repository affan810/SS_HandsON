#include <stdio.h>
#include <stdlib.h>
#include <sched.h>
#include <unistd.h> // For getpid(), getuid()
#include <errno.h>  // For perror()

int main() {
    // Check for root privileges, as changing scheduling policies requires it.
    if (getuid() != 0) {
        fprintf(stderr, "This program must be run as root. Please use 'sudo'.\n");
        return EXIT_FAILURE;
    }

    struct sched_param param;
    int current_policy;
    pid_t pid = getpid(); // Get the process ID of this program

    printf("Starting priority discovery for PID %d...\n", pid);

    // --- Step 1: Set a baseline real-time policy ---
    // We need to be in a real-time scheduling state to test its priority limits.
    // We'll use SCHED_FIFO with a known-good, low priority.
    param.sched_priority = 1;
    if (sched_setscheduler(pid, SCHED_FIFO, &param) == -1) {
        perror("Failed to set baseline SCHED_FIFO policy");
        fprintf(stderr, "Ensure your system supports real-time scheduling.\n");
        return EXIT_FAILURE;
    }
    printf("Successfully set baseline policy to SCHED_FIFO with priority 1.\n");


    // --- Step 2: Find the MAXIMUM real-time priority ---
    int max_priority = -1;
    printf("\nAttempting to find maximum priority...\n");

    // Loop upwards from 1. We assume the max is less than 200.
    for (int p = 1; p < 200; p++) {
        param.sched_priority = p;
        // sched_setparam() changes the priority for an already-set policy.
        if (sched_setparam(pid, &param) == 0) {
            // If the call succeeds, this priority is valid.
            max_priority = p;
        } else {
            // If the call fails, the previous priority was the maximum.
            // We use perror to see the reason for failure (likely EINVAL).
            perror("sched_setparam failed at priority");
            printf("Stopping search for max priority.\n");
            break;
        }
    }

    if (max_priority != -1) {
        printf("==> Maximum discovered real-time priority: %d\n", max_priority);
    } else {
        printf("==> Could not determine maximum priority.\n");
    }


    // --- Step 3: Find the MINIMUM real-time priority ---
    int min_priority = -1;
    printf("\nAttempting to find minimum priority...\n");
    
    // Reset to a known-good priority before searching downwards.
    param.sched_priority = max_priority > 10 ? 10 : max_priority;
    sched_setparam(pid, &param);

    // Loop downwards from our starting point to 0.
    for (int p = param.sched_priority; p >= 0; p--) {
        param.sched_priority = p;
        if (sched_setparam(pid, &param) == 0) {
            // As long as the call succeeds, we update the minimum found so far.
            min_priority = p;
        } else {
            // The first failure means we've gone below the valid RT range.
            // A real-time policy cannot have a priority of 0.
            perror("sched_setparam failed at priority");
            printf("Stopping search for min priority.\n");
            break; 
        }
    }

    if (min_priority != -1) {
        printf("==> Minimum discovered real-time priority: %d\n", min_priority);
    } else {
        printf("==> Could not determine minimum priority.\n");
    }


    // --- Step 4: Revert to the standard scheduler before exiting ---
    printf("\nReverting process to standard SCHED_OTHER scheduler.\n");
    param.sched_priority = 0;
    if (sched_setscheduler(pid, SCHED_OTHER, &param) == -1) {
        perror("Failed to revert to SCHED_OTHER");
    }

    return EXIT_SUCCESS;
}
