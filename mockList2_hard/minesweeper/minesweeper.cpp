#include <iostream>
#include <fstream>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <cassert>
#include "minesweeper.h"

using namespace std;

/* You are pre-supplied with the functions below. Add your own 
   function definitions to the end of this file. */

/* pre-supplied function to load mine positions from a file */
void load_board(const char *filename, char board[9][9]) {

  cout << "Loading board from file '" << filename << "'... ";

  ifstream in(filename);
  if (!in)
    cout << "Failed!" << endl;
  assert(in);

  char buffer[512];

  int row = 0;
  in.getline(buffer,512);
  while (in && row < 9) {
    for (int n=0; n<9; n++) {
      assert(buffer[n] == '.' || buffer[n] == '*' || buffer[n] == ' ' || buffer[n] == '?' || isdigit(buffer[n]));
      board[row][n] = buffer[n];
    }
    row++;
    in.getline(buffer,512);
  }

  cout << ((row == 9) ? "Success!" : "Failed!") << endl;
  assert(row == 9);
}

/* internal helper function */
void print_row(const char *data, int row) {
  cout << (char) ('A' + row) << "|";
  for (int i=0; i<9; i++) 
    cout << ( (data[i]=='.') ? ' ' : data[i]);
  cout << "|" << endl;
}

/* pre-supplied function to display a minesweeper board */
void display_board(const char board[9][9]) {
  cout << "  ";
  for (int r=0; r<9; r++) 
    cout << (char) ('1'+r);
  cout <<  endl;
  cout << " +---------+" << endl;
  for (int r=0; r<9; r++) 
    print_row(board[r],r);
  cout << " +---------+" << endl;
}

/* pre-supplied function to initialise playing board */ 
void initialise_board(char board[9][9]) {
  for (int r=0; r<9; r++)
    for (int c=0; c<9; c++)
      board[r][c] = '?';
}

/* add your functions here */

// If all mine-free squares become uncovered, the player wins the game 

bool is_complete(char mines[9][9], char revealed[9][9]) {

    
    for (int row = 0; row < 9; row++) {
      for (int col = 0; col < 9; col++) {

        if (mines[row][col] == '*' && revealed[row][col] == '?' )
          return false;
      }
    }

    return true;
}

/* Function: returns the number of mines around a particular square
 *
 * Param:
 *        position - is a two-character string denoting row and column board coordinates (e.g. “I8”)
 *        mines - 2D character array of mine locations. 
 * Return:  returns the integer count which will be equal to 0 if no mines found.
 */
int count_mines (const char* position, char mines[9][9]) {
  
  int count = 0;
  
  int rowPosition;
  int colPosition;

  convert_position_to_integers(position, rowPosition, colPosition);

  for (int r = rowPosition - 1; r <= rowPosition + 1; r++) {
    for (int c = colPosition - 1;  c <= colPosition + 1; c++) {
      if (r >= 0 && r < 9 && c >= 0 && c < 9)
        if (mines[r][c] == '*')
          count++;
        
    }
  }
  return count;
}

void convert_position_to_integers(const char* position, int &row, int &column) {
  
  row = position[0] - 'A';
  column = position[1] - '1';
}


MoveResult make_move(const char* position, char mines[9][9], char revealed[9][9]){


  int row = position[0] - 'A';
  int col = position[1] - '1';
  
  //solved board already
  if (is_complete(mines, revealed))
    return SOLVED_BOARD;
  
  // thir character is position array not '*'
  if (position[2] != '*' && position[2] != '\0') {
    return INVALID_MOVE;
  }

  // out of bound
  if (row < 0 || row > 8 || col < 0 || row > 8) {
    return INVALID_MOVE;
  }
  
  //using '*' as the flag sign
  if (revealed[row][col] == ' ' || revealed[row][col] == '1' || revealed[row][col] == '2' || revealed[row][col] == '3' || revealed[row][col] == '*' )
    return REDUNDANT_MOVE;

  // uncovered a mine
  if (mines[row][col] == '*' && position[2] != '*')
    return BLOWN_UP;
  

  if (position[2] == '*') {
    revealed[row][col] = '*';
    return VALID_MOVE;
  }

  int count = count_mines(position, mines);
  if (count > 0) {
    
    revealed[row][col] = count + '0';
    return VALID_MOVE;
  }

  //recursion
  if (count == 0) {
    revealed[row][col] = ' ';
    uncover_adjacent(row, col, mines, revealed);
    return VALID_MOVE;

  }

  return VALID_MOVE;
}

/* Internal helper function: uncover adjacent*/
void uncover_adjacent(int row, int col, char mines[9][9], char revealed[9][9]) {

  char position[2];

   for (int r = row - 1; r <= row + 1; r++) {
      for (int c = col - 1;  c <= col + 1; c++) {
        if (r >= 0 && r < 9 && c >= 0 && c < 9 && revealed[r][c] == '?') {
          
          if (mines[r][c] == '*')
            continue;

          position[0] = r + 'A';
          position[1] = c + '1';
          
          int count = count_mines(position, revealed);
          revealed[r][c] = (count == 0) ? ' ' : (count + '0');
          
          if (count == 0)
            uncover_adjacent(r, c, mines, revealed);
        }  
      }
    }
}

bool find_safe_move(char revealed[9][9], char move) {

  return false;
  
}
