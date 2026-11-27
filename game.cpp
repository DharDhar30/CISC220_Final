
#include <iostream>
#include "game.h"

using namespace std;

Game::Game() {
    lives = 3;
    score = 0;
    level = 1;
    gameOver = false;
    gameComplete = false;

    browserStep = 0;
    browserAttempts = 0;
    browserChoice = 0;
    browserWaiting = false;
    browserHintUsed = false;

    knightRow = 3;
    knightColumn = 1;

    const char* rows[7] = {
        "#########",
        "#..$....#",
        "#.###...#",
        "#S..#.$.#",
        "###.#.###",
        "#...H...#",
        "#########"
    };

    for (int r = 0; r < 7; r++) {
        for (int c = 0; c < 9; c++) {
            maze[r][c] = rows[r][c];
        }
    }

    maze[5][7] = 'E';

    for (int i = 0; i < 8; i++) {
        riverNodes[i] = nullptr;
    }

    treeRoot = nullptr;
    treeCurrent = nullptr;

    setupHashTable();
}

Game::~Game() {
    if (riverNodes[0] != nullptr) {
        // Reconnect the nodes so the entire list can be deleted.
        for (int i = 0; i < 7; i++) {
            if (riverNodes[i] != nullptr &&
                riverNodes[i + 1] != nullptr) {
                riverNodes[i]->next = riverNodes[i + 1];
                }
        }

        riverNodes[7]->next = nullptr;

        deleteList(riverNodes[0]);
    }

    deleteTree(treeRoot);
}

void Game::setBrowserMessage(
    const string& title,
    const string& message,
    const string& prompt,
    const string& mode
) {
    messageTitle = title;
    messageText = message;
    promptText = prompt;
    inputMode = mode;
}

void Game::startBrowserGame() {
    lives = 3;
    score = 0;
    level = 1;
    gameOver = false;
    gameComplete = false;

    browserStep = 0;
    browserAttempts = 0;
    browserWaiting = false;
    browserHintUsed = false;

    startBrowserLevel1();
}

void Game::submitBrowserInput(const string& input) {
    if (gameOver || gameComplete) {
        return;
    }

    if (input == "" || input == " ") {
        setBrowserMessage(
            "Input required",
            "Enter an answer before submitting.",
            promptText,
            inputMode
        );
        return;
    }

    if (input == "Q" || input == "q") {
        gameOver = true;

        setBrowserMessage(
            "Quest ended",
            "You chose to leave the quest.",
            "",
            "none"
        );
        return;
    }

    if (level == 1) {
        inputBrowserLevel1(input);
    } else if (level == 2) {
        inputBrowserLevel2(input);
    } else if (level == 3) {
        inputBrowserLevel3(input);
    } else if (level == 4) {
        inputBrowserLevel4(input);
    } else if (level == 5) {
        inputBrowserLevel5(input);
    } else if (level == 6) {
        inputBrowserLevel6(input);
    }
}

void Game::requestBrowserHint() {
    if (gameOver || gameComplete) {
        return;
    }

    browserHintUsed = true;

    if (level == 1) {
        setBrowserMessage(
            "ROYAL GUIDE",
            "A two-dimensional array uses rows and columns. "
            "The first index identifies the row. "
            "The second index identifies the column.",
            promptText,
            inputMode
        );
    } else if (level == 2) {
        setBrowserMessage(
            "ROYAL GUIDE",
            "A stack follows LIFO: Last In, First Out. "
            "The top item is the only item that can be removed.",
            promptText,
            inputMode
        );
    } else if (level == 3) {
        setBrowserMessage(
            "ROYAL GUIDE",
            "A hash function calculates an array index. "
            "Linear probing checks the next slot. "
            "Quadratic probing uses squared increments.",
            promptText,
            inputMode
        );
    } else if (level == 4) {
        setBrowserMessage(
            "ROYAL GUIDE",
            "Each linked-list node contains data and a next pointer. "
            "A NULL next pointer means the chain stops.",
            promptText,
            inputMode
        );
    } else if (level == 5) {
        setBrowserMessage(
            "ROYAL GUIDE",
            "Dijkstra's algorithm chooses the unvisited vertex "
            "with the smallest known distance.",
            promptText,
            inputMode
        );
    } else if (level == 6) {
        setBrowserMessage(
            "ROYAL GUIDE",
            "A binary search tree places smaller values on the left "
            "and larger values on the right.",
            promptText,
            inputMode
        );
    }

    if (score >= 2) {
        score -= 2;
        messageText += " This hint costs 2 points.";
    } else {
        messageText += " This hint is free.";
    }
}

void Game::completeBrowserLevel() {
    level++;

    if (level > 6) {
        gameComplete = true;

        setBrowserMessage(
            "QUEST COMPLETE!",
            "You found the princess and saved the kingdom! "
            "Your final score is " + to_string(score) + ".",
            "",
            "none"
        );
        return;
    }

    if (level == 2) {
        startBrowserLevel2();
    } else if (level == 3) {
        startBrowserLevel3();
    } else if (level == 4) {
        startBrowserLevel4();
    } else if (level == 5) {
        startBrowserLevel5();
    } else if (level == 6) {
        startBrowserLevel6();
    }
}

int Game::getLives() { return lives; }
int Game::getScore() { return score; }
int Game::getLevel() { return level; }

int Game::getKnightRow() { return knightRow; }
int Game::getKnightColumn() { return knightColumn; }

char Game::getMazeTile(int row, int column) {
    if (row < 0 || row >= 7 || column < 0 || column >= 9) {
        return '#';
    }

    return maze[row][column];
}

char Game::getTowerTile(int row, int column) {
    if (row < 0 || row >= 7 || column < 0 || column >= 15) {
        return '#';
    }

    return tower[row][column];
}

int Game::getStackTop() { return top; }

int Game::getStackItem(int index) {
    if (index < 0 || index > top) {
        return 0;
    }

    return items[index];
}

int Game::getHashKey(int index) {
    if (index < 0 || index >= 11) {
        return 0;
    }

    return hashTable[index].key;
}

string Game::getHashValue(int index) {
    if (index < 0 || index >= 11 || !hashTable[index].occupied) {
        return "EMPTY";
    }

    return hashTable[index].value;
}

bool Game::getHashOccupied(int index) {
    if (index < 0 || index >= 11) {
        return false;
    }

    return hashTable[index].occupied;
}

int Game::getRiverStone(int index) {
    if (index < 0 || index >= 8 || riverNodes[index] == nullptr) {
        return -1;
    }

    return riverNodes[index]->data;
}

bool Game::getRiverConnection(int index) {
    if (index < 0 || index >= 7) {
        return false;
    }

    return riverNodes[index]->next == riverNodes[index + 1];
}

int Game::getRiverCurrent() {
    if (riverCurrent == nullptr) {
        return -1;
    }

    return riverCurrent->data;
}

int Game::getDistance(int index) {
    if (index < 0 || index >= 4) {
        return -1;
    }

    return distances[index];
}

bool Game::getVisited(int index) {
    if (index < 0 || index >= 4) {
        return false;
    }

    return visited[index];
}

int Game::getTreeRoom() {
    return treeCurrent == nullptr ? -1 : treeCurrent->data;
}

int Game::getTreeKnightRoom() {
    return getTreeRoom();
}

string Game::getMessageTitle() { return messageTitle; }
string Game::getMessageText() { return messageText; }
string Game::getPromptText() { return promptText; }
string Game::getCodeText() { return codeText; }
string Game::getInputMode() { return inputMode; }

bool Game::isGameOver() { return gameOver; }
bool Game::isGameComplete() { return gameComplete; }


bool Game::loseLife() {
    lives--;

    if (lives <= 0) {
        lives = 0;
        gameOver = true;
        setBrowserMessage(
            "GAME OVER",
            "The knight ran out of lives.",
            "Restart the game to try again.",
            "gameover"
        );
        return true;
    }

    return false;
}
int Game::getTowerKnightRow() {
    return towerKnightRow;
}
int Game::getTowerKnightColumn() {
    return towerKnightColumn;
}
void Game::startBrowserLevel(int selectedLevel) {

    lives = 3;
    score = 0;
    level = selectedLevel;

    gameOver = false;
    gameComplete = false;

    browserStep = 0;
    browserAttempts = 0;
    browserChoice = 0;
    browserWaiting = false;
    browserHintUsed = false;

    switch (selectedLevel) {

        case 1:
            startBrowserLevel1();
            break;

        case 2:
            startBrowserLevel2();
            break;

        case 3:
            startBrowserLevel3();
            break;

        case 4:
            startBrowserLevel4();
            break;

        case 5:
            startBrowserLevel5();
            break;

        case 6:
            startBrowserLevel6();
            break;

        default:
            level = 1;
            startBrowserLevel1();
            break;
    }
}