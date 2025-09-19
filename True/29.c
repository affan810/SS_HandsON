#include <stdio.h>
#include <stdlib.h>
#include <sched.h>    // Required for scheduler functions
#include <unistd.h>   // Required for getpid()

// A helper function to convert the integer policy to a human-readable string.
const char* get_policy_name(int policy) {
    switch (policy) {
        case SCHED_OTHER:
            return "SCHED_OTHER (Standard)";
        case SCHED_FIFO:
            return "SCHED_FIFO (Real-Time)";
        case SCHED_RR:
            return "SCHED_RR (Real-Time)";
        case SCHED_BATCH:
            return "SCHED_BATCH";
        case SCHED_IDLE:
            return "SCHED_IDLE";
        default:
            return "Unknown Policy";
    }
}

int main() {
    // Get the Process ID of the current running process.
    pid_t pid = getpid();
    int current_policy;
    struct sched_param params;

    printf("--- Getting and Modifying Scheduler Policy for PID: %d ---\n", pid);

    // --- 1. Get and Display the Current Policy ---
    // sched_getscheduler() returns the policy for the given PID.
    current_policy = sched_getscheduler(pid);
    if (current_policy == -1) {
        perror("sched_getscheduler failed");
        return 1;
    }
    printf("Current policy: %s\n", get_policy_name(current_policy));

    // --- 2. Change the Policy to SCHED_FIFO ---
    printf("\nAttempting to set policy to SCHED_FIFO...\n");

    // For real-time policies, we must set a priority.
    // We'll get the minimum valid priority for SCHED_FIFO.
    params.sched_priority = sched_get_priority_min(SCHED_FIFO);
    if (params.sched_priority == -1) {
        perror("sched_get_priority_min for FIFO failed");
        return 1;
    }

    // sched_setscheduler() sets both the policy and parameters (like priority).
    if (sched_setscheduler(pid, SCHED_FIFO, &params) == -1) {
        perror("sched_setscheduler for FIFO failed. (Did you run with sudo?)");
        return 1;
    }

    // Verify the change
    current_policy = sched_getscheduler(pid);
    printf("New policy: %s\n", get_policy_name(current_policy));
    printf("Priority set to: %d\n", params.sched_priority);

    // --- 3. Change the Policy to SCHED_RR ---
    printf("\nAttempting to set policy to SCHED_RR...\n");

    // Get the minimum valid priority for SCHED_RR.
    params.sched_priority = sched_get_priority_min(SCHED_RR);
     if (params.sched_priority == -1) {
        perror("sched_get_priority_min for RR failed");
        return 1;
    }

    // Set the new policy
    if (sched_setscheduler(pid, SCHED_RR, &params) == -1) {
        perror("sched_setscheduler for RR failed");
        return 1;
    }

    // Verify the change
    current_policy = sched_getscheduler(pid);
    printf("New policy: %s\n", get_policy_name(current_policy));
    printf("Priority set to: %d\n", params.sched_priority);

    return 0;
}