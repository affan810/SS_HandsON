/*
============================================================================

	Shaikh Affan Rais Ahmed [MT2025016]

	Write a program to create three child processes. The parent should wait for a particular child (use waitpid system call).
============================================================================
*/

#include<stdio.h>
#include<unistd.h>
#include<sys/wait.h>

int main()
{
	int i,j,k;

	if(!(i = fork()))
	{
		sleep(1);
	}
	else
	{
		if(!(j = fork()))
			sleep(3);
		else
		{
			if(!(k = fork()))
				sleep(10);
			else
				waitpid(j, NULL, 0);
		}
	}
	return 0;
}

/*OUTPUT

affan810@affan810VM:~/CS513-SS/Hands-On-List1-Files/P25$ ./a.out
Parent waiting for Child C
Child A created !!!
Putting Child A to sleep for 5 secs
Child B Created
Putting Child B to sleep for 10 secs
Child C Created !!
Putting Child C to sleep for 15 secs
Child A Woke up
Child B Woke up
Child C Woke up
Child C has exited with exit status: 0
*/