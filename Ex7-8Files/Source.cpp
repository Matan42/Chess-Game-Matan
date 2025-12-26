#define _CRT_SECURE_NO_WARNINGS 

/*
This file servers as an example of how to use Pipe.h file.
It is recommended to use the following code in your project,
in order to read and write information from and to the Backend
// I added this because of the problem it showed in Visual Studio
*/

#include "ChessGame.h" 

// Added do the gui will work (It is windows)
#ifdef _WIN32
    #include "Pipe.h"
    // The connection between all 
    #include <iostream>
    #include <thread>
    #include <stdlib.h>
    #include <string>
    #include <chrono>
    #include <cstring>

    using std::cout;
    using std::endl;
    using std::string;

int main()
{
    srand(time_t(NULL));

    Pipe p;
    bool isConnect = p.connect();

    string ans;
    while (!isConnect)
    {
        cout << "cant connect to graphics" << endl;
        cout << "Do you try to connect again or exit? (0-try again, 1-exit)" << endl;
        std::cin >> ans;

        if (ans == "0")
        {
            cout << "trying connect again.." << endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(5000));
            isConnect = p.connect();
        }
        else
        {
            p.close();
            return 0;
        }
    }


    // After the connection was goos we start the game (Create it)
    ChessGame game;

    char msgToGraphics[1024];


    // Sending the starting situation
    strcpy(msgToGraphics, game.getBoardString().c_str());
    p.sendMessageToGraphics(msgToGraphics);

    // Gettting a message from the Front-End (GUI)
    string msgFromGraphics = p.getMessageFromGraphics();

    // Repet until closed window or game finished (smt like that)
    while (msgFromGraphics != "quit")
    {
        // Getting the result from handling a certain move (can be any thing e.g e2e4)
        int result = game.handleMove(msgFromGraphics);

        // Giving the GUI the code (0 - 8)
        string resultStr = std::to_string(result);
        strcpy(msgToGraphics, resultStr.c_str());
        p.sendMessageToGraphics(msgToGraphics);

        // Getting the next messge
        msgFromGraphics = p.getMessageFromGraphics();
    }

    p.close();
    return 0;
}


#else
// Because the actions are in linux maybe it will sort the problem
#include <iostream>
#include <string>

int main()
{
    ChessGame game;
    std::string move;

    while (std::cin >> move)
    {
        if (move == "quit")
        {
            break;
        }

        int code = game.handleMove(move);
        std::cout << code << std::endl;
    }
    
    return 0;

}





#endif