#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <stdbool.h>
#include "langscan.h"
#include "ttoken.h"
void error(){
	fprintf(stderr, "An error has occurred");
}
void stats(){}
//factorvars is complete
void factorvars(Ttoken tk, FILE* file, char* c, int* row, int* col, bool* coleql){
	bool create = false;
	bool ident = false;
	if(tk.ID == CREATETK){
		tk = scanner(file, c, row, col);
		create = true;
	}
	if(create == true && tk.ID == IDTK){
		tk = scanner(file, c, row, col);
		ident = true;
	}
	if(ident == true && tk.ID == COLONEQLTK){
		tk = scanner(file, c, row, col);
		*coleql = true;
		return;
	}
	if(ident == true && *coleql == false && tk.ID ==SEMICOLONTK){
		tk = scanner(file, c, row, col);
		return;	
	}
	error();
	return;
}
//vars is complete
void vars(Ttoken tk, FILE* file, char* c, int* row, int* col){
	bool* coleql = false;
	bool create = false;
	if(tk.ID == CREATETK){
		factorvars();
		create = true;	
	}
	if(create == true && *coleql == false){
		return
	}
	if(*coleql == true){
		if(tk.ID != INTTK){
			error();
			return;
		}	
		tk = scanner(file, c, row, col);
		if(tk.ID != SEMICOLONTK){
			error();
			return;
		}
		vars(tk, file, c, row, col);
	}
	return
}
void block(Ttoken tk, FILE* file, char* c, int* row, int* col){


}
void func(Ttoken tk, FILE* file, char* c, int* row, int* col){}
//Identifies BNF for program
void program(Ttoken tk, FILE* file, char* c, int* row, int* col){
	//vars();
	tk = scanner(file, c, row, col);
	if(tk.ID == TAPETK){
		tk = scanner(file, c, row, col);
		if(tk.ID == FUNCTK){
			func();
		}
		block();
	}
}

void parser(FILE* file){
	//create malloc'd variables to send to other functions
	int *col = malloc(sizeof(int));
	int *row = malloc(sizeof(int));
	*col = 0;
	*row = 1;
	char c[2] = {'\0','\0'};		//character iterator
	Ttoken tk = scanner(file, c, row, col);
	program(tk, file, c, row, col)
}
