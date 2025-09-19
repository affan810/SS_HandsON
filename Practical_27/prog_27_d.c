/*
============================================================================

    Shaikh Affan Rais Ahmed [MT2025016]

    Write a program to execute ls -Rl by the following system calls
    d. execv
============================================================================
*/
#include <stdio.h>
#include <unistd.h>
int main()
{
    char *path = "/bin/ls";
    char *argv[] = {path,"-Rl",NULL};
    execv(path, argv);
    return 0;
}

/*  OUTPUT :
    affan810@affan810VM:~/Practicals/Practical_27$ ./prog_27_d
    .:
    total 100
    -rwxrwxr-x 1 --*-- 15968 Aug 30 10:47 prgo_27_c
    -rwxrwxr-x 1 --*-- 15968 Aug 30 10:43 prog_27_a
    -rw-rw-r-- 1 --*--   990 Aug 30 10:44 prog_27_a.c
    -rwxrwxr-x 1 --*-- 15968 Aug 30 10:45 prog_27_b
    -rw-rw-r-- 1 --*--  1123 Aug 30 10:46 prog_27_b.c
    -rwxrwxr-x 1 --*-- 15968 Aug 29 20:02 prog_27_c
    -rw-rw-r-- 1 --*--   511 Aug 30 10:47 prog_27_c.c
    -rwxrwxr-x 1 --*-- 16016 Aug 30 10:48 prog_27_d
    -rw-rw-r-- 1 --*--   270 Aug 30 10:48 prog_27_d.c
    -rw-rw-r-- 1 --*--   291 Aug 29 19:54 prog_27_e.c

*/