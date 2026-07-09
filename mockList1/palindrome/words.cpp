#include <iostream>
#include <cstring>
#include "words.h"

using namespace std;

/* 
 * 1/ Check if string empty and if it is print nothing
 * 2/ If string1 not empty
 *     - read all characters of str1
 *     - set the last character of str1 to be str2 first character
 *     - decrement str1 and increment str2 to assign str2 values
 * 
 */
void reverse(const char* str1, char* str2) {

    if (*str1 == '\0') {
        return;
    }

   int len = strlen(str1);

    for (int index = 0; index < len; index++) {

        str2[index] = str1[len - 1 - index]; //super important to avoid the sentinel
    }

    str2[len] = '\0';
}

/*
 *  check if not empty check if
 *  skip any non alphabetic letter 
 *  check if the strings are not the same
 *  base case: check if strings a both empty (return true)
 */
int compare(const char* one, const char* two) {

    while (ispunct(*one) || *one == ' ') 
        one++;

    //go to next character if element in string two is not a letter
    while (ispunct(*two)|| *two == ' ') 
        two++;

    // if the letters or not the same (regarless or their cases)
    if (toupper(*one) != toupper(*two)) 
        return 0;

    // if the words are empty or reaching the end of the words and all letters are the same
    if (*one == '\0' && *two == '\0') 
        
        return 1;

    if (toupper(*one) == toupper(*two))
        return compare(one + 1, two + 1);

    return 0;  
}


int palindrome(const char* sentence) {

    //if empty case
    if (*sentence == '\0' || *(sentence + 1) == '\0')
        return 1;
    
    int len = strlen(sentence);
    char reverseString[len];

    reverse(sentence, reverseString);

    if (compare(sentence, reverseString))
        return 1;
    
    return 0;
}


// 1. rearrange one of the strings to check if all the letters are the same in the strings and then use compare
// 2. or count occurences of alphabetical characters in both strings if they have the same occurence (not case sensitive)
// 3. go through string 1 see how many times a letter appears and check if in string 2 it appear the same number of time (not case sentive) 



int anagram(const char* str1, const char* str2) {

    char sentence1[strlen(str1)];
    char sentence2[strlen(str2)];

    strcpy(sentence1, str1);
    strcpy(sentence2, str2);


    convertToUpper(sentence1);
    convertToUpper(sentence2);

    selectionSort(sentence1);
    selectionSort(sentence2);

    //cout << "++++++++ " << sentence1 << " ++++ " << endl;
    //cout << "****** " << sentence2 << " ***** " << endl;
    if (compare(sentence1, sentence2))
        return 1;

    return 0;
}

void convertToUpper (char* sentence) {

    while (*sentence != '\0') {
        *sentence = toupper(*sentence);
        sentence++;
    }
}

void selectionSort(char* sentence) {
    int len = strlen(sentence);
    for (int count = 0; count < len - 1; count++ )
        swap(sentence[count], sentence[smallestLetter(sentence, count)]);

}
int smallestLetter(char* sentence, int position) {
    int minIndex = position;
    int len = strlen(sentence);

    for (int count = position + 1; count < len; count++)
        if (sentence[count] < sentence[minIndex])
            minIndex = count;
    return minIndex;
}
void swap(char& first, char& second) {
    char temp = first;
    first = second;
    second = temp;
}
