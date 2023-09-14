///////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
// Main File:        (cache1D.c, cache2Dclash.c, cache2Dcols.c, cache2Drows.c)
// This File:        (cache2Dclash.c)
// Other Files:      (cache1D.c, cache2Dcols.c, cache2Drows.c)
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
#define GLOBAL_R 128
#define GLOBAL_C 8

int arr2D[GLOBAL_R][GLOBAL_C];
int main()
{
    for (int iteration = 0; iteration < 100; iteration++){
        for (int row = 0; row < GLOBAL_R; row+= 64){
            for (int col = 0; col < GLOBAL_C; col++){
                arr2D[row][col] = iteration + row + col;
            }
        }
    }
    return 0;
}