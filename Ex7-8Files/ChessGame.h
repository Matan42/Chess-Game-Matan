#pragma once
#include <string>

class Board;   // forward declaration

/*
ChessGame
Responsible for managing the game flow
Acts as a bridge between the GUI (source.cpp) and the game logic (Board)
*/
class ChessGame
{
private:
    Board* board;   // The game board (game state owner)

public:
    /*
    Constructor
    Initializes a new chess game
    */
    ChessGame();

    /*
    Destructor
    Releases allocated memory
    */
    ~ChessGame();

    /*
    Handles a move received from the GUI
    Input: move string (e.g "e2e4")
    Output: result code (0-8) according to the protocol
    */
    int handleMove(const std::string& move);

    /*
    Builds and returns the current board string.
    Output format: 64 characters + current turn + null terminator
    */
    std::string getBoardString() const;


    /*
    Static function to check if a char is Uppercase
    */
    bool static isUpper(char c);
};
