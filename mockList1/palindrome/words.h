#ifndef WORDS_H
#define WORDS_H

void reverse(const char* str1, char* str2);
int compare(const char* one, const char* two);
int palindrome(const char* sentence);
int anagram(const char* str1, const char* str2);

void convertToUpper (char* sentence);

void selectionSort(char* sentence);
int smallestLetter(char* sentence, int position);
void swap(char& first, char& second);

#endif 