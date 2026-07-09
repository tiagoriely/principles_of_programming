#include <iostream>
#include <fstream>
#include <cstring>
#include <cctype>

using namespace std;

#include "braille.h"

/* t = '.OOOO.'
 * 
 * case 1: if (letter is a lower case)
 *      - convert letter to braille
 * case 2: else if (letter is an upper case)
 *      - add capital sign ".....O"
 *      - convert letter to braille
 * 
 * case 3: else if (character is a digit)
 *      - add number sign "..OOOO"
 *      - convert to braille (a -> i) with 'O' = j in braille
 * case 4: else if (character is a punction)
 *      - convert to punction braille
 * 
 * 
 *
 * 

    Return: returns an integer equal to the length/size of the string
 */
int encode_character(const char ch, char* braille) {
    
    char tempBraille[512];
    tempBraille[0] = '\0';

    //ensure braille starts empty
    braille[0] = '\0';

    if (islower(ch)) {
        //add capital sign ".....O" to braille first elements
        //cout << "Lowercase: ";
        convertToBraille(ch, braille);
    }

    else if (isupper(ch)) {
        //cout << "Uppercase:  ";
        
        //add capital sign ".....O" to braille first elements
        strcpy(tempBraille, ".....O");

        char lower = tolower(ch);
        convertToBraille(lower, braille);
        concatBraille(ch, tempBraille, braille);
    }

    else if (isdigit(ch)) {
        //cout << "Digit:  "; 

        //add number sign "..OOOO"
        strcpy(tempBraille, "..OOOO"); 
        convertToBraille(ch, braille);
        concatBraille(ch, tempBraille, braille);
    } 

    else if (ispunct(ch)) {
        //cout << "Punctuation:  "; 
        convertToBraille(ch, braille); 
    } 

    else {
        strcpy(braille, "......");
    } 

    return strlen(braille);
}

/* internal helper function to concat a braille. Used for upper cases and digits */
void concatBraille (const char ch, char* tempBraille, char* braille) {

    strcat(tempBraille, braille);
    strcpy(braille, tempBraille);
}

/* internal helper function to convert character to braille */
void convertToBraille (char ch, char braille[]) {

    switch (ch) {

        case 'a':
        case '1':
            strcpy(braille, "O.....");
            break;
        case 'b':
        case '2':
            strcpy(braille, "OO....");
            break;
        case 'c':
        case '3':
            strcpy(braille, "O..O..");
            break;
        case 'd':
        case '4':
            strcpy(braille, "O..OO.");
            break;
        case 'e':
        case '5':
            strcpy(braille, "O...O.");
            break;
        case 'f':
        case '6':
            strcpy(braille, "OO.O..");
            break;
        case 'g':
        case '7':
            strcpy(braille, "OO.OO.");
            break;
        case 'h':
        case '8':
            strcpy(braille, "OO..O."); 
            break;
        case 'i':
        case '9':
            strcpy(braille, ".O.O..");
            break;

        case 'j':
        case 'O':
            strcpy(braille, ".O.OO.");
            break;
        case 'k':
            strcpy(braille, "O.O...");
            break;
        case 'l':
            strcpy(braille, "OOO...");
            break;
        case 'm':
            strcpy(braille, "O.OO..");
            break;
        case 'n':
            strcpy(braille, "O.OOO.");
            break;
        case 'o':
            strcpy(braille, "O.O.O.");
            break;
        case 'p':
            strcpy(braille, "OOOO..");
            break;
        case 'q':
            strcpy(braille, "OOOOO.");
            break;
        case 'r':
            strcpy(braille, "OOO.O.");
            break;
        case 's':
            strcpy(braille, ".OOO..");
            break;
        case 't':
            strcpy(braille, ".OOOO.");
            break;
        case 'u':
            strcpy(braille, "O.O..O");
            break;
        case 'v':
            strcpy(braille, "OOO..O");
            break;
        case 'w':
            strcpy(braille, ".O.OOO");
            break;
        case 'x':
            strcpy(braille, "O.OO.O");
            break;
        case 'y':
            strcpy(braille, "O.OOOO");
            break;
        case 'z':
            strcpy(braille, "O.O.OO");
            break;
        case '.': 
            strcpy(braille, ".O..OO");
            break;
        case ',': 
            strcpy(braille, ".O....");
            break;
        case ';': 
            strcpy(braille, ".OO...");
            break;
        case '-': 
            strcpy(braille, "..O..O");
            break;
        case '!': 
            strcpy(braille, ".OO.O.");
            break;
        case '?': 
            strcpy(braille, ".OO..O");
            break;
         case '(': 
         case ')':
            strcpy(braille, ".OO.OO");
            break;
        default:
            break;
    }
}

// Q2
void encode(const char* plaintext, char* braille){

    char newBraille[512];
    newBraille[0] = '\0';

    //base case
    if (*plaintext == '\0' )
        return;

    if (*plaintext != '\0') {

        encode_character(*plaintext, newBraille);
        strcat(braille, newBraille);
        encode(plaintext+1, braille);
    }


}

//Q3 by chat gpt
void print_braille(const char* plaintext, ostream &output) {
    // Encode entire plaintext into one Braille string
    char fullBraille[2048];
    fullBraille[0] = '\0';
    encode(plaintext, fullBraille);

    // We'll collect Braille rows in these strings
    string line1, line2, line3;
    int index = 0, n = strlen(plaintext);

    // Build three rows of Braille dots
    for (int i = 0; i < n; i++) {
        char singleCell[32];
        singleCell[0] = '\0';
        int cellLen = encode_character(plaintext[i], singleCell); // 6 or 12
        int numBlocks = cellLen / 6; // e.g. 1 or 2

        for (int b = 0; b < numBlocks; b++) {
            char chunk[7];
            for (int j = 0; j < 6; j++)
                chunk[j] = fullBraille[index + 6*b + j];
            chunk[6] = '\0';

            // chunk[0..1] -> top, [2..3] -> mid, [4..5] -> bottom
            line1 += chunk[0]; line1 += chunk[1]; line1 += " ";
            line2 += chunk[2]; line2 += chunk[3]; line2 += " ";
            line3 += chunk[4]; line3 += chunk[5]; line3 += " ";
        }
        index += cellLen;
    }

    // Print Braille rows
    output << line1 << endl;
    output << line2 << endl;
    output << line3 << endl;

    // Print plaintext characters underneath
    index = 0;
    for (int i = 0; i < n; i++) {
        char singleCell[32];
        singleCell[0] = '\0';
        int cellLen = encode_character(plaintext[i], singleCell);
        int numBlocks = cellLen / 6;

        output << plaintext[i];
        for (int s = 1; s < 3 * numBlocks; s++)
            output << ' ';
        index += cellLen;
    }
    output << endl;
}
