#include <iostream>
#include <cctype>
#include <fstream>
#include "piglatin.h"

using namespace std;

int main() {

  /* QUESTION 1 */

  cout << "====================== Question 1 ======================" << endl;

  int vowel;

  //test 1
  vowel = findFirstVowel("jtlc");
  cout << "The first vowel in 'jtlc' occurs at position " << vowel << endl;

  //test 2
  vowel = findFirstVowel("300");
  cout << "The first vowel in '300' occurs at position " << vowel << endl;

  //test 3
  vowel = findFirstVowel("");
  cout << "The first vowel in ' ' occurs at position " << vowel << endl;

  vowel = findFirstVowel("Alien");
  cout << "The first vowel in 'Alien' occurs at position " << vowel << endl;
  //end of tests

  vowel = findFirstVowel("Passionfruit");
  cout << "The first vowel in 'Passionfruit' occurs at position " << vowel << endl;

  vowel = findFirstVowel("prune");
  cout << "The first vowel in 'prune' occurs at position " << vowel << endl;

  vowel = findFirstVowel("my");
  cout << "The first vowel in 'my' occurs at position " << vowel << endl;

  vowel = findFirstVowel("chrysanthemum");
  cout << "The first vowel in 'chrysanthemum' occurs at position " << vowel << endl;
  cout << endl;

  /* QUESTION 2 */

  cout << "====================== Question 2 ======================" << endl;

  char translated[100];

  //test 1 - digits
  translateWord("300", translated);
  cout << "In Pig Latin '300' is '" << translated << "'." << endl;

  //test 2 - no vowels
  translateWord("tlcd", translated);
  cout << "In Pig Latin 'tlcd' is '" << translated << "'." << endl;

  //test 3 - 'y' last character
  translateWord("cry", translated);
  cout << "In Pig Latin 'cry' is '" << translated << "'." << endl;

  //test 4 - Vowel at start and capital letter 
  translateWord("Alien", translated);
  cout << "In Pig Latin 'Alien' is '" << translated << "'." << endl;
  

  //end tests

  translateWord("grape", translated);
  cout << "In Pig Latin 'grape' is '" << translated << "'." << endl;
  translateWord("orange", translated);
  cout << "In Pig Latin 'orange' is '" << translated << "'." << endl;
  translateWord("Banana", translated);
  cout << "In Pig Latin 'Banana' is '" << translated << "'." << endl;
  translateWord("Yellow", translated);
  cout << "In Pig Latin 'Yellow' is '" << translated << "'." << endl;
  cout << endl;

//   /* QUESTION 3 */
  
//   cout << "====================== Question 3 ======================" << endl;

//   cout << "The file 'fruit.txt' translated into Pig Latin is:" << endl << endl;
//   ifstream input;
//   input.open("fruit.txt");
//   translateStream(input, cout);
//   input.close();
//   cout << endl;

  return 0;
}