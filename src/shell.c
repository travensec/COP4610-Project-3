#include "shell.h"
#include "navigation.h"
#include "create.h"
#include "openfile.h"
#include "delete.h"
#include "update.h"
#include <stdio.h>
#include <string.h>

//returns the text between the first and last " in the line, NULL otherwise
static char *get_quoted(char *input){
	char *start = strchr(input, '"');
	char *end = strrchr(input, '"');

	if (start == NULL || end == start) return NULL;
	*end = '\0';
	return start + 1;
}

//runs one command line (everything except a plain "exit", which main handles)
//checks the argument count & prints a usage message if it's wrong
void run_command(FAT32 *image, tokenlist *tokens, char *input)
{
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
}