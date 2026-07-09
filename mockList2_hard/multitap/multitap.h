#ifndef MULTITAP_H
#define MULTITAP_H

int encode_character(const char ch, char* multitap);
void convertToMultitap(const char ch, char* multitap);

void encode (const char* plaintext, char* multitap);

void decode(std::istream &input, std::ostream &output);
char decode_sequence(const char* seq, int length);

#endif