#include <iostream>
#include <fstream>
#include <cstring>
#include <cassert>

using namespace std;

#include "river.h"

/* You are pre-supplied with the functions below. Add your own 
   function definitions to the end of this file. */

/* internal helper function which allocates a dynamic 2D array */
char **allocate_2D_array(int rows, int columns) {
  char **m = new (nothrow) char *[rows];
  assert(m);
  for (int r=0; r<rows; r++) {
    m[r] = new (nothrow) char[columns];
    assert(m[r]);
  }
  return m;
}

/* internal helper function which deallocates a dynamic 2D array */
void deallocate_2D_array(char **m, int rows) {
  for (int r=0; r<rows; r++)
    delete [] m[r];
  delete [] m;
}

/* pre-supplied function which creates an empty ASCII-art scene */
char **create_scene() {
  char **scene = allocate_2D_array(SCENE_HEIGHT, SCENE_WIDTH);

  for (int i=0; i<SCENE_HEIGHT; i++) 
    for (int j=0; j<SCENE_WIDTH; j++)
      scene[i][j] = ' ';

  return scene;
}

/* pre-supplied function which frees up memory allocated for an ASCII-art scene */
void destroy_scene(char **scene) {
  deallocate_2D_array(scene, SCENE_HEIGHT);
}

/* pre-supplied function which displays an ASCII-art scene */
void print_scene(char **scene) {
  for (int i=0; i<SCENE_HEIGHT; i++) {
    for (int j=0; j<SCENE_WIDTH; j++)
      cout << scene[i][j];
    cout << endl;
  }
}

/* helper function which removes carriage returns and newlines from strings */
void filter(char *line) {
  while (*line) {
    if (*line >= ' ')
      line++;
    else 
      *line = '\0';
  }
}

/* pre-supplied function which inserts an ASCII-art drawing stored in a file
   into a given ASCII-art scene starting at coordinates (row,col)  */
bool add_to_scene(char **scene, int row, int col, const char *filename) {

  ifstream in(filename);
  if (!in)
    return false;

  int start_col = col;
  char line[512];
  in.getline(line,512);
  filter(line);
  while (!in.fail()) {
    for (int n=0; n<strlen(line); n++) {
      if (row >= SCENE_HEIGHT)
	return false;
      if (col >= SCENE_WIDTH)
	break;
      scene[row][col++] = line[n];
    }
    row++;
    col = start_col;
    in.getline(line,512);
    filter(line);
  }
  return true;
}

/* pre-supplied helper function to report the status codes encountered in Question 3 */
const char *status_description(int code) {
  switch(code) {
  case ERROR_INVALID_CANNIBAL_COUNT:
    return "Invalid cannibal count";
  case ERROR_INVALID_MISSIONARY_COUNT:
    return "Invalid missionary count";
  case ERROR_INVALID_MOVE:
    return "Invalid move";
  case ERROR_MISSIONARIES_EATEN:
    return "The missionaries have been eaten! Oh dear!";
  case ERROR_INPUT_STREAM_ERROR:
    return "Unexpected input stream error";
  case ERROR_BONUS_NO_SOLUTION:
    return "No solution";
  case VALID_GOAL_STATE:
    return "Problem solved!";
  case VALID_NONGOAL_STATE:
    return "Valid state, everything is OK!";
  }
  return "Unknown error";
}


/* insert your functions here */


/* FUNCTION
 *
 * Param:
 *      left - (of type const char*) describing the contents of the left river bank. The character
                string for the left bank may be up to 7 letters long. may contain three different kinds of characters: M denoting the presence
                of a missionary, C denoting the presence of a cannibal and B denoting that the boat is at the left bank

 *      boat -  describing the contents of the boat, andwhich returns a corresponding ASCII-art scene. The character string for the boat may be 
                up to 2 letters long and may contain only the characters M and C.

    notes: both strings may also be empty and the order of the characters is irrelevant

    Hint: Start by drawing the left river bank at (0,0), the right river bank at (0,53) the sun at (3,30), and the river at (19,19)
 */
char** make_river_scene(const char* left, const char* boat) {

    

    char **scene = create_scene();
    add_to_scene(scene, 0, 0, "bank.txt");
    add_to_scene(scene, 0, 53, "bank.txt");
    add_to_scene(scene, 3, 30, "sun.txt");
    add_to_scene(scene, 19, 19, "river.txt");
    
    int idx = 0;
    while (left[idx] != '\0') {
        if (left[idx] == 'B') {
            add_to_scene(scene, 17, 19, "boat.txt");
            break;
        }
            
        if (left[strlen(left)] != 'B')
            add_to_scene(scene, 17, 36, "boat.txt");

        idx++;
    }
    
    //col index for missionary in left bank
    int columnLM(0);
    
    //col index for cannibal in left bank
    int columnLC(0);

    int counterM = 0;
    int counterC = 0;

    // Adding pieces to left-bank
    for (int i = 0; left[i] != '\0'; i++) {

        char currentL = left[i];

        if (currentL == 'C') {
            add_to_scene(scene, 11, 1 + columnLC, "cannibal.txt");
            columnLC += 6;
            counterC++;
        }
        if (currentL == 'M') {
            add_to_scene(scene, 2, 1 + columnLM, "missionary.txt");
            columnLM += 6;
            counterM++;
        }
    }


    //col index for people in the boat
    int columnB(0);

    // adding pieces to boat
    for (int j = 0; boat[j] != '\0'; j++) {

        char currentB = boat[j];

        if (currentB == 'C') {
            add_to_scene(scene, 11, 39 + columnB, "cannibal.txt");
            counterC++;
        }

        if (currentB== 'M') {
            add_to_scene(scene, 11, 39 + columnB, "missionary.txt");
            columnB += 6;
            counterM++;
        }

    }

    
    
    char entities[7] = "CCCMMM";
    //col index for cannibal in Right bank
    int columnRC(0);
    //col index for missionary in Right bank
    int columnRM(0);

    int n = 0;
    while (entities[n] != '\0') {

        if(counterC < 3) {
            if (left[n] == 'C') {
                add_to_scene(scene, 11, 54 + columnRC, "cannibal.txt");
                columnRC += 6;
            }
        }
        if (counterM < 3) {
            if (left[n] == 'M') {
                add_to_scene(scene, 11, 54 + columnRM, "missionary.txt");
                columnRM += 6;
            }
        }


        n++;
    }

    return scene;
}



/*
 *  Function: Function which performs a crossing of the river by one or two target entities
 *  Param
 *          left - The parameter left is both an input and an output parameter: it initially describes
 *                 the contents of the left river bank, but is modified to reflect the result of the move (including an update on the boat’s position
 *          targets - The parameter targets is a string with one or two characters drawn from the letters M and C according to the entities performing the crossing
 */         

int perform_crossing(const char* left, const char* targets) {

    int code(0);

    //loading the boat

    // int i = 0;
    // while ()

    
    // char newLeft[8];
    // strcpy(newLeft, left);

    return code;

}