#include <iostream>
#include <iomanip>
#include <fstream>
#include <cassert>
#include <cstring>

#include "maze.h"

using namespace std;

/* You are pre-supplied with the functions below. Add your own 
   function definitions to the end of this file. */

/* helper function which allocates a dynamic 2D array */
char **allocate_2D_array(int rows, int columns) {
  char **m = new char *[rows];
  assert(m);
  for (int r=0; r<rows; r++) {
    m[r] = new char[columns];
    assert(m[r]);
  }
  return m;
}

/* helper function which deallocates a dynamic 2D array */
void deallocate_2D_array(char **m, int rows) {
  for (int r=0; r<rows; r++)
    delete [] m[r];
  delete [] m;
}

/* helper function for internal use only which gets the dimensions of a maze */
bool get_maze_dimensions(const char *filename, int &height, int &width) {
  char line[512];
  
  ifstream input(filename);

  height = width = 0;

  input.getline(line,512);  
  while (input) {
    if ( (int) strlen(line) > width)
      width = strlen(line);
    height++;
    input.getline(line,512);  
  }

  if (height > 0)
    return true;
  return false;
}

/* pre-supplied function to load a maze from a file*/
char **load_maze(const char *filename, int &height, int &width) {

  bool success = get_maze_dimensions(filename, height, width);
  
  if (!success)
    return NULL;

  char **m = allocate_2D_array(height, width);
  
  ifstream input(filename);

  char line[512];

  for (int r = 0; r<height; r++) {
    input.getline(line, 512);
    strcpy(m[r], line);
  }
  
  return m;
}

/* pre-supplied function to print a maze */
void print_maze(char **m, int height, int width) {
  cout << setw(4) << " " << " ";
  for (int c=0; c<width; c++)
    if (c && (c % 10) == 0) 
      cout << c/10;
    else
      cout << " ";
  cout << endl;

  cout << setw(4) << " " << " ";
  for (int c=0; c<width; c++)
    cout << (c % 10);
  cout << endl;

  for (int r=0; r<height; r++) {
    cout << setw(4) << r << " ";    
    for (int c=0; c<width; c++) 
      cout << m[r][c];
    cout << endl;
  }
}



/* “marker” characters to denote points
of interest; 
    1. here ’>’ represents the entrance, 
    2. ’X’ the exit, 
    3. and ’U*/

bool find_marker(const char ch, char** maze, int height, int width, int &row, int &column) {

   
    //if wrong input
    // if (ch != 'X' || ch != '>' || ch != 'U') {
    //     return false;
    // }

    

    for (row = 0; row < height; row++) {
        for (column = 0; column < width ; column++) {
            
            char mazeCharacter = maze[row][column];

            if (mazeCharacter == ch) {
                return true;
            }
        }
    }

    row = -1;
    column = -1;
    return false;
}


bool valid_solution (const char* path, char** maze, int height, int width) {

    int row, column;
    

    if (!find_marker('>', maze, height, width, row, column))
        return false;
    
    for (int i = 0; path[i] != '\0'; i++) {
        
        char direction = path[i];
        
        
        // path
        switch (direction) {
                    case 'E': 
                        column++;
                        break;
                    case 'S':
                        row++;
                        break;
                    case 'W':
                        column--;
                        break;
                    case 'N':
                        row--;
                        break;
                    default:
                        return false;   
                }

            //checking out of bound
            if (row < 0 || row >= height || column < 0 || column >= width)
                return false;
        
            char currentPosition = maze[row][column];
            cout << "this character is the maze: " << currentPosition << endl;
            
            //checking if obstacle after move
            if (currentPosition == '+' || currentPosition == '-' || currentPosition == 'U' || currentPosition == '|' )
                return false;

            //checking is the exit was found
            if (currentPosition == 'X')
                return true;
        }
        return false;  
    }



char* find_path(char** maze, int height, int width, const char start, const char end) {

    char path[100];
    return path;
}
