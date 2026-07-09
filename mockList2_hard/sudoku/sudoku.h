#ifndef SUDOKU_H
#define SUDOKU_H

#include<chrono>

void load_board(const char* filename, char board[9][9]);
void display_board(const char board[9][9]);
bool is_complete(char board[9][9]);
bool make_move(const char* position, char digit, char board[9][9]);

bool digit_in_row(const char* position, char digit, char board[9][9]);
bool digit_in_column(const char* position, char digit, char board[9][9]);
bool digit_in_sub_board(const char* position, char digit, char board[9][9]);

bool save_board(const char* filename, char board[9][9]);

bool solve_board(char board[9][9]);
bool find_empty_position(int &empty_row, int &empty_col, char board[9][9]);
//bool solve_board(char board[9][9], int& counter);
bool time_and_count_solve_board(char board[9][9], int& counter, std::chrono::microseconds& time);

#endif


