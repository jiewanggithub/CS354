///////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
// Main File:        (cache1D.c, cache2Dclash.c, cache2Dcols.c, cache2Drows.c)
// This File:        (cache1D.c)
// Other Files:      (cache2Dclash.c, cache2Dcols.c, cache2Drows.c)
// Semester:         CS 354 Lecture 002 Spring 2023
// Instructor:       Deppeler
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
#define GLOBAL_R 100000
int arr[GLOBAL_R];

int main()
{
    /* code */
    for (int i = 0; i < GLOBAL_R; i++){
        arr[i] = i;
    }
    return 0;
}
