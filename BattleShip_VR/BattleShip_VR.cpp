// <Battleship_VR> -- A simple text-based version of the classic Battleship game.
//CSIS 111-<D04_202540> 
//<Sources if necessary>
//Include statements
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits> // Required for input validation
#include <fstream>  
#include <cctype> // For toupper function
#include <sstream> // For istringstream

using namespace std;

// Constants for board size and characters
const int BOARD_SIZE = 25;
const char WATER = '~';
const char SHIP = '#';
const char HIT = 'H';
const char MISS = 'M';

// Type alias for the 2D game board array
typedef char GameBoard[BOARD_SIZE][BOARD_SIZE];

// Function Prototypes
void displayBoard(const GameBoard board);
bool loadBoard(GameBoard board, const string& filename);
void fire(GameBoard board, int x, int y);
bool fleetSunk(const GameBoard board);
void explainRules();

int main()
{
	//Name and lab number display
	cout << "Victoria Rhodes -- Lab Number 8" << endl << endl;
	
	GameBoard board;
	explainRules();
    string filename = "Battleship_Board.txt";
    int x_coord, y_coord;

    // Read in the game board file
    if (!loadBoard(board, filename)) {
        cout << "Error: Could not load the game board file " << filename << endl;
        return 1;
    }

    explainRules();

    // Main game loop
    while (!fleetSunk(board)) {
        displayBoard(board);

        cout << "\nEnter coordinates to fire a torpedo (X Y) or enter 'Q' to quit: ";

        // Read input as a string to handle both coordinates and 'Q'
        string input_line;
        getline(cin >> ws, input_line); // ws to skip leading whitespace

        // Check for quit input
        if (input_line.length() == 1 && (toupper(input_line[0]) == 'Q')) {
            cout << "Quitting game. Final board state:" << endl;
            break;
        }

        // Try to parse two integers from the input
        istringstream iss(input_line);
        if (!(iss >> x_coord >> y_coord)) {
            cout << "Invalid input. Please enter valid coordinates (e.g., 10 15) or 'Q'." << endl;
            continue;
        }

        // Check for coordinate boundaries
        if (x_coord < 0 || x_coord >= BOARD_SIZE || y_coord < 0 || y_coord >= BOARD_SIZE) {
            cout << "Coordinates out of bounds. Please enter values between 0 and 24." << endl;
            continue;
        }

        fire(board, x_coord, y_coord);
    }

    if (fleetSunk(board)) {
        cout << "\n\n**********************************" << endl;
        cout << "   The fleet was destroyed! VICTORY!  " << endl;
        cout << "**********************************\n\n" << endl;
    }

    // Display final board with all HITS and MISSES
    displayBoard(board);

    return 0;
}

// Function to read the board from a file
bool loadBoard(GameBoard board, const string& filename) {
    ifstream file{};(filename);
    if (!file.is_open()) {
        return false;
    }

    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            char temp_char;
            if (!(file >> temp_char)) {
                // Handle case where file ends unexpectedly early
                cout << "Error reading file at row " << i << ", col " << j << endl;
                file.close();
                return false;
            }
            board[i][j] = temp_char;
        }
    }

    file.close();
    return true;
}

// Function to display the board (ships hidden)
void displayBoard(const GameBoard board) {
    // Clear screen for cleaner display if possible, or just print new lines
    // cout << "\033[2J\033[1;1H"; // ANSI escape code to clear screen (might not work everywhere)
    cout << "\n--- Current Ocean Status ---" << endl;

    // Print column headers
    cout << "   ";
    for (int j = 0; j < BOARD_SIZE; ++j) {
        cout << setw(2) << j;
    }
    cout << endl;

    for (int i = 0; i < BOARD_SIZE; ++i) {
        // Print row headers
        cout << setw(2) << i << " ";
        for (int j = 0; j < BOARD_SIZE; ++j) {
            // Hide '#' characters; display only H, M, or ~
            if (board[i][j] == SHIP) {
                cout << setw(2) << WATER; // Display as water if it hasn't been hit yet
            }
            else {
                cout << setw(2) << board[i][j];
            }
        }
        cout << endl;
    }
}

// Function to handle firing a torpedo
void fire(GameBoard board, int x, int y) {
    // Assuming X is column index (j) and Y is row index (i) for simplicity
    // If your coordinates map the other way, swap i and j below.
    int row = y;
    int col = x;

    if (board[row][col] == HIT || board[row][col] == MISS) {
        if (board[row][col] == HIT) {
            cout << "\n>>> HIT AGAIN at (" << x << ", " << y << ")! You already struck this location." << endl;
        }
        else {
            cout << "\n>>> You already fired at (" << x << ", " << y << ") and MISSED." << endl;
        }
    }
    else if (board[row][col] == SHIP) {
        cout << "\n>>> HIT! A ship was struck at (" << x << ", " << y << ")!" << endl;
        board[row][col] = HIT; // Update the board to 'H'
    }
    else { // board[row][col] == WATER
        cout << "\n>>> MISS! Torpedo fell in the ocean at (" << x << ", " << y << ")." << endl;
        board[row][col] = MISS; // Update the board to 'M'
    }
}

// Function to check if all ships have been sunk
bool fleetSunk(const GameBoard board) {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            if (board[i][j] == SHIP) {
                return false; // Found an existing ship piece ('#')
            }
        }
    }
    return true; // No '#' characters remain
}

// Function to explain the rules
void explainRules() {
    cout << "Welcome to Battleship!" << endl;
    cout << "Board coordinates range from 0 to 24 (X Y format)." << endl;
    cout << "'~' represents the ocean." << endl;
    cout << "'M' represents a miss." << endl;
    cout << "'H' represents a hit." << endl;
    cout << "Sink all ships ('#') to win the game!" << endl;
    cout << "------------------------------------------" << endl;
}
