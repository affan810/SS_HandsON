/*  
============================================================================

    Shaikh Affan Rais Ahmed [MT2025016]

    Write a program to execute ls -Rl by the following system calls
    c. execle
============================================================================
*/
#include <stdio.h>
#include <unistd.h>
int main(int argc,char *argv[],char *env[])
{
    //we have to pass environment variable
    char *path = "/bin/ls";
    execle(path, path, "-Rl" ,"prog_27_c",NULL, env);
    return 0;
}

/*  OUTPUT :
    affan810@affan810VM:~/Practicals/Practical_27$ ./prog_27_c
    -rwxrwxr-x 1 --*-- 15968 July 29 20:02 prog_27_c

*/