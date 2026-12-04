#include "lexer.h"
#include "imager.h"
#include "navigation.h"
#include "create.h"
#include "openfile.h"
#include "delete.h"
#include "update.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUF_LEN 1000


//returns the text between the first and last " in the line, NULL otherwise
static char *get_quoted(char *input){
	char *start = strchr(input, '"');
	char *end = strrchr(input, '"');

	if (start == NULL || end == start) return NULL;
	*end = '\0';
	return start + 1;
}

int main(int argc, char * argv[])
{
    if (argc != 2)
    {
        printf("Invalid number of arguments.\n"); // Executable name
		return -1; //error
    }

	FAT32 * image = mount_image(argv[1]); // Pointer to FAT32 object with info about the img file

    if(image == NULL) {   // Error case
		free(image);
        return -1;
    }

	printf("Image mounted successfully.\n");

	// Print disk info
	//print_info(image);

	while (1) {
		printf("%s", get_image_name());
		printf("%s/> ", image->cwd_path);

		char *input = get_input();
		printf("whole input: %s\n", input);

		tokenlist *tokens = get_tokens(input);
		for (int i = 0; i < tokens->size; i++) {
			printf("token %d: (%s)\n", i, tokens->items[i]);
		}

		// // Handle exit command
		if (tokens->size == 1 && !strcmp(tokens->items[0], "exit"))
		{
			close_image(image);
			free(input);
			free_tokens(tokens);
			break;
		}


		if (tokens->size == 0) {
			// Empty line: nothing to do
		} else if (!strcmp(tokens->items[0], "exit")) { // incorrect usage of exit
			printf("Usage: exit\n");
		} else if (!strcmp(tokens->items[0], "info")) {
			if (tokens->size == 1)
				print_info(image);
			else
				printf("Usage: info\n");
		} else if (!strcmp(tokens->items[0], "ls")) {
			if (tokens->size == 1)
				cmd_ls(image);
			else
				printf("Usage: ls\n");
		} else if (!strcmp(tokens->items[0], "cd")) {
			if (tokens->size == 2)
				cmd_cd(image, tokens->items[1]);
			else
				printf("Usage: cd [DIRNAME]\n");
		} else if (!strcmp(tokens->items[0], "mkdir")) {
			if (tokens->size == 2)
				cmd_mkdir(image, tokens->items[1]);
			else
				printf("Usage: mkdir [DIRNAME]\n");
		} else if (!strcmp(tokens->items[0], "creat")) {
			if (tokens->size == 2)
				cmd_creat(image, tokens->items[1]);
			else
				printf("Usage: creat [FILENAME]\n");
		} else if (!strcmp(tokens->items[0], "open")) {
			if (tokens->size == 3)
				cmd_open(image, tokens->items[1], tokens->items[2]);
			else
				printf("Usage: open [FILENAME] [FLAGS]\n");
		} else if (!strcmp(tokens->items[0], "close")) {
			if (tokens->size == 2)
				cmd_close(image, tokens->items[1]);
			else
				printf("Usage: close [FILENAME]\n");
		} else if (!strcmp(tokens->items[0], "lsof")) {
			if (tokens->size == 1)
				cmd_lsof();
			else
				printf("Usage: lsof\n");
		} else if (!strcmp(tokens->items[0], "lseek")) {
			if (tokens->size == 3)
				cmd_lseek(image, tokens->items[1], tokens->items[2]);
			else
				printf("Usage: lseek [FILENAME] [OFFSET]\n");
		} else if (!strcmp(tokens->items[0], "read")) {
			if (tokens->size == 3)
				cmd_read(image, tokens->items[1], tokens->items[2]);
			else
				printf("Usage: read [FILENAME] [SIZE]\n");
		} else if (!strcmp(tokens->items[0], "rm")) {
			if (tokens->size == 2)
				cmd_rm(image, tokens->items[1]);
			else
				printf("Usage: rm [FILENAME]\n");
		} else if (!strcmp(tokens->items[0], "rmdir")) {
			if (tokens->size == 2)
				cmd_rmdir(image, tokens->items[1]);
			else
				printf("Usage: rmdir [DIRNAME]\n");
		} else if (!strcmp(tokens->items[0], "write")) {
			char *text = NULL;
			if (tokens->size >= 3 && tokens->items[2][0] == '"')
				text = get_quoted(input);
			if (text != NULL)
				cmd_write(image, tokens->items[1], text);
			else
				printf("Usage: write [FILENAME] \"[STRING]\"\n");
		} else if (!strcmp(tokens->items[0], "mv")) {
			if (tokens->size == 3)
				cmd_mv(image, tokens->items[1], tokens->items[2]);
			else
				printf("Usage: mv [SOURCE] [DEST]\n");
		} else {
			printf("%s: command not found\n", tokens->items[0]);
		}
		free(input);
		free_tokens(tokens);
	}
	
	free(image);
	printf("Sucessfully unmounted image.\n");
	printf("Exiting...\n");
	return 0;
}