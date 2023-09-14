///////////////////////////////////////////////////////////////////////////////
// Copyright 2020 Jim Skrentny
// Posting or sharing this file is prohibited, including any changes/additions.
// Used by permission, CS 354 Spring 2022, Deb Deppeler
////////////////////////////////////////////////////////////////////////////////
   
// add your own File Header information here (as provided in p2A or Commenting guide
////////////////////////////////////////////////////////////////////////////////
// Main File:        p2B: My Magic Square
// This File:        p2B: My Magic Square
// Other Files:      NO
// Semester:         CS 354 Spring 2023
// Instructor:       Debra Deppeler
//
// Author:           Jie Wang
// Email:            jwang2585@wisc.edu
// CS Login:         jiew
// GG#:              6
//                   (See https://canvas.wisc.edu/groups for your GG number)
//
/////////////////////////// OTHER SOURCES OF HELP //////////////////////////////
//                   Fully acknowledge and credit all sources of help,
//                   including family, friencs, classmates, tutors,
//                   Peer Mentors, TAs, and Instructor.
//
// Persons:          Identify persons by name, relationship to you, and email.
//                   Describe in detail the the ideas and help they provided.
//
// Online sources:   Avoid web searches to solve your problems, but if you do
//                   search, be sure to include Web URLs and description of
//                   of any information you find.
////////////////////////////////////////////////////////////////////////////////
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure that represents a magic square
typedef struct {
    int size;           // dimension of the square
    int **magic_square; // pointer to heap allocated magic square
} MagicSquare;

/* 
 * This is method is using for prompts the user for the magic square's size,
 * reads it, checks if it's an odd number >= 3 (if not display the required
 * error message and exit), and returns the valid number.
 */
int getSize() {
    printf("Enter magic square's size (odd integer >=3)\n");
    int size;           // declare a size variable to record the size user typed in 
    scanf("%i",&size);  // save it into the size

    if(size < 3){
        printf("Magic square size must be >= 3.\n");
        exit(1);
    }

    if(size % 2 == 0){
        printf("Magic square size must be odd.");
        exit(1);
    }
    // return size
    return size;   
} 
   
/* 
 * This method makes a magic square of size n using the 
 * Siamese magic square algorithm or alternate from assignment 
 * or another valid alorithm that produces a magic square.
 *
 * n is the number of rows and columns
 *
 * returns a pointer to the completed MagicSquare struct.
 */
MagicSquare *generateMagicSquare(int n) {
    int** magicSquare = calloc(n,sizeof(int*)*n); 
    if(magicSquare == NULL){
        printf("Memory Allocation Unsuccessful!\n");
        exit(1);
    }  
    // declare a ptr to ptr to int for the magicSquare and dynamically
    // allocate the memory and initalize the value to 1 by using calloc

    for (int i = 0; i < n; i++){
        *(magicSquare + i) = calloc(n,sizeof(int));
        if(*(magicSquare + i) == NULL){
        printf("Memory Allocation Unsuccessful!\n");
        exit(1);
        } 
    }   
    MagicSquare *ms;        // declare a variable ms
    ms = malloc(sizeof(MagicSquare));
    if(ms == NULL){
        printf("Memory Allocation Unsuccessful!\n");
        exit(1);
    } 

    // assign value to mss members
    ms->magic_square = magicSquare;
    ms->size = n;
    
    // Initialize position for 1
    int i = n / 2;          
    int j = n - 1;

    // One by one put all values in magic square
    for (int num = 1; num <= n * n;) {
        if (i == n && j == n) {
            j = n - 2;
            i = n - 1;
        }
        else {
            if (i == n){
                i = 0;
            }

            if (j == n){
                j = 0;
            }  
        }
        if (*(*(magicSquare+i)+j)){ // 2nd condition
            j = j - 2;
            i = i - 1;
            continue;
        }
        else{
            *(*(magicSquare+i)+j) = num++;  // set number
            j++;
            i++;    // 1st condition
        }    
    }

    // Print magic square
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++){
            if(j != n-1){
                printf("%d,", *(*(magicSquare+i)+j));
            }
            else{
                printf("%d", *(*(magicSquare+i)+j));    
            }
        }   
            printf("\n");
    }
    return ms;    
} 

/*   
 * This function opens a new file (or overwrites the existing file)
 * and writes the square in the specified format.
 *
 * magic_square the magic square to write to a file
 * filename the name of the output file
 */
void fileOutputMagicSquare(MagicSquare *magic_square, char *filename) {
    // declar a ptr to FILE, we need to overwrite or create a file
    FILE* fw = fopen(filename,"w");
    if(fw == NULL){
        if(fclose(fw) != 0){
			printf("Error while closing this file\n");
			printf("fclose\n");
			exit(1);
		}
        printf("Can't open file for reading.\n");
		exit(1);
    }
    // write the firstline in the file
    fprintf(fw,"%d\n",magic_square->size); 

    // continue write in the file
    for (int i = 0; i < magic_square->size; i++){
        for (int j = 0; j < magic_square->size; j++){
            if(j == (magic_square->size - 1)){
                fprintf(fw,"%d\n",*(*(magic_square->magic_square + i) + j));
            }
            else{
                fprintf(fw,"%d,",*(*(magic_square->magic_square + i) + j)); 
            } 
        }
    }

    // close file
    if(fclose(fw) != 0){
        printf("Error while closing this file\n");
        printf("fclose\n");
        exit(1);
    }
}


/* 
 * This function generates a magic square of the user specified size and
 * outputs the square to the output filename.
 * 
 * Add description of required CLAs here
 */
int main(int argc, char **argv) {
    // Check input arguments to get output filename
    if(argc != 2){
        printf("Usage: ./myMagicSqaure <inputfilename>\n");
        exit(1);
    }
    // Get magic square's size from user
    int size = getSize();

    // declare a ptr to MagicSquare, then we can free the me allocation 
    MagicSquare* mc = generateMagicSquare(size);

    // output file to specific file
    fileOutputMagicSquare(mc,*(argv + 1));

    // free memory allocation
    for (int i = 0; i < size; i++){
        free(*(mc->magic_square + i));
        *(mc->magic_square + i) = NULL;
    }
    // contunue to free malloc 
    free(mc->magic_square);
    mc->magic_square = NULL;
    free(mc);
    mc = NULL;
    return 0;
} 

// S23

