////////////////////////////////////////////////////////////////////////////////
// Main File:        (division.c,mySigHandler.c,sendsig.c)
// This File:        (sendsig.c)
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


#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <ctype.h>
#include <string.h>
#include <time.h>

/*
 * sendsig.c
 * This is file is using for deteterm which signal handler will be used by
 * the user input
 */

/*
 * This is the main function that checking the input validness and,
 * determine which signal handler will be used 
 */
int main(int argc, char* argv[]) {
    // checking input is valid 
    if(argc != 3) {
	    printf("Usage: sendsig <signal type> <pid>\n");
	    exit(0);
    }

    // vars to save the argc input
    char *signal = argv[1];
    char signal_t = signal[1];

    // checking the first input is valid
    if(signal_t != 'u' && signal_t != 'i'){
        printf("Usage: sendsig <signal type> <pid>\n");
    }

    char* pid = argv[2];
    char curr_pid;
    int checkNum = 1;
    int i = 0;

    // checking second input contains all digit
    do{
        curr_pid = pid[i];
        if(!isdigit(curr_pid)){
            checkNum = 0;
        }
     
    } while (pid[++i] != '\0');

    // if not exit
    if(!checkNum){
        printf("exit");
        printf("Usage: sendsig <signal type> <pid>\n");
        exit(0);
    }

    // if the signal is -u
    if(signal_t == 'u'){
        if(kill(atoi(argv[2]),SIGUSR1) != 0){
            printf("SIGUSR1 unable to send\n");
            exit(1);
        }
    }
    // if the signal is -i
    else if(signal_t == 'i'){
        if(kill(atoi(argv[2]),SIGINT) != 0){
            printf("SIGINT unable to send\n");
            exit(1);
        }
    }
    // default print statement
    else
	printf("Usage: sendsig <signal type> <pid>\n");


    return 0;
}
