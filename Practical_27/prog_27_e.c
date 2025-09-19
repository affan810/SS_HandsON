July/*
============================================================================

    Shaikh Affan Rais Ahmed [MT2025016]

    Write a program to execute ls -Rl by the following system calls
    e. execvp
============================================================================
*/
#include <stdio.h>
#include <unistd.h>
int main()
{
    // it will use environment variable PATH to run executable PATH .
    // it does not required entire file path as we did in execl().
    char *path = "ls";
    char *argv[] = {path, "-Rl", NULL};
    execvp(path, argv);
    return 0;
}

/*  OUTPUT :
    affan810@affan810VM:~/Practicals/Practical_27$ ./prog_27_e
    .:
    total 116
    -rwxrwxr-x 1 --*-- 15968 July 30 10:47 prgo_27_c
    -rwxrwxr-x 1 --*-- 15968 July 30 10:43 prog_27_a
    -rw-rw-r-- 1 --*--   990 July 30 10:44 prog_27_a.c
    -rwxrwxr-x 1 --*-- 15968 July 30 10:45 prog_27_b
    -rw-rw-r-- 1 --*--  1123 July 30 10:46 prog_27_b.c
    -rwxrwxr-x 1 --*-- 15968 July 29 20:02 prog_27_c
    -rw-rw-r-- 1 --*--   511 July 30 10:47 prog_27_c.c
    -rwxrwxr-x 1 --*-- 16016 July 30 10:48 prog_27_d
    -rw-rw-r-- 1 --*--  1084 July 30 10:50 prog_27_d.c
    -rwxrwxr-x 1 --*-- 16016 July 30 10:51 prog_27_e
    -rw-rw-r-- 1 --*--   427 July 30 10:51 prog_27_e.c

*/