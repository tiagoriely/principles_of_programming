#ifndef BRAILLE_H
#define BRAILLE_H

int encode_character(const char ch, char braille[]);
void convertToBraille (char ch, char* braille);
void concatBraille (const char ch, char* tempBraille, char* braille);

void encode(const char* plaintext, char* braille);
void print_braille(const char* plaintext, std::ostream &output);


#endif