#include "ChessGame.h"
#include "Board.h"
#include "MoveValidator.h"

ChessGame::ChessGame()
{
    // Create a new game board
    board = new Board();
}

ChessGame::~ChessGame()
{
    delete board;
}

int ChessGame::handleMove(const std::string& move)
{
    // Variabels
	int fromX = 0, fromY = 0, toX = 0, toY = 0;

    // Expected format: e2e4
    if (move.length() != 4)
        return 7; // invalid format

    fromX = move[0] - 'a';
    fromY = 8 - (move[1] - '0');
    toX = move[2] - 'a';
    toY = 8 - (move[3] - '0');

    Point from(fromX, fromY);
    Point to(toX, toY);

    // Delegate all logic and validation to MoveValidator
    return MoveValidator::validateAndMove(*board, from, to);
}

std::string ChessGame::getBoardString() const
{
    // Temporary fixed board string (will be built dynamically later)
    return "rnbqkbnrpppppppp################################PPPPPPPPRNBQKBNR0";
}
