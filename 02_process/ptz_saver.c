#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char *argv[])
{

	if (argc != 7)
	{
		fprintf(stderr, "Usage: %s --enable <0/1> --pan <deg> --tilt <deg>\n", argv[0]);
		return 1;
	}

	int ptz_enable = -1;
	int max_pan = -1;
	int max_tilt = -1;

	for (int i = 1; i < argc; i++)
	{	
		if (strcmp(argv[i], "--enable") == 0)
		{
			ptz_enable = atoi(argv[i + 1]);		
			++i;		
		}
		else if (strcmp(argv[i], "--pan") == 0)
		{
			max_pan = atoi(argv[i + 1]);		
			++i;		
		}
		else if (strcmp(argv[i], "--tilt") == 0)
		{
			max_tilt = atoi(argv[i + 1]);
			++i;		
		}
	}
	
	if (ptz_enable == -1 || max_pan == -1 || max_tilt == -1)
	{
		fprintf(stderr, "Error: all parameters required.\n");
		return 1;
	}

	FILE *fp = fopen("ptz_config.txt","w");
	if (fp == NULL)
	{
		perror("open config fail");
		return 1;
	}
	
	fprintf(fp, "# PTZ configuration saved by ptz_saver\n");
	fprintf(fp,"ptz_enable=%d\nmax_pan=%d\nmax_tilt=%d\n",ptz_enable,max_pan,max_tilt);
	printf("ptz_enable=%d\nmax_pan=%d\nmax_tilt=%d\n",ptz_enable,max_pan,max_tilt);
	fclose(fp);

	sync();

	return 0;
}
