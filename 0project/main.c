/*
 * main.c
 *
 *  Created on: Jan 20, 2024
 *      Author: nvfer
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "node.h"
#include "tree.h"
//#include: node, tree (3 nodes), header, header node, header tree
//note binary tree only judges first letter
//must produce 3 files
//must error out on bad filetypes.
//must error out properly on nonexistent files.
//detect incorrect input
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

//func to handle arguments, switched to help or based on argcount.
int argHandler(int argc, char** argv){
	int option;
	if(argc > 3){
			fprintf(stderr, "Too many arguments");
			help();
	}
	while((option = getopt(argc, argv, "h"))!= -1){
		switch(option){
			case 'h':
				help();
				return 3;
			default:
				break;
		}
	}
	if(argc == 3 && strlen(argv[1]) == 1 && argv[1] == "<"){
		return 2;
	}else if(argc == 2){
		return 1;
	}else if(argc == 1){
		return 0;
	}
	help();
	return -1;
}



int main(int argc, char** argv[]){
	char* fName = NULL;
	//checks how the program was launchedi, necessary as argv is sometimes 
	//discarded/comes back incorrectly from argHandler. brute force
	if(argc == 2){
		fName = malloc(strlen(argv[1]));
		fName = argv[1];
	}else if(argc == 3 && argv[1] == "<"){
		fName = malloc(strlen(argv[2]));
		fName = argv[2];	
	}
	else{
		fName = "output";
	}
	if((fileOpener(fName, "preorder") == 1) 
		|| (fileOpener(fName, "inorder") == 1)
		|| (fileOpener(fName, "postorder") == 1)){
		return 1;
	}
	int style = argHandler(argc, argv);
	struct node* rootNode = NULL;
	//takes user to keyboard entry or psuedo keyboard entry
	if( style == 0){ 
		printf("Input information into a file via keyboard"
			"\nor by file input redirection.\n"
			"Hit [CTRL-D] to send keyboard input]\n");
		rootNode = kbEntry(rootNode);
	}else if(style == 1){
		rootNode = fileEntry(fName, rootNode);		
	}else{
		fprintf(stderr,"ERROR: main.c: main: Invalid invoke uncaught.");
		return 1;
	}	
	printPreOrder(rootNode, 0, fName);
	printInOrder(rootNode, 0, fName);
	printPostOrder(rootNode, 0, fName);
	deleteTree(rootNode);
	
	return 0;
}
