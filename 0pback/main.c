/*
 * main.c
 *
 *  Created on: Jan 20, 2024
 *      Author: nvfer
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include "node.h"
#include "tree.h"
//#include: node, tree (3 nodes), header, header node, header tree
//note binary tree only judges first letter
//must produce 3 files
//must error out on bad filetypes.
//must error out properly on nonexistent files.
//detect incorrect input

/////////////////////
//help function(-h)//
/////////////////////
void help(){
	printf("This program exists to create files traversing through\n"
			"a binary tree created by user or file input.\n"
			"commands:\n"
			"-h: standard help command. Will be activated on\n"
			"	 improper program execution as well.\n"
			"no input: reads from keyboard until simulated EOF.\n"
			"< [filename]: same as above, but replacing [filename]\n"
			"	 with a file to be read from as if it were keyboard\n"
			"	 input.\n"
			"[filename]: replacing [filename] with the actual file\n"
			"	 to be read from's name, reads from file as a file.\n");

}

//////////////////////////////////////////////////////////
//handles the user arguments to set stdout or file input//
//or request help                                       //
//////////////////////////////////////////////////////////
int argHandler(int argc, char** argv, char** fName){
	int option;
	if(argc > 4){	//case where impossible number of args
			fprintf(stderr, "Too many arguments");
			help();
	}
	while((option = getopt(argc, argv, "h"))!= -1){//standard -h case
		switch(option){
			case 'h': return 3;
		}
	}
	int remaining = argc - optind;//count of remaining args, assume -h 1sr
	switch(remaining){
		case 0: *fName = NULL;
			break;
		case 1: *fName = argv[optind]; 
			break;
		default: return 3;
	}
	return 0;
}

/////////////////////////////
//outputs output file names//
/////////////////////////////
char* fileNamer(char* fName, char* exte, char* extefix){
	int i;
	//grab name size, fill out, then append suffix and return
	exte = malloc(sizeof(char) * (strlen(fName) + strlen(extefix) + 1));
	for(i = 0; i < strlen(fName); i++){
		exte[i] = fName[i];
	}
	strcat(exte, extefix);
	return exte;
}
//////////////////////////////////////
//generates the files for the output//
//////////////////////////////////////
void fileGen(char* fName, struct node* rootNode){
	//generate and populate vars
	char *preName, *inName, *postName, *prefix, *infix, *postfix;
	preName = inName = postName = NULL;
	prefix = ".preorder";
	infix = ".inorder";
	postfix = ".postorder";
	preName = fileNamer(fName, preName, prefix);
	inName = fileNamer(fName, inName, infix);
	postName =fileNamer(fName, postName, postfix);
	//create the files
	FILE* preFile = fopen(preName, "wa");
	FILE* inFile = fopen(inName, "wa");
	FILE* postFile = fopen(postName, "wa");
	//handle errors
	if(preFile == NULL){
		fprintf(stderr, "ERROR: main.c: main: File can't be opened\n");
		exit(1);
	}else if(inFile == NULL){
		fprintf(stderr, "ERROR: main.c: main: File can't be opened\n");
		exit(1);
	}else if(postFile == NULL){
		fprintf(stderr, "ERROR: main.c: main: File can't be opened\n");
		exit(1);
	}
	//call ordered filegen
	printPreOrder(rootNode, 0, preFile);
	printInOrder(rootNode, 0, inFile);
	printPostOrder(rootNode, 0, postFile);
}
////////////////////////////////////////////////////////////////////////////////
//takes in args and calls different versions of the program based on said args//
////////////////////////////////////////////////////////////////////////////////
int main(int argc, char** argv){
	char* fName = NULL;
	FILE* fHandle = NULL;
	if(argHandler(argc, argv, &fName) != 0){
		help();
		return 0;
	}
	if(fName == NULL){ //takes user to keyboard entry or redirected entry
		printf("\nInputting information into a file via keyboard"
			"\nor by file input redirection.\n"
			"If user is using keyboard entry, remember to type"
			" [CTRL-D] to submit.\n");
		fHandle = stdin;
		fName = "output";
	}else{//takes file input
		printf("\nIntaking file %s\n", fName);
		fHandle = fopen(fName, "r");
		if(fHandle == NULL){
			fprintf(stderr, "ERROR: main.c: main: File does not" 
			" exist at specified location or can't be opened\n");
			return -1;
		}
	}
	//create node and send to binary tree construction, then to output gen 
	struct node* rootNode = NULL;
	rootNode = fileEntry(fHandle, rootNode);		
	fileGen(fName, rootNode);
	
	return 0;
}
