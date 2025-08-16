PROGRAMMER: Gregory Shelton
INSTRUCTOR: Mark Hauschild
PROJECT: Program Translation Project 0
PURPOSE: Create a Trinary Tree that intakes a file (redirected or direct) or 
keyboard input until EOF and then proceeds to output three files 
ordering the tree by pre, in, and post orders. 
these files will be what the user named them.
HELP:	 Command is -h, or putting in more information than is necessary.
USAGE:	 Simple make command. Type make to create the file, then type 
	 ./P0 to run. make clean removes all files created by make as
	 well as those made by output. make cleanprogram removes all files used
	 created by make. make cleanoutput removes output files.
	 No other commands for this  particular project. 
	 Other ".txt" files are test files. 
FILES:	 test.txt is a single sentence, 
	 text.txt is gibberish under the maximum letter count. 
	 long.txt tests apostrophe usage and extra long word handling.
	(letter limit in place based on third longest word in the world)
	 README.txt is this file.
	 node.h is the struct definition for node.
	 tree.h is all functions that have to directly do with the binary tree.
	 main.c is the main program calling tree.h, plus file and arg handling.
