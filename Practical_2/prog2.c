/* 
============================================================================

   MT2025016 Shaikh Affan Rais Ahmed

   Write a simple program to execute in an infinite loop at the background. Go to /proc directory and
   identify all the process related information in the corresponding proc directory.
============================================================================

   */

#include<stdio.h>
int main()
{
	for(;;){

	}
	return 0;
}

/*	OUTPUT :
	affan810@affan810VM:~/Practicals/Practical_2$ ./prog2 &
	[5] 9732
	affan810@affan810VM:~/Practicals/Practical_2$ cat /proc/9732/status
	Name:	prog2
	Umask:	0002
	State:	R (running)
	Tgid:	9732
	Ngid:	0
	Pid:	9732
	PPid:	3174

*/
