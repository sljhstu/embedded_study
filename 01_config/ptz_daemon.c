#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <string.h>

typedef struct Ptz_config {
    int enable;
    int pan;
    int tilt;
}Ptz_config;

pid_t child_pid = 0;

Ptz_config read_config()
{
	FILE *fp = fopen("ptz_config.txt","r");
	if (fp == NULL)
	{
		perror("Open ptz_config.txt fail!");
		return (Ptz_config){0,0,0};	
	}

	Ptz_config config = {0,0,0};	
	char buffer[128];
	char *pos =NULL;
	while(fgets(buffer, 128, fp) != NULL)
	{
		buffer[strcspn(buffer, "\n")] = '\0';
		pos = strchr(buffer, '=');
		if (pos == NULL)
		{
			continue;
		}
		*pos = '\0';
		if (strcmp(buffer, "ptz_enable") == 0)
		{
			config.enable = atoi(pos + 1);
		}
		else if (strcmp(buffer, "max_pan") == 0)
		{
			config.pan = atoi(pos + 1);
		}
		else if (strcmp(buffer, "max_tilt") == 0)
		{
			config.tilt = atoi(pos + 1);
		}
	}
	fclose(fp);
	return config;
}

void exit_handle(int sig)
{
	if (child_pid > 0)
	{
		kill(child_pid,SIGTERM);
		wait(NULL);
	}
	exit(0);
}

int main()
{
	signal(SIGINT, exit_handle);
	
	pid_t pid = fork();

	if (pid < 0)
	{
		printf("fork() fail\n");
	}
	else if (pid == 0)
	{
		static volatile sig_atomic_t config_update = 0;

		void handle_update(int sig)
		{
			config_update = 1;
		}
		signal(SIGUSR1, handle_update);
		while(1)
		{
			if (config_update)
			{
				config_update = 0;

				printf("[ptz] Received update signal\n");
				//读取文件配置  
				Ptz_config config = read_config();
				if (config.enable == 1)
				{
					printf("Moving to pan=%d, tilt=%d\n",config.pan,config.tilt);
				}
				else
				{
					printf("[PTZ] PTZ disabled, entering sleep mode\n");
				}
			}
			pause();
		}
	}
	else
	{
		child_pid = pid;
		Ptz_config old_config = {0};
		Ptz_config new_config = {0};
		while(1)
		{
			new_config = read_config();
			if (old_config.enable != new_config.enable || old_config.pan != new_config.pan || old_config.tilt != new_config.tilt)
			{
				kill(pid,SIGUSR1);
				old_config = new_config;
			}
			sleep(2);
		}

	}
	return 0;
}
