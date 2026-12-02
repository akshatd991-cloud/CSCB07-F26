
#include "Board.h"
#include "Piece.h"
#include "Square.h"
#include "ComPlayer.h"
#include <utility>
#include <string>
#include <unordered_map>
#include <vector>
#include <iterator>
#include <random>

// Constructor
ComputerPlayer::ComputerPlayer(int difficulty, int side, Board *board)
    : Player(side, board), difficulty{difficulty} {}

// Find the index of a square
int ComputerPlayer::indexSq(Board *board, Square *sq)
{
    Square **arr = board->getBoard();

    for (int i = 0; i < 64; i++) {
        if (arr[i] == sq) {
            return i;
        }
    }

    return -1;
}

// Find the index of a piece
int ComputerPlayer::indexP(Board *board, Piece *piece)
{
    Square **arr = board->getBoard();

    for (int i = 0; i < 64; i++) {
        if (arr[i]->getOccupant() == piece) {
            return i;
        }
    }

    return -1;
}

// Collect all pieces belonging to one side
Piece **ComputerPlayer::getPieces(Board *board, int side, Piece **pieces)
{
    pieces[0] = nullptr;

    int n = 1;

    for (int i = 0; i < 64; i++) {
        Piece *collected = board->getBoard()[i]->getOccupant();

        if (collected != nullptr && collected->getSide() == side) {

            if (collected->getName() == 'K' ||
                collected->getName() == 'k') {

                pieces[0] = collected;

            } else if (n < 16) {

                pieces[n] = collected;
                n++;
            }
        }
    }

    pieces[n] = nullptr;

    return pieces;
}

// Execute a move
int ComputerPlayer::makeMove(int startIdx, int endIdx, Board *boardM)
{
    Square *start = boardM->getBoard()[startIdx];
    Square *end = boardM->getBoard()[endIdx];

    Piece *moving = start->getOccupant();

    if (moving == nullptr) {
        return 0;
    }

    // Use DoMove to support special moves
    Piece *captured = DoMove(startIdx, endIdx, boardM);

    int points = (captured == nullptr) ? 0 : captured->getValue();

    delete captured;

    // Computer promotes to Queen by default
    Piece *pieceAtEnd = end->getOccupant();

    if (pieceAtEnd != nullptr &&
        (pieceAtEnd->getName() == 'P' ||
         pieceAtEnd->getName() == 'p') &&
        ((pieceAtEnd->getSide() == 0 &&
          end->getPosY() == 7) ||
         (pieceAtEnd->getSide() == 1 &&
          end->getPosY() == 0))) {

        int side = pieceAtEnd->getSide();

        delete pieceAtEnd;

        end->setOccupant(new Queen(side, end));

        end->getOccupant()->setHasMoved(true);
    }

    return points;
}

// Minimax algorithm
int ComputerPlayer::miniMax(
    Board *tempBoard,
    int depth,
    Piece **mypieces,
    Piece **enemyPieces,
    int botVal,
    int enemyVal,
    bool isMe)
{
    if (depth == 0) {
        return botVal - enemyVal;
    }

    int bestScore = isMe ? -10000000 : 10000000;

    bool movesAvailable = false;

    for (int i = 0; mypieces[i] != nullptr; i++) {

        mypieces[i]->Scan(tempBoard);

        int j = 0;

        Square **legalMoves = mypieces[i]->getLegalMoves();

        if (legalMoves == nullptr) {
            continue;
        }

        int side = mypieces[i]->getSide();

        int startIdx = indexP(tempBoard, mypieces[i]);

        if (startIdx == -1) {
            continue;
        }

        while (legalMoves[j] != nullptr) {

            Board *temp2 = new Board(*tempBoard);

            int endIdx = indexSq(tempBoard, legalMoves[j]);

            if (endIdx == -1) {
                delete temp2;
                j++;
                continue;
            }

            int moveVal = makeMove(startIdx, endIdx, temp2);

            int newBotVal = botVal;
            int newEnemyVal = enemyVal;

            Piece *newMine[17];
            Piece *newEnemy[17];

            getPieces(temp2, side, newMine);
            getPieces(temp2, 1 - side, newEnemy);

            bool testM = scanForCheck(newMine[0], temp2);

            if (testM == false) {

                movesAvailable = true;

                int tempScore;

                if (isMe) {

                    newBotVal += moveVal;

                    tempScore = miniMax(
                        temp2,
                        depth - 1,
                        newEnemy,
                        newMine,
                        newBotVal,
                        newEnemyVal,
                        false
                    );

                    if (tempScore > bestScore) {
                        bestScore = tempScore;
                    }

                } else {

                    newEnemyVal += moveVal;

                    tempScore = miniMax(
                        temp2,
                        depth - 1,
                        newEnemy,
                        newMine,
                        newBotVal,
                        newEnemyVal,
                        true
                    );

                    if (tempScore < bestScore) {
                        bestScore = tempScore;
                    }
                }
            }

            delete temp2;

            j++;
        }
    }

    // Checkmate detection
    if (movesAvailable == false) {

        int mateScore = 0;

        if (scanForCheck(mypieces[0], tempBoard) == true) {

            isMe
                ? (mateScore = -1000000 - depth * 10)
                : (mateScore = 1000000 + depth * 10);
        }

        return mateScore;
    }

    return bestScore;
}

// Find the computer's best move
Move ComputerPlayer::getNextMove(
    Board *tempBoard,
    int depth,
    Piece **mypieces,
    Piece **enemyPieces)
{
    // Random selection when multiple moves have equal scores
    std::random_device rd;
    std::mt19937 generator(rd());

    std::uniform_int_distribution<int> distro(0, 1);

    int bestScore = -10000000;

    Square *startSq = nullptr;
    Square *endSq = nullptr;

    Move bestMove{nullptr, nullptr};

    int side = mypieces[0]->getSide();

    for (int i = 0; mypieces[i] != nullptr; i++) {

        mypieces[i]->Scan(tempBoard);

        Square **legalMoves = mypieces[i]->getLegalMoves();

        if (legalMoves == nullptr) {
            continue;
        }

        int startIdx = indexP(tempBoard, mypieces[i]);

        if (startIdx == -1) {
            continue;
        }

        int j = 0;

        while (legalMoves[j] != nullptr) {

            Board *temp2 = new Board(*tempBoard);

            int endIdx = indexSq(tempBoard, legalMoves[j]);

            if (endIdx == -1) {
                delete temp2;
                j++;
                continue;
            }

            int botVal = makeMove(startIdx, endIdx, temp2);

            Piece *newMine[17];
            Piece *newEnemy[17];

            getPieces(temp2, side, newMine);
            getPieces(temp2, 1 - side, newEnemy);

            bool testM = scanForCheck(newMine[0], temp2);

            if (testM == false) {

                int score = miniMax(
                    temp2,
                    depth - 1,
                    newEnemy,
                    newMine,
                    botVal,
                    0,
                    false
                );

                // Give an additional bonus for checking the enemy King
                if (scanForCheck(newEnemy[0], temp2)) {
                    score += 10;
                }

                if (score > bestScore) {

                    bestScore = score;

                    startSq = tempBoard->getBoard()[startIdx];

                    endSq = legalMoves[j];

                } else if (score == bestScore) {

                    // Randomly choose between equal-scoring moves
                    if (distro(generator) == 0) {

                        startSq = tempBoard->getBoard()[startIdx];

                        endSq = legalMoves[j];
                    }
                }
            }

            delete temp2;

            j++;
        }
    }

    bestMove.start = startSq;
    bestMove.end = endSq;

    return bestMove;
}

// Get the computer's move
Move ComputerPlayer::getMove(Board *gameBoard, int side)
{
    Piece *newMine[17];
    Piece *newEnemy[17];

    getPieces(gameBoard, side, newMine);

    getPieces(gameBoard, 1 - side, newEnemy);

    return getNextMove(
        gameBoard,
        difficulty,
        newMine,
        newEnemy
    );
}
