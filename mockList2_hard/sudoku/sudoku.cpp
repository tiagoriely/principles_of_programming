#include <iostream>
#include <fstream>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <cassert>
#include <chrono>
#include "sudoku.h"

using namespace std;

/* You are pre-supplied with the functions below. Add your own 
   function definitions to the end of this file. */

/* pre-supplied function to load a Sudoku board from a file */
void load_board(const char* filename, char board[9][9]) {

  cout << "Loading Sudoku board from file '" << filename << "'... ";

  ifstream in(filename);
  if (!in) {
    cout << "Failed!\n";
  }
  assert(in);

  char buffer[512];

  int row = 0;
  in.getline(buffer,512);
  while (in && row < 9) {
    for (int n=0; n<9; n++) {
      assert(buffer[n] == '.' || isdigit(buffer[n]));
      board[row][n] = buffer[n];
    }
    row++;
    in.getline(buffer,512);
  }

  cout << ((row == 9) ? "Success!" : "Failed!") << '\n';
  assert(row == 9);
}

/* internal helper function */
void print_frame(int row) {
  if (!(row % 3)) {
    cout << "  +===========+===========+===========+\n";
  } else {
    cout << "  +---+---+---+---+---+---+---+---+---+\n";
  }
}

/* internal helper function */
void print_row(const char* data, int row) {
  cout << (char) ('A' + row) << " ";
  for (int i=0; i<9; i++) {
    cout << ( (i % 3) ? ':' : '|' ) << " ";
    cout << ( (data[i]=='.') ? ' ' : data[i]) << " ";
  }
  cout << "|\n";
}

/* pre-supplied function to display a Sudoku board */
void display_board(const char board[9][9]) {
  cout << "    ";
  for (int r=0; r<9; r++) {
    cout << (char) ('1'+r) << "   ";
  }
  cout << '\n';
  for (int r=0; r<9; r++) {
    print_frame(r);
    print_row(board[r],r);
  }
  print_frame(9);
}

/* add your functions here */


bool is_complete(char board[9][9]) {

    for (int row = 0; row < 9; row++) {
        for (int column = 0; column < 9; column++) {

            char value = board[row][column];

            if (!isdigit(value) || value == '0')
                return false;
        }
    }
    return true;
}



/* Function:  attempts to place a digit onto a Sudoku board at a given position
 * 
 * Param: 
 *          position - is a two-character string denoting row (A to I) and column (1 to 9) board coordinates (e.g. "I8" )
 *          digit - is a character denoting the digit to be placed (from ’1’ to ’9’)
 *          board - is a two-dimensional character array (9x9)
 * 
 * 
 */
bool make_move(const char* position, char digit, char board[9][9]) {

    char moveLetter, moveDigit;
    moveLetter = position[0];
    moveDigit = position[1];

    if (position[2] != '\0')
        return false;

    //checking if move is valid
    if (!isupper(moveLetter) && (moveLetter < 'A' || moveLetter > 'I'))
        return false;
    if (!isdigit(moveDigit) || moveDigit == '0')
        return false;
    
    // ensuring valid digit inputted
    if (!isdigit(digit) || digit == '0')
        return false;


    //converting move row and columns to digits
    int r = moveLetter - 'A';
    int c = moveDigit - '1';

    if (board[r][c] != '.') {
        return false;
    }

    for (int row = 0; row < 9; row++) {
        for (int column = 0; column < 9; column++) {

            
            // checking the row
            if (board[r][column] == digit)
                return false;
            
            // checking the column
            if (board[row][c] == digit)
                return false;
        }
    }

    //3x3 subboard checks
    int startRow = (r / 3) * 3;
    int startColumn = (c / 3) * 3;

    for (int i = startRow; i < startRow + 3; i++) {
        for (int j = startColumn; j < startColumn + 3; j++) {

            if (board[i][j] == digit)
                return false;
        }
    }

    board[r][c] = digit;
    //board[moveLetter - 'A'][moveDigit - '1'] = digit;
    return true;
}

bool save_board(const char* filename, char board[9][9]) {

    ofstream out;
    out.open(filename);

    if (!out) {
        return false;
    }

    for (int row = 0; row < 9; row++) {
        for (int column = 0; column < 9; column++) {
            
            char ch = board[row][column];
            out.put(ch);
            
        }
        out.put('\n');
    }

    out.close();
    return out.good();
}



bool solve_board(char board[9][9]) {
    int row, column;
    if (is_complete(board)) // base case
        return true;
    if (find_empty_position(row,column, board)) { //recursion start
        for (char digit = '1'; digit <= '9'; digit++) {
            char position[3];
            position[0] =  row + 'A';
            position[1] =  column + '1';
            position[2] = '\0';

            if(make_move(position, digit, board)) {
                if (solve_board(board))
                    return true;
                board[row][column] = '.'; //undo
            }
        } 
    }
    return false;
}
bool find_empty_position(int &empty_row, int &empty_col, char board[9][9]) {
    for (int row = 0; row < 9; row++) {
        for (int col = 0; col < 9; col++) {
            if (board[row][col] == '.') {
                empty_row = row;
                empty_col = col;
                return true;
            }
        }
    }
    return false;
}


