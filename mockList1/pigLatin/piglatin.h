#ifndef PIGLATIN_H
#define PIGLATIN_H

int findFirstVowel(const char* word);
bool isVowel(char ch, int position, int length);
void translateWord(const char* english, char* piglatin);

#endif