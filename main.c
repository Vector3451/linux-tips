#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <time.h>
#include "display.h"

int has_extension(const char *directory, const char *extensions) //Initial declaration of length
{
	size_t len_directory = strlen(directory);
	size_t len_extension = strlen(extensions);
	return len_directory >= len_extension && strcmp(directory + len_directory - len_extension, extensions) == 0;
}

int main(void) 
{
	const char *directory = "/home/Goober/Documents/C_Stuff/Tips/Docs"; //Directory
	const char *extensions[] = { //This takes in the extensions for the files that will be accepted
	          ".txt",
	          ".md"
        };
        char files[100][256] = {};
	int file_count = 0;
	size_t num_extensions = sizeof(extensions) / sizeof(extensions[0]);
	srand(time(NULL));
	DIR *dir = opendir(directory);
	if(!dir)
	{
		printf("No existing directory!");
		return 1;
	}
	struct dirent *entry;
	while((entry = readdir(dir)) != NULL)
	{
	        if(strcmp(entry -> d_name, ".") == 0 || strcmp(entry -> d_name, "..") == 0)
	        {
                        continue;
                }
		size_t i = 0;
		while(i < num_extensions)
		{
			if(has_extension(entry -> d_name, extensions[i])) // This will only print .txt files
			{
				char path[256];
				snprintf(path, sizeof(path), "%s/%s", directory, entry -> d_name);
				snprintf(files[file_count], sizeof(files[file_count]), "%s", path);
				file_count++;
			}
			i++;
		}
	}
	closedir(dir);
	if(file_count == 0)
	{
              printf("No matching files found. \n");
              return 1;
        }
        int random_index = rand() % file_count;
        FILE *fptr = fopen(files[random_index], "r");
        char tips[1000][200];
        int tip_count = 0;
        if(fptr == NULL)
	{
	      printf("Nothing exists in that file");
        }
        char data[200];
        while(fgets(data, sizeof(data), fptr) != NULL)
        {
              data[strcspn(data, "\n")] = '\0';
              strcpy(tips[tip_count], data);
              tip_count++;
        }
        if(tip_count == 0)
        {
              printf("The selected file contains no tips. \n");
              return 1;
        }
        int random_tip = rand() % tip_count;
        char category[64];
        extract_category(files[random_index], category, sizeof(category));
        print_tip_box(category, tips[random_tip]);
        fclose(fptr);
	return 0;
}
