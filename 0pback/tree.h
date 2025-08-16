/*
 * tree.h
 *
 *  Created on: Jan 20, 2024
 */
#include "node.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#ifndef TREE_H_
#define TREE_H_
const int MAX_WORD_LENGTH = 140;	//based on third longest word in the 
					//world, others are over 256 chars so
					//limited based on that
///////////////////////////////////////////////////////
//TESTING FUNCTION EXISTS TO AUTOMATE PART OF TESTING//
//WHEN MEMORY IS BEING HANDLED DO NOT TOUCH          //
//?////////////////////////////////////////////////////
/*void displayNode(struct node* chkNd){
	fprintf(stdout, "%p\n", chkNd);

	if(chkNd == NULL) return;
	fprintf(stdout, "  %s\n", chkNd->letters);
}*/

////////////////////////////////////////////////
//allocate mem for new node and insert payload//
////////////////////////////////////////////////
struct node* newNode(char* letters, int length){ // Allocate mem for new node
	struct node* makeNode
		= (struct node*)malloc(sizeof(struct node));

	//allocate memory
	makeNode->letters = malloc(sizeof(char) * length);
	//initialize children as NULL
	makeNode->left = NULL;
	makeNode->mid = NULL;
	makeNode->right = NULL;
	//assign lettera
	memcpy(makeNode->letters, letters, length);
	return (makeNode);
}
//////////////////////////////////////////////
//insert into tree after checker has ensured//
//the char is fit for the binary tree	    //
//////////////////////////////////////////////
struct node* insert(char dat, char* data, int dataLength, node* startNode){
	//creates a new node by loading up a char array and then putting it in
	if (startNode == NULL){
		return newNode(data, dataLength);
	}
	//handler node to be set based on whether letter val is higher or lower
	struct node** pivot = NULL;

	//as ascii chars have a limit this stays well within int,
	int direction = (tolower(dat) - tolower(startNode->letters[0]));
	//selection for pivot
	if(direction < 0){
		pivot = &startNode->left;
	} else if(direction > 0 ){
		pivot = &startNode->right;
	}else{
		pivot = &startNode->mid;
	}
	//recursive call
	*pivot = insert(dat, data, dataLength, *pivot);
	return startNode;
}
//////////////////////////////////
//ensures input char is a letter//
//////////////////////////////////
bool letterChecker(int c, int cPos){
	if('A' <= c && c <= 'Z'){//checks if uppercase
		 return true;
	}
	if('a' <= c && c <= 'z'){//checks if lowercase
		return true;
	}
	if(c == '\'' && cPos> 0){//checks if non-leading apostrophe
		return true;
	}
	//all other cases
	return false;
}
///////////////////////////////////////////////////////
//for entering into an input file. also takes stdout.//
///////////////////////////////////////////////////////
struct node* fileEntry(FILE* fName, struct node* rootNode){
	int i = 0;				//iterator
	char word[MAX_WORD_LENGTH + 1];		//setup for word
	word[i] = '\0';
	bool skipFlag = false; 			//bool to check for skip cond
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

///////////////////////////////////
//Prints binary tree in preorder //
///////////////////////////////////
void printPreOrder(struct node* rootNode, int depth, FILE* outFile){
	int i = 0;
	if (rootNode == NULL){	//where node does not exist
		return;
	}
	for(; i < depth; i++){
		fprintf(outFile, "  ");
	}
	fprintf(outFile, "%c:%s\n", rootNode->letters[0], rootNode->letters);
	printPreOrder(rootNode->left, depth+1, outFile);
	printPreOrder(rootNode->mid, depth+1, outFile);
	printPreOrder(rootNode->right, depth+1, outFile);
}
///////////////////////////////////
//Prints binary tree in order    //
///////////////////////////////////
void printInOrder(struct node* rootNode, int depth, FILE* outFile){
	int i = 0;
	if (rootNode == NULL){	//where node does not exist
		return;
	}
	printInOrder(rootNode->left, depth+1, outFile);
	for(; i < depth; i++){
		fprintf(outFile, "  ");
	}
	fprintf(outFile, "%c:%s\n", rootNode->letters[0], rootNode->letters);
	printInOrder(rootNode->mid, depth+1, outFile);
	printInOrder(rootNode->right, depth+1, outFile);

}
///////////////////////////////////
//Prints binary tree in postorder//
///////////////////////////////////
void printPostOrder(struct node* rootNode, int depth, FILE* outFile){
	int i = 0;
	if (rootNode == NULL){	//where node does not exist
		return;
	}
	printPostOrder(rootNode->left, depth+1, outFile);
	printPostOrder(rootNode->mid, depth+1, outFile);
	printPostOrder(rootNode->right, depth+1, outFile);
	for(; i < depth; i++){
		fprintf(outFile, "  ");
	}
	fprintf(outFile, "%c:%s\n", rootNode->letters[0], rootNode->letters);
	
}
//////////////////////////////////
//deletes the entire binary tree//
//////////////////////////////////
void deleteTree(struct node* rootNode){
	if(rootNode == NULL){	//error handling for tree not existing at all
		fprintf(stderr, "\nERROR: tree.h: deleteTree:\n"
				"Tree does not exist! \n");
		return;
	}
	if(rootNode->left != NULL){
		deleteTree(rootNode->left);
	}
	if(rootNode->mid != NULL){
		deleteTree(rootNode->mid);
	}
	if(rootNode->right != NULL){
		deleteTree(rootNode->right);
	}
	free(rootNode->letters);
	free(rootNode);
}
#endif
