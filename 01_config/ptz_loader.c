#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
	FILE *fp = fopen("ptz_config.txt","r");
	if (fp == NULL)
	{
		perror("File error");
		return 1;
	}

	char buffer[128];
	int ptz_enable = 0;
	int max_pan = 0;
	int max_tilt = 0;
	
	while(fgets(buffer,sizeof(buffer), fp))
	{
		// 去除换行符
		buffer[strcspn(buffer,"\n")] = '\0';

		// 跳过空格和注释行
		if (buffer[0] == '\0' || buffer[0] == '#')
		{
			continue;
		}

		char *pos = strchr(buffer, '=');
		if (pos == NULL)
		{
			continue;	//跳过无效行
		}

		*pos = '\0';	//分割key和value

		if (strcmp(buffer, "ptz_enable") == 0)
		{
			ptz_enable = atoi(pos + 1);
		}
		else if (strcmp(buffer, "max_pan") == 0)
		{
			max_pan = atoi(pos + 1);
		}
		else if (strcmp(buffer, "max_tilt") == 0)
		{
			max_tilt = atoi(pos + 1);
		}	
	}
		printf("PTZ enabled: %d\n", ptz_enable);
		printf("Max Pan: %d\n", max_pan);
		printf("Max Tilt: %d\n",max_tilt);
		fclose(fp);
		return 0;
}
