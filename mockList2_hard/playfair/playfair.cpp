#include <iostream>
#include <cctype>
#include <cstring>
#include "playfair.h"

using namespace std;



//Q1 Write a function prepare(input,output) which produces an output string suitable for Playfair encoding from some input string
// by:
//  1. copying the alphanumerical (i.e. letters and digits) characters
//          (but not any space or punctuation characters) from the input
//          string to the output string
//  2. making the letters in the output string all uppercase
//  3. adding an ’X’ to the output string if it contains an odd number
//          of characters

// char prepared[100];
// prepare("Come to the Queen’s Tower at 7 o’clock!",prepared);

// should result in the string prepared having the value
//      COMETOTHEQUEENSTOWERAT7OCLOCKX


void prepare(const char* input, char* output) {
    
    int j = 0;  // separate index for output
    
    // Copy alphanumeric chars and convert to uppercase
    for (int i = 0; input[i] != '\0'; i++) {
        if (isalnum(input[i])) {
            output[j] = static_cast<char>(toupper(input[i]));
            j++;
        }
    }
    
    output[j] = '\0';  // Properly terminate the string
    
    // Check if length is odd and add 'X' if needed
    if (strlen(output) % 2 != 0) {
        strcat(output, "X");
    }
}



// Q2 

// Write a function grid(codeword, square) which produces the 6x6
// Playfair square (encoding grid) corresponding to a given code
// word. The first parameter to the function (i.e. codeword) is an
// input string containing a code word (e.g. IMPERIAL). You may assume that the code word consists of upper case letters and digits
// only. The second parameter (i.e. square) is an output parameter which takes the form of a two-dimensional array of characters
// representing the encoding grid.
// For example, the code:
// char playfair[6][6];
// grid("IMPERIAL",playfair);


// hint:  Question 2 you might find it useful to define an auxiliary function bool occurs before(const
// char str[], char letter, int pos) which returns true if the
// character letter occurs in a string str before some position pos
void grid(const char* codeword, char square[6][6]) {

    int row(0), column(0);
    
    // adding codeword
    for (int i = 0; codeword[i] != '\0'; i++) {

        char ch = codeword[i];

        if(!occurs_before((const char*)square, ch, row * 6 + column)) {

            square[row][column] = ch;
            column++;

            if (column == 6) {
                column = 0;
                row++;
            }
        }
    }

    //adding remaining alphabetical letters
    for (char ch = 'A'; ch < 'Z' + 1; ch++) {

            if (!occurs_before((const char*)square, ch, row * 6 + column)) {

                square[row][column] = ch;
                column++;

                if (column == 6) {
                    column = 0;
                    row++;
                }
            }
    }

    for (char ch = '0'; ch < '9' + 1 ; ch++ ) {

       if(!occurs_before((const char*)square, ch, row * 6 + column)) {

            square[row][column] = ch;
            column++;

            if (column == 6) {
                column = 0;
                row++;
            }
       }
    }        
}





bool occurs_before(const char str[], char letter, int pos) {

    for (int i = 0; i < pos; i++) {

        if (str[i] == letter)
            return true;
    }
   

    return false;
}


//Q3
void bigram(char square[6][6], const char inchar1, const char inchar2, char &outchar1, char &outchar2){

    int row1 = find_row(square, inchar1);
    int col1 = find_col(square, inchar1);

    int row2 = find_row(square, inchar2);
    int col2 = find_col(square, inchar2);
    
    outchar1 = square[row1][col2];
    outchar2 = square[row2][col1];
    
}

int find_row(const char square[6][6],char ch) {

    for (int row = 0; row < 6; row++) {
        for (int column = 0; column < 6; column++) {

            if (square[row][column] == ch)
                return row;
        }

    }
     return -1;
}

int find_col(const char square[6][6], char ch) {

    for (int row = 0; row < 6; row++) {
        for (int column = 0; column < 6; column++) {

            if (square[row][column] == ch)
                return column;
        }

    }
     return -1;
}


void encode(char square[6][6], const char* prepared, char* encoded) {
    
    char outchar1;
    char outchar2;

    char tempEncoded[100];

    //base case: if empty
    if (*prepared == '\0') {
       return;
    }

    else { 
        strncpy(tempEncoded, prepared, 2);
        tempEncoded[strlen(tempEncoded) + 1] = '\0';

        bigram(square, tempEncoded[0], tempEncoded[1], outchar1 , outchar2);

        tempEncoded[0] = outchar1;
        tempEncoded[1] = outchar2;

        strcat(encoded, tempEncoded);

        return encode(square, prepared + 2, encoded);
    }
    

    if (encoded[strlen(encoded)] % 2 != 0 )
        strcat(encoded, "X");
}

