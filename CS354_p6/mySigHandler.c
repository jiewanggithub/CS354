////////////////////////////////////////////////////////////////////////////////
// Main File:        (division.c,mySigHandler.c,sendsig.c)
// This File:        (mySigHandler.c)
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

#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <signal.h>
#include <string.h>
#include <time.h>

/*
 * mySigHandler.c
 * defining some singals, sending singlas, and handling Ctrl-c and the keyboard
 * interrupt signals
 */


// declare global var to avoid hard code
int SECONDS = 4;
// record the numnber of time being handled
int num_user_signals = 0;

/*
 * This is SIGALRM handler, which is using for print the current time by
 * a constant amount of time (seconds)
 */
void handler_SIGALRM(){
    time_t now;
    now = time(NULL);
    if(now != -1 && ctime(&now) != NULL){
        printf("PID: %i CURRENT TIME: %s", getpid(), ctime(&now));
    }
    else{
        printf("PID: %i, Error Time", getpid());
    }
    alarm(SECONDS);
}

/*
 * This is SIGUSR1 handler, which is using for count the number of time
 * being handled
 */
void handler_SIGUSR1() {
    printf("SIGUSR1 handled and counted!\n");
    num_user_signals++;
}

/*
 * This is SIGINT handler, which is using for exting the loop and prints the 
 * handled times
 */
void handler_SIGINT() {
    printf("\n");
    printf("SIGINT handled.\n");
    printf("SIGUSR1 was handled %i times. Exiting now.\n", num_user_signals);
    exit(0);
}

/*
 * This is the main that register these three handlers and infinite while loop
 */
int main(){

    printf("PID and time print every 4 seconds.\n");
    printf("Type Ctrl-C to end the program.\n");
    alarm(SECONDS);

    // Register SIGALRM HANDLER
    struct sigaction s1;
    memset (&s1, 0, sizeof(s1));
    s1.sa_handler = handler_SIGALRM;

    if(sigaction(SIGALRM, &s1, NULL) != 0){
        printf("Error binding SIGALRM HANDLER\n");
        exit(1);
    }

    // Register SIGUSR1 HANDLER
    struct sigaction s2;
    memset (&s2, 0, sizeof(s2));
    s2.sa_handler = handler_SIGUSR1;

    if(sigaction(SIGUSR1, &s2, NULL) != 0){
        printf("Error binding SIGUSR1 HANDLER\n");
        exit(1);
    }
    
    // Register SIGINT HANDLER
    struct sigaction s3;
    memset(&s3, 0, sizeof(s3));
    s3.sa_handler = handler_SIGINT;

    if(sigaction(SIGINT, &s3, NULL) != 0) {
        printf("Failed to binding SIGINT HANDLER.\n");
        exit(1);
    }

    // infinite while loop
    while(1){
        
    }
    return 0; // return
}
