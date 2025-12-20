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
    // TODO (בהמשך):
    // 1. בדיקת פורמט "e2e4"
    // 2. המרה ל-Point
    // 3. קריאה ל-board->movePiece(from, to)
    // 4. החזרת קוד 0-8

    // מימוש זמני כדי לא לשבור את החיבור
    return 0;
}

std::string ChessGame::getBoardString() const
{
    // Only for now 
    return "rnbqkbnrpppppppp################################PPPPPPPPRNBQKBNR0";
}


bool ChessGame::isUpper(char c)
{
    return (c >= 'A' && c <= 'Z'); 
}
