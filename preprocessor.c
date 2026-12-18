#include<stdio.h>
#include<string.h>
#include"comment_removal.h"
#include"file_inclusion.h"
#include"macro_handler.h"
int main(int argc,char **argv)
{
	FILE *fp1,*fp2,*temp,*temp2;
	char output[100];
	char *p;
	int ch;
	if(argc!=2)
	{
		printf("USAGE: ./mypreprocesspr inputfile.c\n");
		return 1;
	}
	fp1=fopen(argv[1],"r");
	if(fp1==0)
	{
		printf("file is not found\n");
		return 1;
	}
	strcpy(output,argv[1]);
	p=strchr(output,'.');
	if(p!=NULL)
		strcpy(p, ".i");
	else
		strcat(output, ".i");
	fp2=fopen(output,"w");
	if(fp2==NULL)
	{
		printf("output file cannot be created\n");
		fclose(fp1);
		return 1;
	}
	printf("Input file opened successfully\n");
	printf("Output file created: %s\n",output);
	temp=tmpfile();
	temp2=tmpfile();
	if(temp==NULL||temp2==NULL)
	{
		printf("Temporary file cannot be created\n");
		fclose(fp1);
		fclose(fp2);
		return 1;
	}
	process_includes(fp1,temp);
	rewind(temp);
	remove_comments(temp,temp2);
	rewind(temp2);
	process_macros(temp2,fp2);
	fclose(temp);
	fclose(temp2);
	printf("preprocessing completed successfully\n");
	fclose(fp1);
	fclose(fp2);
	return 0;
}

