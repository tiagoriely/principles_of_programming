#include <iostream>
#include <cctype>
#include <cstring>
#include "soundex.h"

using namespace std;

/*  Write a function encode(surname, soundex) which produces the Soundex encoding
    corresponding to a given surname. The first parameter to the function (i.e. surname) is
    an input string containing the surname that should be encoded. The second parameter
    (i.e. soundex) is an output string into which the Soundex encoding for the string should
    be placed.
 */
void encode(const char* surname, char* soundex) {

    //handling empty surname
    if (surname[0] == '\0') {
        strcpy (soundex, "0000");
        return;
    }
    
    // stetting first letter to uppercase
    soundex[0] = toupper(surname[0]);

    // soundex[1] = '\0';
    // soundex[2] = '\0';
    // soundex[3] = '\0';
    // soundex[4] = '\0';  // null terminator



    char prevDigit = convertToDigit(static_cast<char>(tolower(surname[0])));

    int soundexIndex = 0;
    for (int i = 1; surname[i] != '\0' && soundexIndex < 3; i++) {

        char lowerCase = static_cast<char>(tolower(surname[i]));
        char currentDigit = convertToDigit(lowerCase);

        //ignore following letter (do nothing)
        if ((lowerCase == 'a')|| (lowerCase == 'e') || 
            (lowerCase == 'h') || (lowerCase == 'i') || 
            (lowerCase == 'o') || (lowerCase == 'u') || 
            (lowerCase == 'w') || (lowerCase == 'y')) {

                prevDigit = '\0';
                continue;
            }

        //if previous digit is the same as current digit skip
        if (currentDigit == prevDigit) {
            continue;
        }

        //if you reach here, you have a valid digit for soundex
        // thus adding it to soundex
        soundex[soundexIndex+ 1] = currentDigit;
        soundexIndex++;

        //Update previous digit
        prevDigit = currentDigit;
    }

    // if soundex code has less than 3 digits
    while (soundexIndex < 3) {
        soundex[soundexIndex + 1] = '0';
        soundexIndex++;
    }

    // Finally ensure it's null-terminated
    soundex[4] = '\0';

}

char convertToDigit (char character) {

    switch (character) {
        // case 'B': 
        // case 'F':
        // case 'P':
        // case 'V':
        //     character = '1';
        //     break;
        // case 'C':
        // case 'G':
        // case 'J':
        // case 'K':
        // case 'Q':
        // case 'S':
        // case 'X':
        // case 'Z':
        //     character = '2';
        //     break;
        // case 'D':
        // case 'T':
        //     character = '3';
        //     break;
        // case 'L':
        //     character = '4';
        //     break;
        // case 'M':
        // case 'N':
        //     character = '5';
        //     break;
        // case 'R':
        //     character = '6';
        //     break;
        // default:
        //     break;

        //lower cases
        case 'b': 
        case 'f':
        case 'p':
        case 'v':
            character = '1';
            break;
        case 'c':
        case 'g':
        case 'j':
        case 'k':
        case 'q':
        case 's':
        case 'x':
        case 'z':
            character = '2';
            break;
        case 'd':
        case 't':
            character = '3';
            break;
        case 'l':
            character = '4';
            break;
        case 'm':
        case 'n':
            character = '5';
            break;
        case 'r':
            character = '6';
            break;
        default:
            break;


    } 

    return character;
}