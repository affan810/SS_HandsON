/*
============================================================================

	Shaikh Affan Rais Ahmed [MT2025016]

	Write a program to copy file1 into file2 ($cp file1 file2).
============================================================================

	*/
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<fcntl.h>

int main(int argc, char *argv[])
{
	if(argc != 3){
		perror("Invalid parameter");
		return 0;
	}

	FILE *f1 = fopen(argv[1], "r");
	FILE *f2 = fopen(argv[2], "w");

    char c;
	while((c= fgetc(f1)) != EOF){
		fputc(c, f2);
	}
	
	return 0;
}

/*	OUTPUT :
	affan810@affan810VM:~/Practicals/Practical_7$ ./prog7 file_7_a.txt file_7_b.txt
	affan810@affan810VM:~/Practicals/Practical_7$ cat file_7_a.txt
	Hello World

	My name is -
	affan810@affan810VM:~/Practicals/Practical_7$ cat file_7_b.txt
	Hello World

	My name is -

*/
