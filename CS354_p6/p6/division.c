////////////////////////////////////////////////////////////////////////////////
// Main File:        (division.c,mySigHandler.c,sendsig.c)
// This File:        (divison.c)
// Other Files:      (N/A)
// Semester:         CS 354 Lecture 002 Spring 2023
// Instructor:       deppeler
// 
// Author:           (Jie Wang)
// Email:            (jwang2585@wisc.edu)
// CS Login:         (jiew)
//
/////////////////////////// OTHER SOURCES OF HELP //////////////////////////////
//                   fully acknowledge and credit all sources of help,
//                   other than Instructors and TAs.
//
// Persons:          Identify persons by name, relationship to you, and email.
//                   Describe in detail the the ideas and help they provided.
//
// Online sources:   avoid web searches to solve your problems, but if you do
//                   search, be sure to include Web URLs and description of 
//                   of any information you find.
//////////////////////////// 80 columns wide ///////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//
// Copyright 2013,2019-2020
// Posting or sharing this file is prohibited, including any changes/additions.
// Used by permission for Spring 2023
//
////////////////////////////////////////////////////////////////////////////////

#include <signal.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/* division.c
 * we will add an exception handler that handles divide by 0 exceptions, prompt
 * for read in one integer value, prompt for and read in a second interger value,
 * then calculate the quotient and remainder of doing the integer divisioon opeartion
 * : int1 /int2, priting the results as shwon in the examples in the assignment descrption
 * and keep the total count of how many divison operations were successfully completed
 */

// gloabl var to record the number of success
int success = 0;

/* 
 * This is a SIGFPE handler when divide by zero is found
 */
void handler_SIGFPE() {
    printf("Error: a division by 0 operation was attempted.\n");
    printf("Total number of operations completed successfully: %i\n", success);
    printf("The program will be terminated.\n");
    exit(0);
}

/*
 * This is a SIGINT handler when user type ctrl c in the keyboard, then print
 * out the total number of completed successfully
 */
void handler_SIGINT() {
    printf("\n");
    printf("Total number of operations completed successfully: %i\n", success);
    printf("The program will be terminated.\n");
    exit(0);
}

/*
 * This is the main method to set up and register the handlers, and the 
 * inifinite while loop
 */
int main(){
	
	// Register signal handler for SIGINT
	struct sigaction si;
	memset(&si, 0, sizeof(si));
	si.sa_handler = handler_SIGINT;
	if (sigaction(SIGINT, &si, NULL) != 0){
        printf("Error binding SIGINT handler.\n");
	    exit(1);
    }
     

	// Register signal handler for SIGFPE
	struct sigaction gfpe;
	memset(&gfpe, 0, sizeof(gfpe));
	gfpe.sa_handler = handler_SIGFPE;
	if (sigaction(SIGFPE, &gfpe, NULL) != 0){
        printf("Error binding SIGFPE handler.\n");
        exit(1);
    }

	// infinite loop to repeatedly get user input
	while(1){
		// declares integers for division
		int first, second;	
        char buffer [100];

		// prompts and asks the users for first int
		printf("Enter first integer: ");
		if (fgets(buffer, 100, stdin) == NULL){
			printf("Fail to read from user input\n");
			exit(1);
		}
		first = atoi(buffer);
	
		// prompts and asks the users for second int
		printf("Enter second integer: ");
		if (fgets(buffer, 100, stdin) == NULL){
			printf("Fail to read from user input\n");
			exit(1);
		}
		second = atoi(buffer);		


		// calcualte divsion and remainder of first and second
		int result = first / second;
		int remainder = first % second;
		
		//prints out info of current division and increments successes
		printf("%i / %i is %i with a remainder of %i\n", first, second, result, remainder);
		success++;
	}
	
	return(0);
}

