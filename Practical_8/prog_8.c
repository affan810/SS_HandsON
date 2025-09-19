/*	
============================================================================

	Shaikh Affan Rais Ahmed [MT2025016]

	Write a program to open a file in read only mode, read line by line and display each line as it is read.
	Close the file when end of file is reached.
============================================================================

	*/

#include<stdio.h>
int main()
{
	char *f = "file_8.txt";
	FILE *file = fopen(f, "r");
	
	if(file == NULL){
		perror("Can't open the file");
		return 1;
	}

	char l[256];

	while(fgets(l,sizeof(l), file) != NULL){
		printf("%s", l);
	}

	fclose(file);

	return 0;
}

/*	OUTPUT :
	affan810@affan810VM:~/Practicals/Practical_8$ ./prog_8
	My
	Name
	Is
	-
*/
