#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include "ttoken.h"
#include "langscan.h"
#include "linkedlist.h"
#define MAX_LENGTH 8
#define ERROROUT -1
#ifndef SCANL_H
#define SCANL_H
const char* keys[] = {"start", "stop", "while", "repeat", "until", "label", "return", "cin", "cout", "tape", "jump", "if", "then", "pick", "create", "set", "func"};
/*char filter(FILE* fName){return '\0';}
char lookAhead(FILE* fName, char nextChar){
	nextChar = filter(fName);
	return nextChar;
}*/
void printErr(int err, int row, int column){
	int errNo = 0 - err;
	fprintf(stdout,"ERROR: scanner.h: FSADriver: %s on row %d at character %d.\n", errorTexts[errNo], row, column);
}
Ttoken tokenSetter(int tkID, char* tkStr, int tkRow, int tkCol){
	Ttoken token;
	token.tokenID = tkID;
	token.tokenInstance = tkStr;
	token.row = tkRow;
	token.column = tkCol;
	return token;
}
Ttoken FSADriver(FILE* fName, char* nextChar, int row, int* col){//Arg exists for making col int a ptr
	int column = *col;
	state_t state = s1; //0 = state1 here
	state_t nextState;
	char tokString[9] = {'\0','\0','\0','\0','\0','\0','\0','\0','\0'}/*= malloc(sizeof(char)*(MAX_LENGTH+1))*/;
	//*tokString = '\0';
	while(state != FINAL){
		nextState = FSAStates[state][selector(nextChar[0])];
		if(nextState < s1){
			printErr(nextState, row, *col);
			exit(-1);
		}
		if(nextState == s30){	
			return(tokenSetter(-1, NULL, row, column));
		}
		if(strlen(tokString) > 7){
			nextState = FINAL;
		}
		if(nextState == FINAL){
			if(state == s2){
				return(tokenSetter(kwFinder(tokString),tokString,row,column));
			}
			else{
				return(tokenSetter(tokFinder(state), tokString, row, column));
			}
		}
		else{
			state = nextState;
			strcat(tokString,nextChar);
			nextChar[0] = fgetc(fName);
			*col = *col + 1;
		}
	}
	return tokenSetter(-2, NULL, -1, -1);	
}
void fileScan(FILE* fName){
	int *col = malloc(sizeof(int));
	int row = 1;
	char c[2] = {'\0','\0'};				//iterator
	*col = 0;
	Ttoken* token = malloc(sizeof(Ttoken));
	token->tokenInstance= malloc(sizeof(char)*MAX_LENGTH+1);
	//Link *root = malloc(sizeof(Link));
	c[0] = fgetc(fName);
	while (c[0] != EOF) {
		*col = *col + 1;
		if(!isspace(c[0])){
			*token = FSADriver(fName, c, row, col);
		}
		if(isspace(c[0])){
			c[0] = fgetc(fName);
		}
		//skip to end of line if a comment
		if(token->tokenID == -1){
			while(c[0] != '\n' && c[0] != EOF){
				c[0] = fgetc(fName);
			}
		}
		//increment row if end of line reached
		if(c[0] == '\n'){
			row++;
			*col = 0;
		}
		if(token->tokenID >= 0){
	//		root = insert(root, token);;
		}
	}
/*	FILE* output = NULL;
	fHandle = fopen(output, "wa");
	outputList(root);
	deleteList(root);*/
}
/*
struct node* fileEntry(FILE* fName, struct node* rootNode){
	int i = 0;				//iterator
	char word[MAX_WORD_LENGTH + 1];		//setup for word
	word[i] = '\0';
	bool skipFlag = false; 			//bool to check for skip cond
t
	int c;					//char holder
	while ((c = fgetc(fName)) != EOF) {
		if(skipFlag){//current word marked for skipping, continue to end
			skipFlag = letterChecker(c, i);
			continue;
		}
		//is character legal to extend string? if yes, do
		//else, terminate and insert current word 
		if(letterChecker(c, i)){
			if(i == MAX_WORD_LENGTH) {
				fprintf(stderr, "ERROR: tree.h: fileEntry: "
					"Too long word encountered, " 
				       "skipping to prevent buffer overflow\n");
				skipFlag = true;
				i = 0;
				word[i] = '\0';
			}else{
				word[i++] = c;
				word[i] = '\0';
			}
		}else if (i > 0){
			//insert non-empty word into tree
			rootNode= insert(word[0], word, strlen(word), rootNode);
			
			//start new word
			i = 0;
			word[i] = '\0';
		}
	}
	if(i > 0){
		rootNode= insert(word[0], word, strlen(word), rootNode);
	}
	//free(word);			//leftover in case I need to rework this
	//				//for dynamic alloc in future use
	return rootNode;
}

*/
/*THIS SECTION
 *IS UNDER CONSTRUCTION
 *IT IS PSUEDOCODE
 *TAKEN FROM SUGGESTION
 *DO NOT TAKE SERIOUSLY
 * */
/*
Ttoken FADriver(char nextChar, int row, int column){//assume Nextchar set
	state_t state = s1; //0 = state1 here
	state_t nextState;
	Ttoken token;
	char* S = NULL;
	while(state != FINAL){
		nextState = table[state][nextChar];
		if(nextState <= ERROROUT){
			char* errorType = errorCheck(nextState);
			fprintf(stderr, "ERROR: FADriver: character %i on row "
				"%i causes %s", column, row, errorType);
		}
		if(nextState == FINAL){
			if(state == IDtk){
				if(kwCheck(S)){
					return(KWTK,S);
				}
				else{
					return(IDTK,S);
				}
			}
			else{
				return(Table[state][Token],S);
			}
		}
		else{//Not final
			column++;
			state=nextState;
			append(S,nextChar);
			nextChar=getChar;
		}
	}
}
*/





#endif
