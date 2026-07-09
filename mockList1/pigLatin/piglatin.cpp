/*
 * Pig latin
 *              1. if word starts with "vowel" add "way" to it e.g. apple -> appleway
 *              2. Elseif  find the first vowel and (i) move all the letters before to the end and (ii) add "ay"
 *              3. else (no vowels) and 'ay'
 *              4. if y at the start
 *              4. if starts with 'digit' leave word as it is
 *              5. if start with a capital -> pig latin word starts with capital too
 * 
 *
 * vowels: 
 *      normal: a, e, i, o, u 
 *      special: y (if first or last letter)
 *                      -> "yeti" becomes "etiyay"
 *                      -> "my" becomes "myay"
 *                      -> "crying" becomes "yingcray"
 */

#include <iostream>
#include <cctype>
#include <fstream>
#include <cstring>
#include "piglatin.h"

using namespace std;



//QUESTION 1
/*  Function
 *
 *  Parameter:
 *              word: a constant character pointer which points to a read-only string containing a single English word
 *      
 *  Return: Returns the position of the first “vowel” in
the given word. If the word does not contain a vowel then the function should return -1.
 */
int findFirstVowel(const char* word) {

    int length = strlen(word);
    //char currentCharacter;

    // check if word provided is empty
    if (word[0] == '\0') {
        cout << "Sorry, no word provided. Thus, no vowel found" << endl;
        return -1;
    }

    // loop through the word
    for (int position = 0; position < length; position++) {

        //if a vowel is found return position
        if (isVowel(word[position], position, length))
            return position;
    }

    return -1;
}
/* Internal helper function: identifies whether a character is a vowel or not
 * 
 * Parameters:
 *              ch: is character type which represent character within the english word provided
 *              position: is the position the the string of character provided (i.e. the english word)
 *              int: is the size of the English word provided
 * 
 * Return: return true is the character is a vowel. otherwise false;
 */
bool isVowel(char ch, int position, int length) {

    if (ch == 'a' || ch == 'e' || ch == 'i' || ch == 'o' || ch == 'u')
        return true;
        
    if (ch == 'y')
        if (position != 0 && position != length - 1)
            return true;

    return false;
}

//Q2

void translateWord(const char* english, char* piglatin) {

    // checking empty case
    if (english[0] == '\0') {
        strcpy(piglatin,"");
        return;
    }

    // making sure piglatin word is empty at the start
    piglatin[0] = '\0';

     // 5. not altering word starting with digit
    if (isdigit(english[0]) || english[0] == '0') {
        strcpy(piglatin, english);
        return;
    }

    // check if the first letter is a capital letter
    bool startsWithCapital = isupper(english[0]);
     //convert first letter to lower case to see if it is a vowel
    char firstCaseLower = static_cast<char>(tolower(english[0]));

    int indexVowel = findFirstVowel(&firstCaseLower);

     // 3. add "ay" if no vowel found
    if (indexVowel == -1) {
        strcpy(piglatin, english);
        strcat(piglatin, "ay");
    }

    // 1. word starting with vowel adding "way" at the end
    else if (indexVowel == 0 && firstCaseLower != 'y') {
        strcpy(piglatin, english);
        strcat(piglatin, "way");
    }

    // 4. if y at position 0
    else if (firstCaseLower == 'y' ) {
        
        if (!startsWithCapital) {
            strcpy (piglatin, english + 1);
            strcat(piglatin, "ay");
        }
        else {
            strcpy (piglatin, english + 1);
            piglatin[0] = static_cast<char>(toupper(piglatin[0]));
            strcat(piglatin, "ay");
        }
    }
    else {
        char firstPart[200];
        char secondPart[200];

        strncpy(firstPart, english, indexVowel);
        firstPart[indexVowel] = '\0';

        strcpy(secondPart, &english[indexVowel]); //IMPORTANT '&'

        strcpy(piglatin, secondPart);
        strcat(piglatin, firstPart);

        int len = strlen(piglatin);
        if (isVowel(piglatin[len], len, len)) {
            strcat(piglatin, "way"); //probably not needed
        }
        else
            strcat(piglatin, "ay");
        }
            
        if(startsWithCapital) {

            piglatin[0] = static_cast<char>(toupper(piglatin[0]));

            for (int i = 1; i < strlen(piglatin); i++) {
                piglatin[i] = static_cast<char>(tolower(piglatin[i]));
            }
        }

            




    }

 

            


        


    



    


