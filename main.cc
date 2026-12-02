#include <iostream>
#include <sstream>
#include <cctype>
#include <string>
#include "GameMaster.h"

using namespace std;

static bool validPlayerName(const string& name) {
    return name == "human" || name == "computer1" || name == "computer2" ||
           name == "computer3" || name == "computer4";
}

int main() {
    GameMaster gm;
    string line;

    while (getline(cin, line)) {
        istringstream input(line);
        string command;
        if (!(input >> command)) continue;
        if (command == "quit") break;

        if (command == "game") {
            string white, black, extra;
            if (!(input >> white >> black) || (input >> extra)) {
                cout << "Usage: game white-player black-player" << endl;
                continue;
            }
            if (!validPlayerName(white) || !validPlayerName(black)) {
                cout << "Invalid player type. Use human or computer1-4." << endl;
                continue;
            }
            cout << "If first or both players are bots enter an empty move command to start the game." << endl;
            gm.startGame(white, black);
            if (gm.getIsPlaying()) gm.drawBoard();
        } else if (command == "move") {
            if (!gm.getIsPlaying()) {
                cout << "No game is currently running." << endl;
                continue;
            }
            // Move coordinates are consumed by GameMaster from this line's remainder.
            // Put the remainder back into the input stream for nextMove().
            string rest;
            getline(input, rest);
            if (!rest.empty()) {
                istringstream moveInput(rest);
                string from, to;
                char promotion = 'q';
                string extra;
                if (!(moveInput >> from >> to)) {
                    cout << "Usage: move e2 e4 [Q|R|B|N]" << endl;
                    continue;
                }
                if (moveInput >> promotion) {
                    char lower = static_cast<char>(tolower(static_cast<unsigned char>(promotion)));
                    if (lower != 'q' && lower != 'r' && lower != 'b' && lower != 'n') {
                        cout << "Promotion must be Q, R, B, or N." << endl;
                        continue;
                    }
                    if (moveInput >> extra) {
                        cout << "Too many move arguments." << endl;
                        continue;
                    }
                }
                // Feed parsed coordinates through a temporary stream is avoided by
                // using the public move parser below.
                string commandLine = from + " " + to + " " + promotion;
                // nextMove reads from cin, so process the move using a stream swap.
                istringstream moveStream(commandLine);
                streambuf* old = cin.rdbuf(moveStream.rdbuf());
                gm.nextMove();
                cin.rdbuf(old);
            } else {
                if (gm.isCurrentTurnHuman()) {
                    cout << "Usage: move e2 e4 [Q|R|B|N]" << endl;
                    continue;
                }
                gm.nextMove();
            }
            // Automatically make a computer response, but stop at the next human turn.
            while (gm.getIsPlaying() && !gm.isCurrentTurnHuman()) gm.nextMove();
        } else if (command == "resign") {
            gm.Resign();
        } else if (command == "setup") {
            if (gm.getIsPlaying()) {
                cout << "Setup is only available when no game is running." << endl;
                continue;
            }
            cout << "Entering setup mode." << endl;
            bool finished = false;
            while (!finished && getline(cin, line)) {
                istringstream setupInput(line);
                string op;
                setupInput >> op;
                if (op == "done") {
                    if (gm.setupValid()) {
                        gm.finishSetup();
                        cout << "Leaving setup mode." << endl;
                        finished = true;
                    } else {
                        cout << "Invalid setup: need exactly one king per side, no pawn on first/last rank, and neither king in check." << endl;
                    }
                } else if (op == "+") {
                    char piece;
                    string square, extra;
                    if (!(setupInput >> piece >> square) || (setupInput >> extra) || !gm.setupPlace(piece, square))
                        cout << "Invalid placement. Example: + K e1" << endl;
                } else if (op == "-") {
                    string square, extra;
                    if (!(setupInput >> square) || (setupInput >> extra) || !gm.setupRemove(square))
                        cout << "Invalid removal. Example: - e1" << endl;
                } else if (op == "=") {
                    string colour, extra;
                    if (!(setupInput >> colour) || (setupInput >> extra) || !gm.setupSetTurn(colour))
                        cout << "Use = white or = black." << endl;
                } else {
                    cout << "Unknown setup command." << endl;
                }
            }
        } else {
            cout << "Unknown command. Use game, move, setup, resign, or quit." << endl;
        }
    }

    gm.printScore();
    return 0;
}
