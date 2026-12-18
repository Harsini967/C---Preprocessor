#include<stdio.h>
#include"comment_removal.h"
void remove_comments(FILE *fp1,FILE *fp2)
{
	int ch;
	while((ch=fgetc(fp1))!=EOF)
	{
		if(ch=='/')
		{
			int next=fgetc(fp1);
			if(next=='/')
			{
				while((ch=fgetc(fp1))!=EOF && ch!='\n');

				if(ch=='\n')
					fputc('\n',fp2);
			}
			else if(next=='*')
			{
				int prev=0;
				while((ch=fgetc(fp1))!=EOF)
				{
					if(prev=='*' && ch=='/')
						break;
					if(ch=='\n')
						fputc('\n',fp2);
					prev=ch;
				}
			}
			else
			{
				fputc(ch,fp2);
				if(next!=EOF)
					fputc(next,fp2);
			}
		}
		else
		{
			fputc(ch,fp2);
		}
	}
}

