#include<stdio.h>
#include"file_inclusion.h"
void process_includes(FILE *fp1,FILE *fp2)
{
	char line[256];
	char filename[100];
	FILE *fp3;
	int ch;
	while(fgets(line,sizeof(line),fp1)!=NULL)
	{
		if(sscanf(line," #include \"%99[^\"]\"",filename)==1)
		{
			fp3=fopen(filename,"r");
			if(fp3==NULL)
			{
				printf("Header file not founf:%s\n",filename);
				continue;
			}
			while((ch=fgetc(fp3))!=EOF)
			{
				fputc(ch,fp2);
			}
			fclose(fp3);
		}
		else
		{
			fputs(line,fp2);
		}
	}
}

