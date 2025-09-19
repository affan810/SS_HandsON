/*  
============================================================================

    Shaikh Affan Rais Ahmed [MT2025016]
    
    Write a program to execute ls -Rl by the following system calls
    b. execlp
============================================================================
*/
#include <stdio.h>
#include <unistd.h>
int main()
{
    // it will use environment variable PATH to run executable PATH .
    // it does not required entire file path as we did in execl().
    char *path = "ls";
    execlp(path, path, "-Rl", NULL);
    return 0;
}

/*  OUTPUT :
    affan810@affan810VM:~/Practicals/Practical_27$ ./prog_27_b
    .:
    total 84
    -rwxrwxr-x 1 --*-- 15968 July 30 10:43 prog_27_a
    -rw-rw-r-- 1 --*--   990 July 30 10:44 prog_27_a.c
    -rwxrwxr-x 1 --*-- 15968 July 30 10:45 prog_27_b
    -rw-rw-r-- 1 --*--   378 July 30 10:45 prog_27_b.c
    -rwxrwxr-x 1 --*-- 15968 July 29 20:02 prog_27_c
    -rw-rw-r-- 1 --*--   225 July 29 19:58 prog_27_c.c
    -rwxrwxr-x 1 --*-- 16016 July 29 20:01 prog_27_d
    -rw-rw-r-- 1 --*--   156 July 29 19:52 prog_27_d.c
    -rw-rw-r-- 1 --*--   291 July 29 19:54 prog_27_e.c
*/