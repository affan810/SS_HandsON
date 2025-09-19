/*  
============================================================================

    Shaikh Affan Rais Ahmed [MT2025016]
    
    Write a program to execute an executable program.
    a. use some executable program
    b. pass some input to an executable program. (for example execute an executable of $./a.out name)
============================================================================
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    char *executable = "./a.out";
    char *arg1 = "This string is passed as value";         
    char *args[] = {executable, arg1, NULL};

    if (execvp(executable, args) == -1) {
        perror("Error in executing the program");
        exit(EXIT_FAILURE);
    }
    return 0;
}

/*  OUTPUT :
    affan810@affan810VM:~/Practicals/Practical_26$ gcc -o a.out external.c
    affan810@affan810VM:~/Practicals/Practical_26$ gcc -o prog_26 prog_26.c
    affan810@affan810VM:~/Practicals/Practical_26$ ./prog_26
    This string is passed as value


*/