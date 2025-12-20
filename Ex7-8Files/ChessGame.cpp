
#include "ChessGame.h"
#include "Board.h"   

ChessGame::ChessGame()
{
    // For now just creating a board
    board = new Board();
}

ChessGame::~ChessGame()
{
    delete board;
}

int ChessGame::handleMove(const std::string& move)
{
    // Expected format: e2e4
    if (move.length() != 4)
        return 7; // invalid format

    // Varaibels 
    int fromX = 0, fromY = 0, toX = 0, toY = 0;

    fromX = move[0] - 'a';
    fromY = 8 - (move[1] - '0');
    toX = move[2] - 'a';
    toY = 8 - (move[3] - '0');

    Point from(fromX, fromY);
    Point to(toX, toY);

    return board->movePiece(from, to);
}

std::string ChessGame::getBoardString() const
{
    // Only for now
    return "rnbqkbnrpppppppp################################PPPPPPPPRNBQKBNR0";
}
