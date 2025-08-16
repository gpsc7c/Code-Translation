#include <stdio.h>
#include <string.h>
#ifndef FILEGRAB_H_
#define FILEGRAB_H_
//func to bring in the filename
char* userIntake(char* inFile){
	char line[50];
	int c, extra;
	size_t size = sizeof(char)*50;

	printf("\nInput a filename to create to output to, letters only, "
		"max chars 50.\n"
		"this will override other files of the same name:\n");
	fflush(stdout);
	if(fgets(line, size, stdin) == NULL){
		fprintf(stderr, "\nERROR: No file name was input, outputting tree to stdout.");
		return "output";
	}else if (line[strlen(line)-1] != '\n'){ //checks if too long/no eof/nl
		extra = 0;
		while(((c = getchar()) != '\n') && c != EOF){
			extra = 1;
		}
		if(extra == 1){
			fprintf(stderr, "\nERROR: File name was too long, outputting tree to stdout.");
			return "output";
		}else{return line;}
	}
	
	//if no issues, rm newline and give string to main
	line[strlen(line)-1] = '\0';
	return line;	
}

#endif
