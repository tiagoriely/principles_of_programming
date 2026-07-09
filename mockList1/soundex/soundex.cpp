#include <iostream>
#include <cctype>
#include "soundex.h"

using namespace std;

/*Function: Changes Family name to a Soundex code which is composed of 4 characters (e.g. B245)
 * the first letter represent the first letter of the family names
 * the following three 3 digits are representing the rest of the family name letters 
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

/* Function: this boolean function checks wether two soundex are exatly the same or not.
 *   soundex1: is a constant pointer to a string of character which represent the first soundex
 *   soundex2: is a constant pointer to a string of character which represent the second soundex
 * 
 * Return: the function return 1 (i.e. True) if both soundex are the same. Otherwise returns 0 (i.e. False)
 */
 bool compare (const char* soundex1, const char* soundex2) {

        //if (!strcmp(soundex1, soundex2))
            //return true;

        if (*soundex1 != *soundex2)
            return false;

        if (*soundex1 == '\0')
            return true;

        if (*soundex1 == *soundex2)
            return (compare (soundex1 + 1, soundex2 + 1));

        return false;
    }

/*
 * Write a function count(surname, sentence) which returns the number of words in a
    given sentence that have the same Soundex encoding as the given surname.
    For example, the function call count("Leeson", "Linnings, Leasonne, Lesson and Lemon.")
    should return the value 2.
 */
int count(const char* surname, const char* sentence) {
    char surnameSoundex[5];
    encode(surname, surnameSoundex);
    
    int matchCount = 0;
    const char* ptr = sentence;
    
    while (*ptr != '\0') {
        // Skip non-alphanumeric characters
        while (*ptr != '\0' && !isalnum(static_cast<unsigned char>(*ptr))) {
            ptr++;
        }
        
        if (*ptr == '\0') break;
        
        // Extract word
        char word[256];
        int i = 0;
        while (*ptr != '\0' && isalnum(static_cast<unsigned char>(*ptr))) {
            word[i++] = *ptr;
            ptr++;
        }
        word[i] = '\0';
        
        // Get soundex for current word
        char wordSoundex[5];
        encode(word, wordSoundex);
        
        // Compare soundex codes
        if (compare(surnameSoundex, wordSoundex)) {
            matchCount++;
        }
    }
    
    return matchCount;
}