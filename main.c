#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <time.h>
#include "display.h"

int has_extension(const char *filename, const char *extensions) // Initial declaration of length
{
	size_t len_filename = strlen(filename);
	size_t len_extension = strlen(extensions);
	return len_filename >= len_extension && strcmp(filename + len_filename - len_extension, extensions) == 0;
}

int main(void) 
{
	const char *docs_dir = "/home/Goober/Documents/C_Stuff/Tips/Docs";
	const char *extensions[] = { // This takes in the extensions for the files that will be accepted
	          ".txt",
	          ".md"
        };
        enum { MAX_FILES = 100, MAX_PATH = 256 };
        char files[MAX_FILES][MAX_PATH] = {}; // To store files based upon the file found
	int file_count = 0; // This is used to count the number files that are found
	size_t num_extensions = sizeof(extensions) / sizeof(extensions[0]);
	srand(time(NULL)); // Random function used to select the random file that is found
	DIR *dir = opendir(docs_dir);
	if(!dir)
	{
		printf("No such directory exists!");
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
				char path[MAX_PATH];
				snprintf(path, sizeof(path), "%s/%s", docs_dir, entry -> d_name);
				if(file_count < MAX_FILES)
				{
				  snprintf(files[file_count], sizeof(files[file_count]), "%s", path);
                                }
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
        if (fptr == NULL)
        {
              printf("Nothing exists in that file \n");
              return 1;
        }
        enum { MAX_TIPS = 1000, TIP_LEN = 200 };
        char tips[MAX_TIPS][TIP_LEN];
        int tip_count = 0;
        char data[TIP_LEN];
        while(fgets(data, sizeof(data), fptr) != NULL)
        {
              data[strcspn(data, "\n")] = '\0';
              if(tip_count < MAX_TIPS)
                    memcpy(tips[tip_count], data, TIP_LEN);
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
