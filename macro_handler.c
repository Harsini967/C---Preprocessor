#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include"macro_handler.h"
void process_macros(FILE *fp1,FILE *fp2)
{
	char line[200];
	char name[20][50],value[20][50];
	char word[50];
	char temp[50];
	int x,y,z,flag;
	int i,j,k,found;
	int count=0;
	while(fgets(line,sizeof(line),fp1)!=NULL)
	{
		if(sscanf(line,"#define %s %s",name[count],value[count])==2)
		{
			count++;
		}
		else
		{
			i=0;
			while(line[i]!='\0')
			{
				if(isalpha(line[i])||line[i]=='_')
				{
					j=0;
					while(isalnum(line[i])||line[i]=='_')
					{
						word[j]=line[i];
						j++;
						i++;
					}
					word[j]='\0';
					found=0;
					for(k=0;k<count;k++)
					{
						if(strcmp(word,name[k])==0)
						{
							x=0;

							while(value[k][x]!='\0')
							{
								if(isalpha(value[k][x]) || value[k][x]=='_')
								{
									y=0;

									while(isalnum(value[k][x]) || value[k][x]=='_')
									{
										temp[y]=value[k][x];
										y++;
										x++;
									}

									temp[y]='\0';
									flag=0;

									for(z=0;z<count;z++)
									{
										if(strcmp(temp,name[z])==0)
										{
											fprintf(fp2,"%s",value[z]);
											flag=1;
											break;
										}
									}

									if(flag==0)
										fprintf(fp2,"%s",temp);
								}
								else
								{
									fputc(value[k][x],fp2);
									x++;
								}
							}

							found=1;
							break;
						}
					}
					if(found==0)
					{
						fprintf(fp2,"%s",word);
					}
				}
				else{
					fputc(line[i],fp2);
					i++;
				}
			}
		}
	}
}

