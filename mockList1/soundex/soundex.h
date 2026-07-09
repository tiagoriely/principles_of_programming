#ifndef SOUNDEX_H
#define SOUNDEX_H

void encode(const char* surname, char* soundex);
char convertToDigit (char character);

bool compare (const char* soundex1, const char* soundex2);

int count(const char* surname, const char* sentence);

#endif