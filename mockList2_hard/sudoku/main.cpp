#include <iostream>
#include <cstdio>

//added by Tiago
#include <cstring>
#include "sudoku.h"

using namespace std;

int main() {
  
  char board[9][9];

  /* This section illustrates the use of the pre-supplied helper functions. */
  cout << "============= Pre-supplied functions =============\n\n";

  cout << "Calling load_board():\n";
  load_board("easy.dat", board);

  cout << '\n';
	cout << "Displaying Sudoku board with display_board():\n";
  display_board(board);
  cout << "Done!\n\n";

  cout << "=================== Question 1 ===================\n\n";

  load_board("easy.dat", board);
  cout << "Board is ";
  if (!is_complete(board)) {
    cout << "NOT ";
  }
  cout << "complete.\n\n";

  load_board("easy-solution.dat", board);
  cout << "Board is ";
  if (!is_complete(board)) {
    cout << "NOT ";
  }
  cout << "complete.\n\n";

//   cout << "=================== Question 2 ===================\n\n";
  
  load_board("easy.dat", board);

  // Should be OK
  cout << "Putting '1' into I8 is ";
  if (!make_move("I8", '1', board)) {
    cout << "NOT ";
  }
  cout << "a valid move. The board is:\n";
display_board(board);

//   // write more tests
//   cout << "Putting '6' into C8 is ";
//   if (!make_move("C8", '6', board)) { //testing making a move with occupied location
//     cout << "NOT ";
//   }
//   cout << "a valid move. The board is:\n";
//   display_board(board);
  
//   cout << endl;
//   cout << "Putting '9' into I88 is "; 
//   if (!make_move("I88", '9', board)) { //testing making a move outside the board
//     cout << "NOT ";
//   }
//   cout << "a valid move. The board is:\n";
//   display_board(board);

  cout << endl;
  cout << "Putting '1' into A3 is ";  
  if (!make_move("A3", '1', board)) {  //testing inputting a digit with a similar digit in the same row
    cout << "NOT ";
  }
  cout << "a valid move. The board is:\n";
  display_board(board);

  cout << endl;
  cout << "Putting '8' into B3 is ";    
  if (!make_move("B3", '8', board)) {  //testing inputting a digit with a similar digit in the same column
    cout << "NOT ";
  }
  cout << "a valid move. The board is:\n";
  display_board(board);

  cout << endl;
  cout << "Putting '9' into E5 is ";    
  if (!make_move("E5", '9', board)) {  //testing inputting a digit with a similar digit in the 3x3 sub-board
    cout << "NOT ";
  }
  cout << "a valid move. The board is:\n";
  display_board(board);

  cout << "=================== Question 3 ===================\n\n";
 
  load_board("easy.dat", board);
  if (save_board("easy-copy.dat", board)) {
    cout << "Save board to 'easy-copy.dat' successful.\n";
  } else {
    cout << "Save board failed.\n";
  }
  cout << '\n';

  cout << "=================== Question 4 ===================\n\n";
  
  load_board("easy.dat", board);
  if (solve_board(board)) {
    cout << "The 'easy' board has a solution:\n";
    display_board(board);
  } else {
    cout << "A solution cannot be found.\n";
  }
  cout << '\n';

  load_board("medium.dat", board);
  if (solve_board(board)) {
    cout << "The 'medium' board has a solution:\n";
    display_board(board);
  } else {
    cout << "A solution cannot be found.\n";
  }
  cout << '\n';

//   // write more tests

//   cout << "=================== Question 5 ===================\n\n";

//   // write more tests
//   int counter;
//   chrono::microseconds time;
  
//   counter = 0;
//   load_board("mystery1.dat", board);
//   if (time_and_count_solve_board(board, counter, time)) {
//     cout << "The 'mystery1' board has a solution:\n";
//     display_board(board);
//     cout << "The number of recursions of Mystery 1 is: " << counter << endl;
//     cout << "The duration is: " << time.count() << " microseconds" << endl;
//   } else {
//     cout << "A solution cannot be found for the 'mystery1' board.\n";
//   }
//   cout << '\n';

//   counter = 0;
//   load_board("mystery2.dat", board);
//   if (time_and_count_solve_board(board, counter, time)) {
//     cout << "The 'mystery2' board has a solution:\n";
//     display_board(board);
//     cout << "The number of recursions of Mystery 2 is: " << counter;
//     cout << "The duration is: " << time.count() << " microseconds" << endl;
//   } else {
//     cout << "A solution cannot be found for the 'mystery2' board.\n";
//   }
//   cout << '\n';

//   counter = 0;
//   load_board("mystery3.dat", board);
//   if (time_and_count_solve_board(board, counter, time)) {
//     cout << "The 'mystery3' board has a solution:\n";
//     display_board(board);
//     cout << "The number of recursions of Mystery 3 is: " << counter << endl;
//     cout << "The duration is: " << time.count() << " microseconds" << endl;
//   } else {
//     cout << "A solution cannot be found for the 'mystery3' board.\n";
//   }
//   cout << '\n';


  return 0;
}
